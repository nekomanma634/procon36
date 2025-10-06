#include <IncludeList.hpp>

GPU::GPU(Logic::Data data, std::vector<int> GENELEN, std::vector<int> PAIRNUM, int GENENUM, int MAXPAIR)
{
    pairNum = PAIRNUM;
    geneNum = GENENUM;
    maxPair = MAXPAIR;
    geneLen = GENELEN;
}

GPU::GPU(Logic::Data data, std::vector<std::vector<int>> PARENT1_GENE, std::vector<std::vector<int>> PARENT2_GENE, int MATCHSCORE, int MISSMATCHSCORE, int GAPPENALTY)
{
    matchScore = MATCHSCORE;
    missMatchScore = MISSMATCHSCORE;
    gapPenalty = GAPPENALTY;
    flatGene1 = FlatingGene(PARENT1_GENE);
    flatGene2 = FlatingGene(PARENT2_GENE);
}

std::vector<int> GPU::FlatingGene(std::vector<std::vector<int>> gene)
{
    std::vector<int> flatGene;

    for(int i = 0; i < gene.size(); i++)
    {
        flatGene.push_back(gene[i][0]*10000 + gene[i][1]*100 + gene[i][2]);
    }

    return flatGene;
}

std::vector<std::vector<int>> GPU::RemoveFlat(std::vector<int> flatGene)
{
    std::vector<std::vector<int>> resultGene;

    for(int i = 0; i < flatGene.size(); i++)
    {
        resultGene.push_back({(flatGene[i] / 10000),((flatGene[i] / 100) % 100),(flatGene[i] % 100)});
    }

    return resultGene;
}

std::pair<std::vector<int>, std::vector<int>> GPU::SmithWatermanTraceback(const std::vector<int>& score_matrix, int matrix_width, const int* gene1, const int* gene2, int start_x, int start_y)
{
    std::vector<int> aligned1, aligned2;

    int current_y = start_y;
    int current_x = start_x;

    while (score_matrix[current_y * matrix_width + current_x] != 0)
    {
        int current_score = score_matrix[current_y * matrix_width + current_x];

        int score_diag = score_matrix[(current_y - 1) * matrix_width + (current_x - 1)];
        int similarity = (gene1[current_y - 1] == gene2[current_x - 1]) ? matchScore : missMatchScore;

        if (current_score == score_diag + similarity) // 左上から来た (Match or Mismatch)
        {
            aligned1.push_back(gene1[current_y - 1]);
            aligned2.push_back(gene2[current_x - 1]);
            current_y--;
            current_x--;
        }
        else // 上または左から来た (Gap)
        {
            int score_up = score_matrix[(current_y - 1) * matrix_width + current_x];
            if (current_score == score_up + gapPenalty) // 上から来た
            {
                aligned1.push_back(gene1[current_y - 1]);
                aligned2.push_back(-1); // -1をギャップとして表現
                current_y--;
            }
            else // 左から来た
            {
                aligned1.push_back(-1); // -1をギャップとして表現
                aligned2.push_back(gene2[current_x - 1]);
                current_x--;
            }
        }
    }

    // 結果は逆順になっているので反転させる
    std::reverse(aligned1.begin(), aligned1.end());
    std::reverse(aligned2.begin(), aligned2.end());

    return {aligned1, aligned2};
}

