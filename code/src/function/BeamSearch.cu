#include <IncludeList.hpp>

// int BeamSearch::CalculateFitness(std::vector<std::vector<int>> opsss)
// {
//     Data temp = BS_Data;
//     BeseResultData(temp, opsss);

//     int pairNum = CountPair(temp);
//     int maxPair = temp.map.size() * temp.map.size() / 2;
//     int pairWeight = 500;
//     float fitness = 0.0f;

//     if(pairNum == maxPair && maxPair > 0)
//     {
//         fitness = maxPair * pairWeight * 10 - opsss.size();
//     }
//     else
//     {
//         fitness = pairNum * pairWeight - opsss.size();
//     }

//     return fitness;
// }

// std::vector<int> BeamSearch::Selectops()
// {
//     std::random_device rd;
//     std::mt19937 gen(rd());

//     int Axis = RotateAxis(BS_Data);

//     std::vector<int> numbers(Axis);
//     std::iota(numbers.begin(), numbers.end(), 1);
//     std::shuffle(numbers.begin(), numbers.end(), gen);
//     std::uniform_int_distribution<> distrib(1, Axis);

//     int randAxisPoint = distrib(gen);
//     int n = RotateSize(BS_Data, 0, randAxisPoint);
//     int x = AxisElementX(BS_Data, randAxisPoint);
//     int y = AxisElementY(BS_Data, randAxisPoint);

//     return {x, y, n};

// }

// std::vector<std::vector<int>> BeamSearch::RunBS()
// {
//     // [変更点1] ビーム（複数の解候補）を保持する2次元配列を定義
//     // 各要素が 하나의 해 (vector<vector<int>>)
//     std::vector<std::vector<std::vector<int>>> beam;
//     beam.push_back({}); // 初期状態として空の解を追加

//     int max_steps = 5000; // 無限ループを防ぐための最大ステップ数
//     std::vector<std::vector<int>> best_solution; // 今まで見つかった中で最高の解
//     float best_fitness = 0.0f; // マイナス無限大で初期化

//     for (int step = 0; step < max_steps; ++step)
//     {
//         // [変更点2] 次のビーム候補をすべて格納するリスト
//         // {評価値, 解} のペアを格納
//         std::vector<std::pair<float, std::vector<std::vector<int>>>> candidates;

//         // 現在のビーム内の各解候補に対して、次の手を試す
//         for (const auto& current_path : beam)
//         {
//             int candidates_per_path = 10; // 1つのパスから生成する次の候補数
//             for (int i = 0; i < candidates_per_path; ++i)
//             {
//                 // 新しい手を生成
//                 std::vector<int> next_op = Selectops();

//                 // 現在のパスに新しい手を追加して、新しい候補パスを作成
//                 std::vector<std::vector<int>> new_path = current_path;
//                 new_path.push_back(next_op);

//                 // 評価値を計算して候補リストに追加
//                 float fitness = CalculateFitness(new_path);
//                 candidates.push_back({fitness, new_path});
//             }
//         }

//         // [変更点3] 全ての候補を評価値の降順でソート
//         std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
//             return a.first > b.first;
//         });

//         // [変更点4] 新しいビームを構築
//         beam.clear();
//         for (size_t i = 0; i < candidates.size() && i < beamWidth; ++i)
//         {
//             beam.push_back(candidates[i].second);
//         }

//         // 現在の最良解を更新
//         if (!beam.empty() && candidates[0].first > best_fitness) {
//             best_fitness = candidates[0].first;
//             best_solution = beam[0];
//         }

//         // 終了条件のチェック
//         Data tempdata = BS_Data;
//         BeseResultData(tempdata, best_solution);
//         if (CountPair(tempdata) == (tempdata.map.size() * tempdata.map.size() / 2)) {
//             std::cout << "\nSolution Found!\n";
//             break; // 全ペア完成したら終了
//         }
        
//         if (step % 100 == 0)
//         {
//             std::cout << "\nStep: " << step << ", Best Fitness: " << best_fitness << ", Ops size: " << best_solution.size() << ", Pair count: " << CountPair(tempdata);
//         }
//     }

//     return best_solution; // 見つかった最良の解を返す
// }







// // (CalculateFitness関数とSelectops関数は変更ありません)
// int BeamSearch::CalculateFitness(std::vector<std::vector<int>> opsss)
// {
//     Data temp = BS_Data;
//     BeseResultData(temp, opsss);

//     int pairNum = CountPair(temp);
//     int maxPair = temp.map.size() * temp.map.size() / 2;
//     int pairWeight = 500;
//     float fitness = 0.0f;

//     if(pairNum == maxPair && maxPair > 0)
//     {
//         fitness = maxPair * pairWeight * 10 - opsss.size();
//     }
//     else
//     {
//         fitness = pairNum * pairWeight - opsss.size();
//     }

//     return fitness;
// }

// std::vector<int> BeamSearch::Selectops()
// {
//     std::random_device rd;
//     std::mt19937 gen(rd());

//     int Axis = RotateAxis(BS_Data);

//     std::vector<int> numbers(Axis);
//     std::iota(numbers.begin(), numbers.end(), 1);
//     std::shuffle(numbers.begin(), numbers.end(), gen);
//     std::uniform_int_distribution<> distrib(1, Axis);

