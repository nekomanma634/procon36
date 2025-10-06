#include <IncludeList.hpp>

// GPU::GPU(Logic::Data data, std::vector<int> GENELEN, std::vector<int> PAIRNUM, int GENENUM, int MAXPAIR)
// {
//     pairNum = PAIRNUM;
//     geneNum = GENENUM;
//     maxPair = MAXPAIR;
//     geneLen = GENELEN;
// }

// GPU::GPU(std::vector<std::vector<int>> PARENT1_GENE, std::vector<std::vector<int>> PARENT2_GENE, int MATCHSCORE, int MISSMATCHSCORE, int GAPPENALTY)
// {
//     matchScore = MATCHSCORE;
//     missMatchScore = MISSMATCHSCORE;
//     gapPenalty = GAPPENALTY;
//     flatGene1 = FlatingGene(PARENT1_GENE);
//     flatGene2 = FlatingGene(PARENT2_GENE);
// }

// __global__ void GPUSmithWatermanKernal_diagonal(const int*, int, const int*, int, int*, int*, int, int, int, int);
// __global__ void FindMaxScorePositionKernal(const int*, int, int, const int*, int*, int*, int*);

// std::vector<int> GPU::FlatingGene(std::vector<std::vector<int>> gene)
// {
//     std::vector<int> flatGene;

//     for(int i = 0; i < gene.size(); i++)
//     {
//         flatGene.push_back(gene[i][0]*10000 + gene[i][1]*100 + gene[i][2]);
//     }

//     return flatGene;
// }

// std::vector<std::vector<int>> GPU::RemoveFlat(std::vector<int> flatGene)
// {
//     std::vector<std::vector<int>> resultGene;

//     for(int i = 0; i < flatGene.size(); i++)
//     {
//         resultGene.push_back({(flatGene[i] / 10000),((flatGene[i] / 100) % 100),(flatGene[i] % 100)});
//     }

//     return resultGene;
// }

// std::pair<std::vector<int>, std::vector<int>> GPU::SmithWatermanTraceback(const std::vector<int>& score_matrix, int matrix_width, const int* gene1, const int* gene2, int start_x, int start_y)
// {
//     std::vector<int> aligned1, aligned2;

//     int current_y = start_y;
//     int current_x = start_x;

//     while (score_matrix[current_y * matrix_width + current_x] != 0)
//     {
//         int current_score = score_matrix[current_y * matrix_width + current_x];

//         int score_diag = score_matrix[(current_y - 1) * matrix_width + (current_x - 1)];
//         int similarity = (gene1[current_y - 1] == gene2[current_x - 1]) ? matchScore : missMatchScore;

//         if (current_score == score_diag + similarity) // 左上から来た (Match or Mismatch)
//         {
//             aligned1.push_back(gene1[current_y - 1]);
//             aligned2.push_back(gene2[current_x - 1]);
//             current_y--;
//             current_x--;
//         }
//         else // 上または左から来た (Gap)
//         {
//             int score_up = score_matrix[(current_y - 1) * matrix_width + current_x];
//             if (current_score == score_up + gapPenalty) // 上から来た
//             {
//                 aligned1.push_back(gene1[current_y - 1]);
//                 aligned2.push_back(-1); // -1をギャップとして表現
//                 current_y--;
//             }
//             else // 左から来た
//             {
//                 aligned1.push_back(-1); // -1をギャップとして表現
//                 aligned2.push_back(gene2[current_x - 1]);
//                 current_x--;
//             }
//         }
//     }

//     // 結果は逆順になっているので反転させる
//     std::reverse(aligned1.begin(), aligned1.end());
//     std::reverse(aligned2.begin(), aligned2.end());

//     return {aligned1, aligned2};
// }

// std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>> GPU::GPUSmithWaterman()
// {
//     std::pair<std::vector<int>, std::vector<int>> flatResult;
//     const int len1 = flatGene1.size();
//     const int len2 = flatGene2.size();
//     const int matrix_width = len2 + 1;
//     const int matrix_height = len1 + 1;
//     const size_t matrix_size = (size_t)matrix_width * matrix_height;

//     int *d_gene1, *d_gene2, *d_score_matrix, *d_max_score, *d_max_pos_x, *d_max_pos_y, *d_lock;

//     cudaMalloc((void**)&d_gene1, len1 * sizeof(int));
//     cudaMalloc((void**)&d_gene2, len2 * sizeof(int));
//     cudaMalloc((void**)&d_score_matrix, matrix_size * sizeof(int));
//     cudaMalloc((void**)&d_max_score, sizeof(int));
//     cudaMalloc((void**)&d_max_pos_x, sizeof(int));
//     cudaMalloc((void**)&d_max_pos_y, sizeof(int));
//     cudaMalloc((void**)&d_lock, sizeof(int));