std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>> GPU::GPUSmithWaterman()
{
    std::pair<std::vector<int>, std::vector<int>> flatResult;
    const int len1 = flatGene1.size();
    const int len2 = flatGene2.size();
    const int matrix_width = len2 + 1;
    const int matrix_height = len1 + 1;
    const size_t matrix_size = (size_t)matrix_width * matrix_height;

    int *d_gene1, *d_gene2, *d_score_matrix, *d_max_score, *d_max_pos_x, *d_max_pos_y, *d_lock;

    cudaMalloc((void**)&d_gene1, len1 * sizeof(int));
    cudaMalloc((void**)&d_gene2, len2 * sizeof(int));
    cudaMalloc((void**)&d_score_matrix, matrix_size * sizeof(int));
    cudaMalloc((void**)&d_max_score, sizeof(int));
    cudaMalloc((void**)&d_max_pos_x, sizeof(int));
    cudaMalloc((void**)&d_max_pos_y, sizeof(int));
    cudaMalloc((void**)&d_lock, sizeof(int));

    cudaMemcpy(d_gene1, flatGene1.data(), len1 * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_gene2, flatGene2.data(), len2 * sizeof(int), cudaMemcpyHostToDevice);
    
    // デバイスメモリを0で初期化
    cudaMemset(d_score_matrix, 0, matrix_size * sizeof(int));
    cudaMemset(d_max_score, 0, sizeof(int));
    cudaMemset(d_lock, 0, sizeof(int));

    // ---- Wavefront: 対角線ごとにカーネルを起動 ----
    int total_diagonals = len1 + len2;
    for (int k = 1; k <= total_diagonals; ++k)
    {
        int num_threads_on_diag = std::min(k, std::min(len1, len2)) - std::max(0, k - std::max(len1, len2)) +1;
        if(k > std::max(len1, len2)) num_threads_on_diag = len1 + len2 - k + 1;
        if(k > len1) num_threads_on_diag = std::min(len1, len2+len1-k+1);
        if(k > len2) num_threads_on_diag = std::min(len2, len1+len2-k+1);

        if (num_threads_on_diag <= 0) continue;

        int threadsPerBlock = 256;
        int blocksPerGrid = (num_threads_on_diag + threadsPerBlock - 1) / threadsPerBlock;
        
        GPUSmithWatermanKernal_diagonal<<<blocksPerGrid, threadsPerBlock>>>(
            d_gene1, len1, d_gene2, len2, d_score_matrix, d_max_score, k,
            matchScore, missMatchScore, gapPenalty
        );
    }
    
    // ---- 最高スコアの位置を特定するカーネルを起動 ----
    dim3 threadsPerBlock(16, 16);
    dim3 blocksPerGrid(
        (matrix_width + threadsPerBlock.x - 1) / threadsPerBlock.x,
        (matrix_height + threadsPerBlock.y - 1) / threadsPerBlock.y
    );
    FindMaxScorePositionKernal<<<blocksPerGrid, threadsPerBlock>>>(
        d_score_matrix, matrix_width, matrix_height, d_max_score, d_max_pos_x, d_max_pos_y, d_lock
    );

    int h_max_pos_x, h_max_pos_y;
    std::vector<int> h_score_matrix(matrix_size);

    cudaMemcpy(&h_max_pos_x, d_max_pos_x, sizeof(int), cudaMemcpyDeviceToHost);
    cudaMemcpy(&h_max_pos_y, d_max_pos_y, sizeof(int), cudaMemcpyDeviceToHost);
    cudaMemcpy(h_score_matrix.data(), d_score_matrix, matrix_size * sizeof(int), cudaMemcpyDeviceToHost);

    flatResult = SmithWatermanTraceback(h_score_matrix, matrix_width, flatGene1.data(), flatGene2.data(), h_max_pos_x, h_max_pos_y);

    cudaFree(d_gene1);
    cudaFree(d_gene2);
    cudaFree(d_score_matrix);
    cudaFree(d_max_score);
    cudaFree(d_max_pos_x);
    cudaFree(d_max_pos_y);
    cudaFree(d_lock);

    return {RemoveFlat(flatResult.first), RemoveFlat(flatResult.second)};
}

std::vector<float> GPU::CalculateFitness()
{
    const int N = geneNum;                                                                                                          // 配列の要素数
    size_t inSize = N * sizeof(int);                                                                                                // inputのサイズ(inputはpairNumを使用)
    size_t outSize = N * sizeof(float);                                                                                             // outputのサイズ
    std::vector<float> fitnessArray(N);                                                                                             // 結果を保存する配列

    int *device_pairNum;                                                                                                            // デバイス側のメモリの確保
    int *device_geneLen;
    float *device_fitnessArray;
    cudaMalloc((void**)&device_pairNum, inSize);                                                                                    // デバイスのメモリサイズの確保
    cudaMalloc((void**)&device_geneLen, inSize);
    cudaMalloc((void**)&device_fitnessArray, outSize);

    cudaMemcpy(device_pairNum, pairNum.data(), inSize, cudaMemcpyHostToDevice);                                                     // (ホスト -> デバイス) への入力データをコピー
    cudaMemcpy(device_geneLen, geneLen.data(), inSize, cudaMemcpyHostToDevice);

    int threadsPerBlock = 256;                                                                                                      // カーネル起動
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;

    CalculatingFitness<<<blocksPerGrid, threadsPerBlock>>>(device_pairNum, device_geneLen, device_fitnessArray, maxPair, 50, N);
    
    cudaMemcpy(fitnessArray.data(), device_fitnessArray, outSize, cudaMemcpyDeviceToHost);                                          // (デバイス -> ホスト) 出力結果をコピー

    cudaFree(device_pairNum);                                                                                                       // deviceメモリの解放
    cudaFree(device_fitnessArray);
    cudaFree(device_geneLen);

    return fitnessArray;
}