//     int randAxisPoint = distrib(gen);
//     int n = RotateSize(BS_Data, 0, randAxisPoint);
//     int x = AxisElementX(BS_Data, randAxisPoint);
//     int y = AxisElementY(BS_Data, randAxisPoint);

//     return {x, y, n};
// }

// // 高速化対応版 RunBS
// std::vector<std::vector<int>> BeamSearch::RunBS()
// {
//     std::vector<std::vector<std::vector<int>>> beam;
//     beam.push_back({}); // 初期状態として空の解を追加

//     int max_steps = 5000; // 無限ループを防ぐための最大ステップ数
//     std::vector<std::vector<int>> best_solution; // 今まで見つかった中で最高の解
//     float best_fitness = 0.0f; // マイナス無限大で初期化

//     // [高速化対応1] 利用可能なCPUスレッド数を取得
//     unsigned int num_threads = std::thread::hardware_concurrency();
//     if (num_threads == 0) {
//         num_threads = 2; // 取得できない場合のデフォルト値
//     }

//     for (int step = 0; step < max_steps; ++step)
//     {
//         // [高速化対応2] 全スレッドの結果を統合するための共有リストと、それへのアクセスを保護するミューテックス
//         std::vector<std::pair<float, std::vector<std::vector<int>>>> candidates;
//         std::mutex candidates_mutex;

//         std::vector<std::thread> threads;

//         // 各スレッドが実行する処理内容を定義
//         auto worker_task = [&](int thread_id) {
//             // 各スレッドは、他のスレッドと競合しないようにローカルなリストに結果を保存する
//             std::vector<std::pair<float, std::vector<std::vector<int>>>> local_candidates;

//             // beam内のパスを各スレッドに均等に割り振って処理させる
//             for (size_t i = thread_id; i < beam.size(); i += num_threads) {
//                 const auto& current_path = beam[i];
//                 int candidates_per_path = 10;
//                 for (int j = 0; j < candidates_per_path; ++j) {
//                     std::vector<int> next_op = Selectops();
//                     std::vector<std::vector<int>> new_path = current_path;
//                     new_path.push_back(next_op);
//                     float fitness = CalculateFitness(new_path);
//                     local_candidates.push_back({fitness, new_path});
//                 }
//             }

//             // [高速化対応3] 最後に一度だけロックを取得し、ローカルリストの結果を共有リストにマージする
//             {
//                 std::lock_guard<std::mutex> lock(candidates_mutex);
//                 candidates.insert(candidates.end(), local_candidates.begin(), local_candidates.end());
//             }
//         };

//         // スレッドを起動
//         for (unsigned int i = 0; i < num_threads; ++i) {
//             threads.emplace_back(worker_task, i);
//         }

//         // 全てのスレッドの処理が終わるのを待つ
//         for (auto& th : threads) {
//             th.join();
//         }
        
//         // --- ここから下は並列処理を行わない（マスターースレッドのみが実行）---

//         // 全ての候補を評価値の降順でソート
//         std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
//             return a.first > b.first;
//         });

//         // 新しいビームを構築
//         beam.clear();
//         for (size_t i = 0; i < candidates.size() && i < beamWidth; ++i) {
//             beam.push_back(candidates[i].second);
//         }

//         // 現在の最良解を更新
//         if (!candidates.empty() && candidates[0].first > best_fitness) {
//             best_fitness = candidates[0].first;
//             best_solution = candidates[0].second;
//         }

//         // 終了条件のチェック
//         if (!best_solution.empty()) {
//             Data tempdata = BS_Data;
//             BeseResultData(tempdata, best_solution);
//             if (CountPair(tempdata) == (tempdata.map.size() * tempdata.map.size() / 2)) {
//                 std::cout << "\nSolution Found!\n";
//                 break; // 全ペア完成したら終了
//             }

//             if (step % 100 == 0)
//             {
//                  std::cout << "\nStep: " << step << ", Best Fitness: " << best_fitness << ", Ops size: " << best_solution.size() << ", Pair count: " << CountPair(tempdata);
//             }
//         }
//     }

//     return best_solution; // 見つかった最良の解を返す
// }












// int BeamSearch::CalculateFitness(std::vector<std::vector<int>> opsss)
// {
//     Data temp = BS_Data;
//     BeseResultData(temp, opsss);

//     int pairNum = CountPair(temp);
//     int maxPair = temp.map.size() * temp.map.size() / 2;
//     int pairWeight = 500;
//     float fitness = 0.0f;

//     if(pairNum == maxPair && maxPair > 0)
//     {
//         fitness = maxPair * pairWeight * 10 - opsss.size();
//     }
//     else
//     {
//         fitness = pairNum * pairWeight - opsss.size();
//     }

//     return fitness;
// }

// // この候補生成関数も、各スレッドから呼び出されます。
// // 関数自体のロジックに変更はありません。
// std::vector<int> BeamSearch::Selectops()
// {
//     // 各スレッドで乱数生成器が作られるため、シードの重複を気にする必要がありません。
//     std::random_device rd;
//     std::mt19937 gen(rd());