//     cudaMemcpy(d_gene1, flatGene1.data(), len1 * sizeof(int), cudaMemcpyHostToDevice);
//     cudaMemcpy(d_gene2, flatGene2.data(), len2 * sizeof(int), cudaMemcpyHostToDevice);
    
//     // デバイスメモリを0で初期化
//     cudaMemset(d_score_matrix, 0, matrix_size * sizeof(int));
//     cudaMemset(d_max_score, 0, sizeof(int));
//     cudaMemset(d_lock, 0, sizeof(int));

//     // ---- Wavefront: 対角線ごとにカーネルを起動 ----
//     int total_diagonals = len1 + len2;
//     for (int k = 1; k <= total_diagonals; ++k)
//     {
//         int num_threads_on_diag = std::min(k, std::min(len1, len2)) - std::max(0, k - std::max(len1, len2)) +1;
//         if(k > std::max(len1, len2)) num_threads_on_diag = len1 + len2 - k + 1;
//         if(k > len1) num_threads_on_diag = std::min(len1, len2+len1-k+1);
//         if(k > len2) num_threads_on_diag = std::min(len2, len1+len2-k+1);

//         if (num_threads_on_diag <= 0) continue;

//         int threadsPerBlock = 256;
//         int blocksPerGrid = (num_threads_on_diag + threadsPerBlock - 1) / threadsPerBlock;
        
//         GPUSmithWatermanKernal_diagonal<<<blocksPerGrid, threadsPerBlock>>>(
//             d_gene1, len1, d_gene2, len2, d_score_matrix, d_max_score, k,
//             matchScore, missMatchScore, gapPenalty
//         );
//     }
    
//     // ---- 最高スコアの位置を特定するカーネルを起動 ----
//     dim3 threadsPerBlock(16, 16);
//     dim3 blocksPerGrid(
//         (matrix_width + threadsPerBlock.x - 1) / threadsPerBlock.x,
//         (matrix_height + threadsPerBlock.y - 1) / threadsPerBlock.y
//     );
//     FindMaxScorePositionKernal<<<blocksPerGrid, threadsPerBlock>>>(
//         d_score_matrix, matrix_width, matrix_height, d_max_score, d_max_pos_x, d_max_pos_y, d_lock
//     );

//     int h_max_pos_x, h_max_pos_y;
//     std::vector<int> h_score_matrix(matrix_size);

//     cudaMemcpy(&h_max_pos_x, d_max_pos_x, sizeof(int), cudaMemcpyDeviceToHost);
//     cudaMemcpy(&h_max_pos_y, d_max_pos_y, sizeof(int), cudaMemcpyDeviceToHost);
//     cudaMemcpy(h_score_matrix.data(), d_score_matrix, matrix_size * sizeof(int), cudaMemcpyDeviceToHost);

//     flatResult = SmithWatermanTraceback(h_score_matrix, matrix_width, flatGene1.data(), flatGene2.data(), h_max_pos_x, h_max_pos_y);

//     cudaFree(d_gene1);
//     cudaFree(d_gene2);
//     cudaFree(d_score_matrix);
//     cudaFree(d_max_score);
//     cudaFree(d_max_pos_x);
//     cudaFree(d_max_pos_y);
//     cudaFree(d_lock);

//     return {RemoveFlat(flatResult.first), RemoveFlat(flatResult.second)};
// }

// std::vector<float> GPU::CalculateFitness()
// {
//     const int N = geneNum;                                                                                                          // 配列の要素数
//     size_t inSize = N * sizeof(int);                                                                                                // inputのサイズ(inputはpairNumを使用)
//     size_t outSize = N * sizeof(float);                                                                                             // outputのサイズ
//     std::vector<float> fitnessArray(N);                                                                                             // 結果を保存する配列

//     int *device_pairNum;                                                                                                            // デバイス側のメモリの確保
//     int *device_geneLen;
//     float *device_fitnessArray;
//     cudaMalloc((void**)&device_pairNum, inSize);                                                                                    // デバイスのメモリサイズの確保
//     cudaMalloc((void**)&device_geneLen, inSize);
//     cudaMalloc((void**)&device_fitnessArray, outSize);

//     cudaMemcpy(device_pairNum, pairNum.data(), inSize, cudaMemcpyHostToDevice);                                                     // (ホスト -> デバイス) への入力データをコピー
//     cudaMemcpy(device_geneLen, geneLen.data(), inSize, cudaMemcpyHostToDevice);

//     int threadsPerBlock = 256;                                                                                                      // カーネル起動
//     int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;

