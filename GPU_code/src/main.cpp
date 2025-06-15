#include <iostream>
#include <vector>
#include <torch/torch.h> // LibTorchのヘッダー

int main() {
    std::cout << "LibTorch + CUDA GPU Example" << std::endl;

    // 1. CUDA (GPU) が利用可能かどうかのチェック
    if (torch::cuda::is_available())
    {
        std::cout << "CUDA is available! Running on GPU." << std::endl;
    }
    else
    {
        std::cout << "CUDA is NOT available. Falling back to CPU." << std::endl;
    }

    // 2. 使用するデバイスの決定
    // CUDAが利用可能ならGPU (CUDA) を使用し、そうでなければCPUを使用
    torch::Device device(torch::cuda::is_available() ? torch::kCUDA : torch::kCPU);

    std::cout << "Using device: " << device << std::endl;

    // 3. テンソル（行列）の定義
    // 比較のために大きめの行列を用意 (例: 1000x1000)
    int64_t size = 1000;
    std::cout << "Creating two " << size << "x" << size << " tensors..." << std::endl;

    // 0から1の間の乱数で初期化されたテンソルAを生成し、デバイスへ移動
    torch::Tensor a = torch::rand({size, size}).to(device);
    // 0から1の間の乱数で初期化されたテンソルBを生成し、デバイスへ移動
    torch::Tensor b = torch::rand({size, size}).to(device);

    // 4. 行列乗算の実行と時間計測
    std::cout << "Performing matrix multiplication..." << std::endl;

    auto start_time = std::chrono::high_resolution_clock::now();

    // 行列乗算 A * B
    torch::Tensor c = torch::matmul(a, b);

    // GPUを使用している場合、非同期処理のため同期をとる
    if (device.is_cuda())
    {
        torch::cuda::synchronize();
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    std::cout << "Matrix multiplication completed in " << duration.count() << " ms." << std::endl;

    // 5. 結果の確認（任意）
    // 結果テンソルcの一部をCPUにコピーして表示 (大規模なテンソル全体を表示すると時間がかかります)
    std::cout << "Result (first 3x3 block):\n" << c.slice(0, 0, 3).slice(1, 0, 3) << std::endl;

    std::cout << "Program finished successfully." << std::endl;

    return 0;
}