//     int Axis = RotateAxis(BS_Data);

//     // Axisが0以下の場合のエラーハンドリング
//     if (Axis <= 0) {
//         return {}; // 空のベクターを返す
//     }

//     std::vector<int> numbers(Axis);
//     std::iota(numbers.begin(), numbers.end(), 1);
//     std::shuffle(numbers.begin(), numbers.end(), gen);
//     std::uniform_int_distribution<> distrib(1, Axis);

//     int randAxisPoint = distrib(gen);
//     int n = RotateSize(BS_Data, 0, randAxisPoint);
//     int x = AxisElementX(BS_Data, randAxisPoint);
//     int y = AxisElementY(BS_Data, randAxisPoint);

//     return {x, y, n};
// }

// // RunBS関数を、CPUのマルチスレッドを活用するように修正したものです。
// std::vector<std::vector<int>> BeamSearch::RunBS()
// {
//     // ビーム（解候補のリスト）を初期化
//     std::vector<std::vector<std::vector<int>>> beam;
//     beam.push_back({}); // 空の操作リストを初期解として設定

//     int max_steps = 5000; // 無限ループを避けるための最大ステップ数
//     std::vector<std::vector<int>> best_solution; //探索全体を通して最も良かった解
//     float best_fitness = -100.0f; // 比較用の初期値としてマイナス無限大を設定

//     // 1. PCに搭載されているCPUの同時実行可能なスレッド数を取得
//     unsigned int num_threads = std::thread::hardware_concurrency();
//     if (num_threads == 0) {
//         num_threads = 2; // 取得に失敗した場合のデフォルト値
//     }

//     // メインの探索ループ
//     for (int step = 0; step < max_steps; ++step)
//     {
//         // 全スレッドの計算結果を安全に集約するための共有リストと「鍵」（mutex）
//         std::vector<std::pair<float, std::vector<std::vector<int>>>> candidates;
//         std::mutex candidates_mutex;

//         // スレッドを管理するためのリスト
//         std::vector<std::thread> threads;

//         // 2. 各スレッドに実行させる処理内容を定義
//         auto worker_task = [&](int thread_id) {
//             // 他のスレッドと干渉しない、スレッド専用のローカルな結果リスト
//             std::vector<std::pair<float, std::vector<std::vector<int>>>> local_candidates;

//             // 担当する仕事を計算し、処理を実行
//             for (size_t i = thread_id; i < beam.size(); i += num_threads) {
//                 const auto& current_path = beam[i];
//                 int candidates_per_path = 10;
//                 for (int j = 0; j < candidates_per_path; ++j) {
//                     std::vector<int> next_op = Selectops();
//                     if (next_op.empty()) continue; // 不正な操作はスキップ

//                     std::vector<std::vector<int>> new_path = current_path;
//                     new_path.push_back(next_op);
//                     float fitness = CalculateFitness(new_path);
//                     local_candidates.push_back({fitness, new_path});
//                 }
//             }

//             // 自分の仕事が終わったら、「鍵」を使って共有リストに結果を書き込む
//             {
//                 std::lock_guard<std::mutex> lock(candidates_mutex);
//                 candidates.insert(candidates.end(), local_candidates.begin(), local_candidates.end());
//             }
//         };

//         // 3. CPUのコア数分スレッドを起動し、並列処理を開始
//         for (unsigned int i = 0; i < num_threads; ++i) {
//             threads.emplace_back(worker_task, i);
//         }

//         // 4. 全ての並列処理が終わるまで待機
//         for (auto& th : threads) {
//             th.join();
//         }
        
//         // 5. 全ての結果が集まった後、評価値の高い順にソート
//         std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
//             return a.first > b.first;
//         });

//         // 6. ソート結果の上位から、次のステップに引き継ぐ解候補（ビーム）を選択
//         beam.clear();
//         for (size_t i = 0; i < candidates.size() && i < beamWidth; ++i) {
//             beam.push_back(candidates[i].second);
//         }

//         // 全体を通した最良解を更新
//         if (!candidates.empty() && candidates[0].first > best_fitness) {
//             best_fitness = candidates[0].first;
//             best_solution = candidates[0].second;
//         }

//         // 終了条件をチェック
//         if (!best_solution.empty()) {
//             Data tempdata = BS_Data;
//             BeseResultData(tempdata, best_solution);
//             if (CountPair(tempdata) == (tempdata.map.size() * tempdata.map.size() / 2)) {
//                 std::cout << "\nSolution Found!\n";
//                 break; // 全てのペアが完成したらループを抜ける
//             }

//             // 100ステップごとに進捗を表示
//             if (step % 100 == 0) {
//                  std::cout << "\nStep: " << step << ", Best Fitness: " << best_fitness << ", Ops size: " << best_solution.size() << ", Pair count: " << CountPair(tempdata);
//             }
//         }
//     }

//     return best_solution; //最終的に見つかった最も良い解を返す
// }














// __device__ void device_Rotation(int* map, int x, int y, int size, int map_size)
// {
//     // size x size の正方形の外周を時計回りに90度回転させる
//     for (int i = 0; i < size / 2; ++i) {
//         for (int j = 0; j < size - 1 - 2 * i; ++j) {
//             int current_x = x + i;
//             int current_y = y + i;
//             int current_size = size - 2 * i;