//     CalculatingFitness<<<blocksPerGrid, threadsPerBlock>>>(device_pairNum, device_geneLen, device_fitnessArray, maxPair, 50, N);
    
//     cudaMemcpy(fitnessArray.data(), device_fitnessArray, outSize, cudaMemcpyDeviceToHost);                                          // (デバイス -> ホスト) 出力結果をコピー

//     cudaFree(device_pairNum);                                                                                                       // deviceメモリの解放
//     cudaFree(device_fitnessArray);
//     cudaFree(device_geneLen);

//     return fitnessArray;
// }

__global__ void GPUSmithWatermanKernal_diagonal(const int* gene1, int len1, const int* gene2, int len2,
                                                int* score_matrix, int* max_score, int diag_idx,
                                                int matchScore, int mismatchScore, int gapPenalty);

__global__ void FindMaxScorePositionKernal(const int* score_matrix, int matrix_width, int matrix_height, const int* max_score,
                                           int* max_pos_x, int* max_pos_y, int* lock_flag);

__global__ void CalculatingFitness(int *inPairNum, int *inGeneLen, float *outDeviceMem, int maxPair, int pairWeight, int element);


// MODIFIED: コンストラクタで、必要なメモリを最大サイズで一度だけ確保する
GPU::GPU(int maxGeneLen, int maxPopulationSize)
    : max_gene_len_(maxGeneLen), max_population_size_(maxPopulationSize)
{
    // --- Smith-Waterman用のメモリを最大サイズで確保 ---
    const size_t max_matrix_size = (size_t)(maxGeneLen + 1) * (maxGeneLen + 1);
    cudaMalloc((void**)&d_gene1, maxGeneLen * sizeof(int));
    cudaMalloc((void**)&d_gene2, maxGeneLen * sizeof(int));
    cudaMalloc((void**)&d_score_matrix, max_matrix_size * sizeof(int));
    cudaMalloc((void**)&d_max_score, sizeof(int));
    cudaMalloc((void**)&d_max_pos_x, sizeof(int));
    cudaMalloc((void**)&d_max_pos_y, sizeof(int));
    cudaMalloc((void**)&d_lock, sizeof(int));

    // --- Fitness計算用のメモリを最大サイズで確保 ---
    size_t population_mem_size = maxPopulationSize * sizeof(int);
    size_t fitness_mem_size = maxPopulationSize * sizeof(float);
    cudaMalloc((void**)&device_pairNum, population_mem_size);
    cudaMalloc((void**)&device_geneLen, population_mem_size);
    cudaMalloc((void**)&device_fitnessArray, fitness_mem_size);
}

// ADDED: デストラクタで、確保したすべてのメモリを一度だけ解放する
GPU::~GPU()
{
    cudaFree(d_gene1);
    cudaFree(d_gene2);
    cudaFree(d_score_matrix);
    cudaFree(d_max_score);
    cudaFree(d_max_pos_x);
    cudaFree(d_max_pos_y);
    cudaFree(d_lock);
    cudaFree(device_pairNum);
    cudaFree(device_geneLen);
    cudaFree(device_fitnessArray);
}

// MODIFIED: GPUSmithWatermanはメモリ確保を行わず、引数で渡されたデータで計算に専念する
std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>>
GPU::GPUSmithWaterman(const std::vector<std::vector<int>>& parent1_gene,
                     const std::vector<std::vector<int>>& parent2_gene,
                     int matchScore, int missMatchScore, int gapPenalty)
{
    std::vector<int> flatGene1 = FlatingGene(parent1_gene);
    std::vector<int> flatGene2 = FlatingGene(parent2_gene);

    const int len1 = flatGene1.size();
    const int len2 = flatGene2.size();

    // 安全性チェック: 確保したメモリサイズを超えていないか確認
    if (len1 > max_gene_len_ || len2 > max_gene_len_) {
        throw std::runtime_error("Gene length exceeds pre-allocated GPU memory size.");
    }
    
    const int matrix_width = len2 + 1;
    const int matrix_height = len1 + 1;
    const size_t matrix_size = (size_t)matrix_width * matrix_height;

    // REMOVED: このメソッド内での cudaMalloc/cudaFree はすべて削除

    // データのコピーと初期化
    cudaMemcpy(d_gene1, flatGene1.data(), len1 * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_gene2, flatGene2.data(), len2 * sizeof(int), cudaMemcpyHostToDevice);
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

    // 結果のコピーバック
    int h_max_pos_x, h_max_pos_y;
    std::vector<int> h_score_matrix(matrix_size);
    cudaMemcpy(&h_max_pos_x, d_max_pos_x, sizeof(int), cudaMemcpyDeviceToHost);
    cudaMemcpy(&h_max_pos_y, d_max_pos_y, sizeof(int), cudaMemcpyDeviceToHost);
    cudaMemcpy(h_score_matrix.data(), d_score_matrix, matrix_size * sizeof(int), cudaMemcpyDeviceToHost);

    // トレースバック
    std::pair<std::vector<int>, std::vector<int>> flatResult = SmithWatermanTraceback(
        h_score_matrix, matrix_width, flatGene1, flatGene2,
        h_max_pos_x, h_max_pos_y, matchScore, missMatchScore, gapPenalty);

    return {RemoveFlat(flatResult.first), RemoveFlat(flatResult.second)};
}