__global__ void GPUSmithWatermanKernal(const int *gene1, int len1, const int *gene2, int len2,
                                        int *score_matrix, int *max_score, int *max_pos_x, int *max_pos_y,
                                        int matchScore, int mismatchScore, int gapPenalty)
{
    int matrix_width = len2 + 1;
    int matrix_height = len1 + 1;

    int j = threadIdx.x; // 列
    int i = threadIdx.y; // 行

    if(i >= matrix_height || j >= matrix_width) // スレッドが担当する範囲外であるなら何もしない
    {
        return;
    }

    if(i == 0 || j == 0)                        // 0行目と0列目を0で埋める
    {
        score_matrix[i * matrix_width + j] = 0;
    }
    __syncthreads();                            // ブロック内の全スレッドが初期化を終えるまで待機

    for(int diag = 2; diag < matrix_width + matrix_height - 1; ++diag)
    {
        if((i > 0 && j > 0) && (i + j == diag)) // 現在のスレッド(i, j)が現在の対角線上にあるかチェック
        {
            int score_diag = score_matrix[(i - 1) * matrix_width + (j - 1)];
            int score_up = score_matrix[(i - 1) * matrix_width + j];
            int score_left = score_matrix[i * matrix_width + (j - 1)];

            int similarity = (gene1[i - 1] == gene2[j - 1]) ? matchScore : mismatchScore;
            
            score_diag += similarity;
            score_up += gapPenalty;
            score_left += gapPenalty;

            int current_score = max(0, max(score_diag, max(score_up, score_left)));
            score_matrix[i * matrix_width + j] = current_score;

            atomicMax(max_score, current_score);
        }
        __syncthreads();
    }
    __syncthreads();
    if (score_matrix[i * matrix_width + j] == *max_score)
    {
        // 最高スコアを持つセルが複数ある場合があるが、ここでは簡単化のため
        // 見つけたスレッドが自分の位置を書き込む (アトミック処理が望ましい)
        *max_pos_x = j;
        *max_pos_y = i;
    }
}

__global__ void GPUSmithWatermanKernal_diagonal(const int *gene1, int len1, const int *gene2, int len2,
                                                int *score_matrix, int *max_score, int diag_idx,
                                                int matchScore, int mismatchScore, int gapPenalty)
{
    int matrix_width = len2 + 1;
    int thread_idx_on_diag = blockIdx.x * blockDim.x + threadIdx.x;
    int i, j;

    if(diag_idx <= len2)
    {
        i = thread_idx_on_diag + 1;
        j = diag_idx - thread_idx_on_diag;
    }
    else
    {
        i = diag_idx - len2 + thread_idx_on_diag;
        j = len2 - thread_idx_on_diag;
    }

    if (i > len1 || j > len2 || i < 1 || j < 1)
    {
        return;
    }

    int score_diag = score_matrix[(i - 1) * matrix_width + (j - 1)];
    int score_up = score_matrix[(i - 1) * matrix_width + j];
    int score_left = score_matrix[i * matrix_width + (j - 1)];
    int similarity = (gene1[i - 1] == gene2[j - 1]) ? matchScore : mismatchScore;
    
    score_diag += similarity;
    score_up += gapPenalty;
    score_left += gapPenalty;

    int current_score = max(0, max(score_diag, max(score_up, score_left)));
    score_matrix[i * matrix_width + j] = current_score;

    atomicMax(max_score, current_score);
}

__global__ void FindMaxScorePositionKernal(const int* score_matrix, int matrix_width, int matrix_height, const int* max_score,
                                           int* max_pos_x, int* max_pos_y, int* lock_flag)
{
    int j = blockIdx.x * blockDim.x + threadIdx.x;
    int i = blockIdx.y * blockDim.y + threadIdx.y;

    if (i < matrix_height && j < matrix_width && *lock_flag == 0)
    {
        if (score_matrix[i * matrix_width + j] == *max_score)
        {
            // atomicCAS (Compare-And-Swap) を使って、
            // 最初に発見したスレッドだけが書き込めるようにする
            if (atomicCAS(lock_flag, 0, 1) == 0)
            {
                *max_pos_x = j;
                *max_pos_y = i;
            }
        }
    }
}

__global__ void CalculatingFitness(int *inPairNum, int *inGeneLen, float *outDeviceMem, int maxPair, int pairWeight, int element)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x; // グローバルインデックスの割り当て

    if(i < element)
    {
        if(inPairNum[i] == maxPair && maxPair > 0)
        {
            outDeviceMem[i] = maxPair * pairWeight * 10 - inGeneLen[i];
        }
        else
        {
            outDeviceMem[i] = inPairNum[i] * pairWeight - inGeneLen[i];
        }
    }
}