//             // (y, x) -> (y, x+j)
//             int temp = map[(current_y) * map_size + (current_x + j)];

//             // (y+size-1-j, x) -> (y, x+j)
//             map[(current_y) * map_size + (current_x + j)] = map[(current_y + current_size - 1 - j) * map_size + current_x];

//             // (y+size-1, x+size-1-j) -> (y+size-1-j, x)
//             map[(current_y + current_size - 1 - j) * map_size + current_x] = map[(current_y + current_size - 1) * map_size + (current_x + current_size - 1 - j)];

//             // (y+j, x+size-1) -> (y+size-1, x+size-1-j)
//             map[(current_y + current_size - 1) * map_size + (current_x + current_size - 1 - j)] = map[(current_y + j) * map_size + (current_x + current_size - 1)];

//             // temp -> (y+j, x+size-1)
//             map[(current_y + j) * map_size + (current_x + current_size - 1)] = temp;
//         }
//     }
// }

// /**
//  * @brief GPU上で完成したペアの数を数えるデバイス関数
//  * @param map 対象のマップデータ (1次元配列)
//  * @param map_size マップの一辺のサイズ
//  * @return 完成したペアの数
//  */
// __device__ int device_CountPair(int* map, int map_size)
// {
//     int pair_count = 0;
//     int num_elements = map_size * map_size;
//     int max_val = 0;
//     for (int i = 0; i < num_elements; ++i) {
//         if (map[i] > max_val) {
//             max_val = map[i];
//         }
//     }

//     // 各要素についてペアを探す
//     for (int val = 0; val <= max_val; ++val) {
//         int pos1 = -1, pos2 = -1;
//         for (int i = 0; i < num_elements; ++i) {
//             if (map[i] == val) {
//                 if (pos1 == -1) pos1 = i;
//                 else {
//                     pos2 = i;
//                     break;
//                 }
//             }
//         }

//         if (pos1 != -1 && pos2 != -1) {
//             int y1 = pos1 / map_size;
//             int x1 = pos1 % map_size;
//             int y2 = pos2 / map_size;
//             int x2 = pos2 % map_size;

//             if ((y1 == y2 && abs(x1 - x2) == 1) || (x1 == x2 && abs(y1 - y2) == 1)) {
//                 pair_count++;
//             }
//         }
//     }
//     return pair_count;
// }

// // =================================================================
// // 1. CUDAカーネル関数 (GPU上で並列実行されるメイン処理)
// // =================================================================

// /**
//  * @brief 多数の候補解の適合度をGPUで並列計算するカーネル
//  * @param initial_map 問題の初期盤面 (デバイスメモリ)
//  * @param all_paths 全候補解の操作リストをフラット化したもの (デバイスメモリ)
//  * @param path_indices 各候補解の開始インデックス (デバイスメモリ)
//  * @param path_lengths 各候補解の操作数 (デバイスメモリ)
//  * @param fitness_scores 計算結果を格納する配列 (デバイスメモリ)
//  * @param num_candidates 候補解の総数
//  * @param map_size マップの一辺のサイズ
//  */
// __global__ void CalculateFitnessKernel(
//     const int* initial_map,
//     const int* all_paths,
//     const int* path_indices,
//     const int* path_lengths,
//     float* fitness_scores,
//     int num_candidates,
//     int map_size)
// {
//     // 各スレッドに一意のIDを割り当てる
//     int idx = blockIdx.x * blockDim.x + threadIdx.x;

//     // 担当する候補解がなければ終了
//     if (idx >= num_candidates) return;

//         // map_sizeに基づいて動的にローカルメモリを確保
//     int* local_map = new int[map_size * map_size];
//     if (local_map == nullptr) {
//         // メモリ確保に失敗した場合は何もしない
//         return;
//     }

//     for (int i = 0; i < map_size * map_size; ++i) {
//         local_map[i] = initial_map[i];
//     }


//     // 担当する操作リストを取得し、ローカルマップに適用
//     int start_index = path_indices[idx];
//     int len = path_lengths[idx];
//     for (int i = 0; i < len; ++i) {
//         int op_idx = (start_index + i) * 3;
//         int x = all_paths[op_idx];
//         int y = all_paths[op_idx + 1];
//         int s = all_paths[op_idx + 2];
//         device_Rotation(local_map, x, y, s, map_size);
//     }

//     // 適合度を計算
//     int pairNum = device_CountPair(local_map, map_size);
//     int maxPair = (map_size * map_size) / 2;
//     int pairWeight = 500;
//     float fitness = 0.0f;

//     if (pairNum == maxPair && maxPair > 0) {
//         fitness = maxPair * pairWeight * 10 - len;
//     } else {
//         fitness = pairNum * pairWeight - len;
//     }

//     // 結果をグローバルメモリに書き込む
//     fitness_scores[idx] = fitness;
//     delete[] local_map;
// }


// // =================================================================
// // 3. ホスト側ラッパー関数 (CPUからGPU処理を呼び出す)
// // =================================================================