// MODIFIED: CalculateFitnessも同様にリファクタリング
std::vector<float> GPU::CalculateFitness(const std::vector<int>& geneLen, const std::vector<int>& pairNum, int maxPair, int pairWeight)
{
    const int N = geneLen.size();
    
    // 安全性チェック
    if (N > max_population_size_) {
        throw std::runtime_error("Population size exceeds pre-allocated GPU memory size.");
    }

    size_t inSize = N * sizeof(int);
    size_t outSize = N * sizeof(float);
    std::vector<float> fitnessArray(N);

    // REMOVED: このメソッド内での cudaMalloc/cudaFree はすべて削除

    cudaMemcpy(device_pairNum, pairNum.data(), inSize, cudaMemcpyHostToDevice);
    cudaMemcpy(device_geneLen, geneLen.data(), inSize, cudaMemcpyHostToDevice);

    int threadsPerBlock = 256;
    int blocksPerGrid = (N + threadsPerBlock - 1) / threadsPerBlock;
    CalculatingFitness<<<blocksPerGrid, threadsPerBlock>>>(device_pairNum, device_geneLen, device_fitnessArray, maxPair, pairWeight, N);
    
    cudaMemcpy(fitnessArray.data(), device_fitnessArray, outSize, cudaMemcpyDeviceToHost);

    return fitnessArray;
}


// --- ヘルパー関数 (変更なし、またはバグ修正のみ) ---

std::vector<int> GPU::FlatingGene(const std::vector<std::vector<int>>& gene)
{
    std::vector<int> flatGene;
    for(const auto& g : gene)
    {
        flatGene.push_back(g[0]*10000 + g[1]*100 + g[2]);
    }
    return flatGene;
}

// MODIFIED: ギャップ(-1)を処理できるようにバグを修正
std::vector<std::vector<int>> GPU::RemoveFlat(const std::vector<int>& flatGene)
{
    std::vector<std::vector<int>> resultGene;
    resultGene.reserve(flatGene.size()); // 事前にメモリを確保
    for(int val : flatGene)
    {
        if (val == -1) // ギャップの場合
        {
            resultGene.push_back({-1, -1, -1});
        }
        else // 通常の遺伝子の場合
        {
            resultGene.push_back({(val / 10000), ((val / 100) % 100), (val % 100)});
        }
    }
    return resultGene;
}

std::pair<std::vector<int>, std::vector<int>> GPU::SmithWatermanTraceback(
    const std::vector<int>& score_matrix, int matrix_width,
    const std::vector<int>& flatGene1, const std::vector<int>& flatGene2,
    int start_x, int start_y, int matchScore, int missMatchScore, int gapPenalty)
{
    std::vector<int> aligned1, aligned2;
    int current_y = start_y;
    int current_x = start_x;

    while (current_y > 0 && current_x > 0 && score_matrix[current_y * matrix_width + current_x] != 0)
    {
        int current_score = score_matrix[current_y * matrix_width + current_x];
        int score_diag = score_matrix[(current_y - 1) * matrix_width + (current_x - 1)];
        int similarity = (flatGene1[current_y - 1] == flatGene2[current_x - 1]) ? matchScore : missMatchScore;

        if (current_score == score_diag + similarity)
        {
            aligned1.push_back(flatGene1[current_y - 1]);
            aligned2.push_back(flatGene2[current_x - 1]);
            current_y--;
            current_x--;
        }
        else
        {
            int score_up = score_matrix[(current_y - 1) * matrix_width + current_x];
            if (current_score == score_up + gapPenalty)
            {
                aligned1.push_back(flatGene1[current_y - 1]);
                aligned2.push_back(-1);
                current_y--;
            }
            else
            {
                aligned1.push_back(-1);
                aligned2.push_back(flatGene2[current_x - 1]);
                current_x--;
            }
        }
    }
    std::reverse(aligned1.begin(), aligned1.end());
    std::reverse(aligned2.begin(), aligned2.end());
    return {aligned1, aligned2};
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