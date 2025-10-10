#include <IncludeList.hpp>

GPU::GPU(Logic::Data data, std::vector<int> GENELEN, std::vector<int> PAIRNUM, int GENENUM, int MAXPAIR)
{
    pairNum = PAIRNUM;
    geneNum = GENENUM;
    maxPair = MAXPAIR;
    geneLen = GENELEN;
}

__global__ void CalculatingFitness(int *inPairNum, int *inGeneLen, float *outDeviceMem, int maxPair, int pairWeight, int element);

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