// /**
//  * @brief 候補解群の適合度計算をGPUに依頼するラッパー関数
//  * @param base_map 問題の初期盤面 (2D vector)
//  * @param candidates_paths 候補解のリスト (3D vector)
//  * @param fitness_scores 結果を格納するvector (参照渡し)
//  * @param map_size マップの一辺のサイズ
//  */
// void BeamSearch::run_fitness_calculation_on_gpu(
//     const std::vector<std::vector<int>>& base_map, // ← 2次元vectorに変更
//     const std::vector<std::vector<std::vector<int>>>& candidates_paths,
//     std::vector<float>& fitness_scores,
//     int map_size
// )
// {
//     int num_candidates = candidates_paths.size();
//     if (num_candidates == 0) return;

//     // --- データ準備 (CPU側) ---
//     // 2Dマップを1Dにフラット化
//     std::vector<int> flat_base_map;
//     for (const auto& row : base_map) {
//         flat_base_map.insert(flat_base_map.end(), row.begin(), row.end());
//     }

//     // 全てのパスを1つの巨大な1D配列にフラット化
//     std::vector<int> all_paths_flat;
//     std::vector<int> path_indices(num_candidates);
//     std::vector<int> path_lengths(num_candidates);
//     int current_index = 0;
//     for (int i = 0; i < num_candidates; ++i) {
//         path_indices[i] = current_index;
//         path_lengths[i] = candidates_paths[i].size();
//         for (const auto& op : candidates_paths[i]) {
//             all_paths_flat.insert(all_paths_flat.end(), op.begin(), op.end());
//         }
//         current_index += path_lengths[i];
//     }

//     // --- GPUメモリ確保とデータ転送 (Host to Device) ---
//     int *d_initial_map, *d_all_paths, *d_path_indices, *d_path_lengths;
//     float *d_fitness_scores;

//     cudaMalloc(&d_initial_map, flat_base_map.size() * sizeof(int));
//     cudaMalloc(&d_all_paths, all_paths_flat.size() * sizeof(int));
//     cudaMalloc(&d_path_indices, path_indices.size() * sizeof(int));
//     cudaMalloc(&d_path_lengths, path_lengths.size() * sizeof(int));
//     cudaMalloc(&d_fitness_scores, num_candidates * sizeof(float));

//     cudaMemcpy(d_initial_map, flat_base_map.data(), flat_base_map.size() * sizeof(int), cudaMemcpyHostToDevice);
//     cudaMemcpy(d_all_paths, all_paths_flat.data(), all_paths_flat.size() * sizeof(int), cudaMemcpyHostToDevice);
//     cudaMemcpy(d_path_indices, path_indices.data(), path_indices.size() * sizeof(int), cudaMemcpyHostToDevice);
//     cudaMemcpy(d_path_lengths, path_lengths.data(), path_lengths.size() * sizeof(int), cudaMemcpyHostToDevice);

//     // --- カーネル起動 ---
//     int threadsPerBlock = 256;
//     int blocksPerGrid = (num_candidates + threadsPerBlock - 1) / threadsPerBlock;
//     CalculateFitnessKernel<<<blocksPerGrid, threadsPerBlock>>>(
//         d_initial_map, d_all_paths, d_path_indices, d_path_lengths,
//         d_fitness_scores, num_candidates, map_size
//     );

//     // --- 結果の転送 (Device to Host) ---
//     fitness_scores.resize(num_candidates);
//     cudaMemcpy(fitness_scores.data(), d_fitness_scores, num_candidates * sizeof(float), cudaMemcpyDeviceToHost);

//     // --- GPUメモリ解放 ---
//     cudaFree(d_initial_map);
//     cudaFree(d_all_paths);
//     cudaFree(d_path_indices);
//     cudaFree(d_path_lengths);
//     cudaFree(d_fitness_scores);
// }


// // =================================================================
// // 4. メインロジック (ビームサーチ本体)
// // =================================================================

// // Selectops関数はCPUで実行するため変更なし
// std::vector<int> BeamSearch::Selectops()
// {
//     std::random_device rd;
//     std::mt19937 gen(rd());
//     int Axis = RotateAxis(BS_Data);
//     if (Axis <= 0) return {};
//     std::uniform_int_distribution<> distrib(1, Axis);
//     int randAxisPoint = distrib(gen);
//     int n = RotateSize(BS_Data, 0, randAxisPoint);
//     int x = AxisElementX(BS_Data, randAxisPoint);
//     int y = AxisElementY(BS_Data, randAxisPoint);
//     return {x, y, n};
// }

// // GPU高速化に対応したRunBS
// std::vector<std::vector<int>> BeamSearch::RunBS()
// {
//     std::vector<std::vector<std::vector<int>>> beam;
//     beam.push_back({}); // 初期状態として空の解を追加

//     int max_steps = 5000;
//     std::vector<std::vector<int>> best_solution;
//     float best_fitness = -1.0e9f; // マイナス無限大で初期化

//     for (int step = 0; step < max_steps; ++step)
//     {
//         // [変更点1] 次のビーム候補の「操作リスト」のみを収集する
//         std::vector<std::vector<std::vector<int>>> candidate_paths;
        
