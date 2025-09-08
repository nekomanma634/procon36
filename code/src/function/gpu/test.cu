// # include <stdio.h>
// # include <cuda.h>

// __global__ void my_kernel(long long *clocks)
// {
//     // 開始時間を記録
//     long long start = clock64();
//     printf("Start Clock : %ld\n", start);
//     // 終了時間を記録
//     clocks[0] = clock64() - start;
// }