//         for (const auto& current_path : beam)
//         {
//             int candidates_per_path = 20;                                   // 作成する候補数
//             for (int i = 0; i < candidates_per_path; ++i)
//             {
//                 std::vector<int> next_op = Selectops();
//                 if (next_op.empty()) continue;
//                 std::vector<std::vector<int>> new_path = current_path;
//                 new_path.push_back(next_op);
//                 candidate_paths.push_back(new_path);
//             }
//         }
//         if (candidate_paths.empty()) continue;

//         // [変更点2] GPUラッパーを呼び出し、全候補の適合度を一括計算
//         std::vector<float> fitness_scores;
//         // ★★★ 正しい関数の呼び出し ★★★
//         run_fitness_calculation_on_gpu(BS_Data.map, candidate_paths, fitness_scores, BS_Data.size);

//         // [変更点3] 計算結果（適合度）と候補解（操作リスト）をペアにする
//         std::vector<std::pair<float, std::vector<std::vector<int>>>> candidates;
//         for (size_t i = 0; i < candidate_paths.size(); ++i) {
//             candidates.push_back({fitness_scores[i], candidate_paths[i]});
//         }
        
//         // 全ての候補を評価値の降順でソート
//         std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
//             return a.first > b.first;
//         });

//         // 新しいビームを構築
//         beam.clear();
//         for (size_t i = 0; i < candidates.size() && i < beamWidth; ++i)
//         {
//             beam.push_back(candidates[i].second);
//         }

//         // 現在の最良解を更新
//         if (!candidates.empty() && candidates[0].first > best_fitness) {
//             best_fitness = candidates[0].first;
//             best_solution = candidates[0].second;
//         }

//         // 終了条件のチェック
//         if (!best_solution.empty()) {
//             Data tempdata = BS_Data;
//             BeseResultData(tempdata, best_solution);
//             int current_pair_count = CountPair(tempdata);
//             if (current_pair_count == (tempdata.map.size() * tempdata.map.size() / 2)) {
//                 std::cout << "\nSolution Found!\n";
//                 break;
//             }
//             if (step % 100 == 0)
//             {
//                  std::cout << "\nStep: " << step << ", Best Fitness: " << best_fitness << ", Ops size: " << best_solution.size() << ", Pair count: " << current_pair_count;
//             }
//         }
//     }

//     return best_solution;
// }

__device__ void device_Rotation(int* map, int x, int y, int size, int map_size)
{
    for (int i = 0; i < size / 2; ++i) {
        for (int j = 0; j < size - 1 - 2 * i; ++j) {
            int current_x = x + i;
            int current_y = y + i;
            int current_size = size - 2 * i;
            int temp = map[(current_y) * map_size + (current_x + j)];
            map[(current_y) * map_size + (current_x + j)] = map[(current_y + current_size - 1 - j) * map_size + current_x];
            map[(current_y + current_size - 1 - j) * map_size + current_x] = map[(current_y + current_size - 1) * map_size + (current_x + current_size - 1 - j)];
            map[(current_y + current_size - 1) * map_size + (current_x + current_size - 1 - j)] = map[(current_y + j) * map_size + (current_x + current_size - 1)];
            map[(current_y + j) * map_size + (current_x + current_size - 1)] = temp;
        }
    }
}

/**
 * @brief 【高速化版】GPU上で完成したペアの数を数えるデバイス関数
 * @param map 対象のマップデータ (1次元配列)
 * @param map_size マップの一辺のサイズ
 * @return 完成したペアの数
 */
__device__ int device_CountPair(int* map, int map_size)
{

    int num_elements = map_size * map_size;
    int max_val = num_elements / 2; // ペアの最大値

    // 各数値の出現位置を記録する配列 (例: positions[3*2]とpositions[3*2+1]に数値3の座標が入る)
    // new/deleteよりスタック上の固定長配列の方がはるかに高速
    int positions[32 * 2]; // 最大マップサイズ8x8=64, ペア32個を想定
    for (int i = 0; i < max_val * 2; ++i) {
        positions[i] = -1; // -1で初期化
    }

    // 1. マップを一度だけスキャンし、各数値の出現位置を記録
    for (int i = 0; i < num_elements; ++i) {
        int val = map[i];
        if (val < max_val) {
            if (positions[val * 2] == -1) {
                positions[val * 2] = i;
            } else {
                positions[val * 2 + 1] = i;
            }
        }
    }

    // 2. 記録した位置情報からペアが隣接しているか判定
    int pair_count = 0;
    for (int val = 0; val < max_val; ++val) {
        int pos1 = positions[val * 2];
        int pos2 = positions[val * 2 + 1];

        if (pos1 != -1 && pos2 != -1) {
            int y1 = pos1 / map_size;
            int x1 = pos1 % map_size;
            int y2 = pos2 / map_size;
            int x2 = pos2 % map_size;

            // y座標が同じでx座標が1違い or x座標が同じでy座標が1違い
            if ((y1 == y2 && (x1 == x2 + 1 || x1 == x2 - 1)) || 
                (x1 == x2 && (y1 == y2 + 1 || y1 == y2 - 1))) {
                pair_count++;
            }
        }
    }
    return pair_count;
}


// =================================================================
// 1. CUDAカーネル関数 (変更なし)
// =================================================================
__global__ void CalculateFitnessKernel(
    const int* initial_map,
    const int* all_paths,
    const int* path_indices,
    const int* path_lengths,
    float* fitness_scores,
    int num_candidates,
    int map_size)
{
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx >= num_candidates) return;
    int* local_map = new int[map_size * map_size];
    if (local_map == nullptr) return;
    for (int i = 0; i < map_size * map_size; ++i) local_map[i] = initial_map[i];
    int start_index = path_indices[idx];
    int len = path_lengths[idx];
    for (int i = 0; i < len; ++i) {
        int op_idx = (start_index + i) * 3;
        device_Rotation(local_map, all_paths[op_idx], all_paths[op_idx + 1], all_paths[op_idx + 2], map_size);
    }
    int pairNum = device_CountPair(local_map, map_size);
    int maxPair = (map_size * map_size) / 2;
    float fitness = (pairNum == maxPair && maxPair > 0)
        ? (float)maxPair * 500.0f * 10.0f - len
        : (float)pairNum * 500.0f - len;
    fitness_scores[idx] = fitness;
    delete[] local_map;
}


// =================================================================
// 3. ホスト側ラッパー関数 (ピン止めメモリ使用)
// =================================================================
void BeamSearch::run_fitness_calculation_on_gpu(
    const std::vector<std::vector<int>>& base_map,
    const std::vector<std::vector<std::vector<int>>>& candidates_paths,
    std::vector<float>& fitness_scores,
    int map_size)
{
    int num_candidates = candidates_paths.size();
    if (num_candidates == 0) return;

    // --- データ準備 (CPU側) ---
    std::vector<int> flat_base_map;
    flat_base_map.reserve(map_size * map_size);
    for (const auto& row : base_map) {
        flat_base_map.insert(flat_base_map.end(), row.begin(), row.end());
    }
    
    // CPU側のデータ格納先を、通常のvectorからピン止めメモリに変更
    int *h_all_paths_flat, *h_path_indices, *h_path_lengths;
    size_t total_ops_len = 0;
    for(const auto& path : candidates_paths) total_ops_len += path.size();

    cudaMallocHost(&h_all_paths_flat, total_ops_len * 3 * sizeof(int));
    cudaMallocHost(&h_path_indices, num_candidates * sizeof(int));
    cudaMallocHost(&h_path_lengths, num_candidates * sizeof(int));

    int current_index = 0;
    int flat_pos = 0;
    for (int i = 0; i < num_candidates; ++i) {
        h_path_indices[i] = current_index;
        h_path_lengths[i] = candidates_paths[i].size();
        for (const auto& op : candidates_paths[i]) {
            memcpy(&h_all_paths_flat[flat_pos], op.data(), 3 * sizeof(int));
            flat_pos += 3;
        }
        current_index += h_path_lengths[i];
    }
    
    // --- GPUメモリ確保とデータ転送 ---
    int *d_initial_map, *d_all_paths, *d_path_indices, *d_path_lengths;
    float *d_fitness_scores;
    cudaMalloc(&d_initial_map, flat_base_map.size() * sizeof(int));
    cudaMalloc(&d_all_paths, total_ops_len * 3 * sizeof(int));
    cudaMalloc(&d_path_indices, num_candidates * sizeof(int));
    cudaMalloc(&d_path_lengths, num_candidates * sizeof(int));
    cudaMalloc(&d_fitness_scores, num_candidates * sizeof(float));

    // Host -> Deviceへの転送 (ピン止めメモリからなので高速)
    cudaMemcpy(d_initial_map, flat_base_map.data(), flat_base_map.size() * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_all_paths, h_all_paths_flat, total_ops_len * 3 * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_path_indices, h_path_indices, num_candidates * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_path_lengths, h_path_lengths, num_candidates * sizeof(int), cudaMemcpyHostToDevice);

    // --- カーネル起動 ---
    int threadsPerBlock = 256;
    int blocksPerGrid = (num_candidates + threadsPerBlock - 1) / threadsPerBlock;
    CalculateFitnessKernel<<<blocksPerGrid, threadsPerBlock>>>(d_initial_map, d_all_paths, d_path_indices, d_path_lengths, d_fitness_scores, num_candidates, map_size);
    cudaDeviceSynchronize(); // エラー検出のため同期

    // --- 結果の転送 ---
    fitness_scores.resize(num_candidates);
    cudaMemcpy(fitness_scores.data(), d_fitness_scores, num_candidates * sizeof(float), cudaMemcpyDeviceToHost);

    // --- メモリ解放 ---
    cudaFree(d_initial_map);
    cudaFree(d_all_paths);
    cudaFree(d_path_indices);
    cudaFree(d_path_lengths);
    cudaFree(d_fitness_scores);
    cudaFreeHost(h_all_paths_flat);
    cudaFreeHost(h_path_indices);
    cudaFreeHost(h_path_lengths);
}


// =================================================================
// 4. メインロジック (ビームサーチ本体、変更なし)
// =================================================================

// Selectops関数はCPUで実行するため変更なし
std::vector<int> BeamSearch::Selectops()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    int Axis = RotateAxis(BS_Data);
    if (Axis <= 0) return {};
    std::uniform_int_distribution<> distrib(1, Axis);
    int randAxisPoint = distrib(gen);
    int n = RotateSize(BS_Data, 0, randAxisPoint);
    int x = AxisElementX(BS_Data, randAxisPoint);
    int y = AxisElementY(BS_Data, randAxisPoint);
    return {x, y, n};
}

// GPU高速化に対応したRunBS (中身は変更なし)
std::vector<std::vector<int>> BeamSearch::RunBS()
{
    // std::vector<std::vector<std::vector<int>>> beam;
    // beam.push_back({});

    // int max_steps = 5000;
    // std::vector<std::vector<int>> best_solution;
    // float best_fitness = -1.0e9f;

    // for (int step = 0; step < max_steps; ++step)
    // {
    //     std::vector<std::vector<std::vector<int>>> candidate_paths;
    //     for (const auto& current_path : beam) {
    //         for (int i = 0; i < 20; ++i) {
    //             std::vector<int> next_op = Selectops();
    //             if (next_op.empty()) continue;
    //             std::vector<std::vector<int>> new_path = current_path;
    //             new_path.push_back(next_op);
    //             candidate_paths.push_back(new_path);
    //         }
    //     }
    //     if (candidate_paths.empty()) continue;

    //     std::vector<float> fitness_scores;
    //     run_fitness_calculation_on_gpu(BS_Data.map, candidate_paths, fitness_scores, BS_Data.size);

    //     std::vector<std::pair<float, std::vector<std::vector<int>>>> candidates;
    //     for (size_t i = 0; i < candidate_paths.size(); ++i) {
    //         candidates.push_back({fitness_scores[i], candidate_paths[i]});
    //     }
        
    //     std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
    //         return a.first > b.first;
    //     });

    //     beam.clear();
    //     for (size_t i = 0; i < candidates.size() && i < beamWidth; ++i) {
    //         beam.push_back(candidates[i].second);
    //     }

    //     if (!candidates.empty() && candidates[0].first > best_fitness) {
    //         best_fitness = candidates[0].first;
    //         best_solution = candidates[0].second;
    //     }

    //     if (!best_solution.empty()) {
    //         Data tempdata = BS_Data;
    //         BeseResultData(tempdata, best_solution);
    //         int current_pair_count = CountPair(tempdata);
    //         if (current_pair_count == (tempdata.map.size() * tempdata.map.size() / 2)) {
    //             std::cout << "\nSolution Found!\n";
    //             break;
    //         }
    //         if (step % 100 == 0) {
    //              std::cout << "\nStep: " << step << ", Best Fitness: " << best_fitness << ", Ops size: " << best_solution.size() << ", Pair count: " << current_pair_count;
    //         }
    //     }
    // }
    // return best_solution;
    std::vector<std::vector<std::vector<int>>> beam;
    beam.push_back({});

    int max_steps = 5000;
    std::vector<std::vector<int>> best_solution;
    float best_fitness = -1.0e9f;

    // ★修正点：乱数生成器をループの外で一度だけ作成
    std::random_device rd;
    std::mt19937 gen(rd());

    // ★修正点：ループ内で毎回計算していた値を、事前に計算しておく
    const int axis_total = RotateAxis(BS_Data);

    for (int step = 0; step < max_steps; ++step)
    {
        std::vector<std::vector<std::vector<int>>> candidate_paths;
        for (const auto& current_path : beam) {
            for (int i = 0; i < 20; ++i) { // candidates_per_path
                std::vector<int> next_op = Selectops();
                if (next_op.empty()) continue;
                std::vector<std::vector<int>> new_path = current_path;
                new_path.push_back(next_op);
                candidate_paths.push_back(new_path);
            }
        }
        if (candidate_paths.empty()) continue;

        std::vector<float> fitness_scores;
        run_fitness_calculation_on_gpu(BS_Data.map, candidate_paths, fitness_scores, BS_Data.size);

        // ... 以降のソートやビーム更新のロジックは変更なし ...
        std::vector<std::pair<float, std::vector<std::vector<int>>>> candidates;
        for (size_t i = 0; i < candidate_paths.size(); ++i) {
            candidates.push_back({fitness_scores[i], candidate_paths[i]});
        }
        std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        beam.clear();
        for (size_t i = 0; i < candidates.size() && i < beamWidth; ++i) {
            beam.push_back(candidates[i].second);
        }
        if (!candidates.empty() && candidates[0].first > best_fitness) {
            best_fitness = candidates[0].first;
            best_solution = candidates[0].second;
        }
        if (!best_solution.empty()) {
            Data tempdata = BS_Data;
            BeseResultData(tempdata, best_solution);
            int current_pair_count = CountPair(tempdata);
            if (current_pair_count == (tempdata.map.size() * tempdata.map.size() / 2)) {
                std::cout << "\nSolution Found!\n";
                break;
            }
            if (step % 100 == 0) {
                 std::cout << "\nStep: " << step << ", Best Fitness: " << best_fitness << ", Ops size: " << best_solution.size() << ", Pair count: " << current_pair_count;
            }
        }
    }
    return best_solution;
}