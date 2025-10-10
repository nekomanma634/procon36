#include <IncludeList.hpp>
#include <queue>

// // struct Vector2Int {
// //     int x = 0;
// //     int y = 0;

// //     bool operator==(const Vector2Int& other) const {
// //         return x == other.x && y == other.y;
// //     }
// //     Vector2Int operator+(const Vector2Int& other) const {
// //         return {x + other.x, y + other.y};
// //     }
// //     Vector2Int operator-(const Vector2Int& other) const {
// //         return {x - other.x, y - other.y};
// //     }
// // };

// // // アルゴリズム本体をカプセル化するクラス
// // class PuzzleSolver {
// // private:
// //     std::vector<std::vector<int>> board;
// //     int mapSize;
// //     int chidimu;
// //     std::vector<std::vector<int>> ops;
// //     const int lastsize = 1;

// //     // Ruby: rotate_subsquare
// //     bool rotate_subsquare(Vector2Int target, int n = 2) {
// //         if (target.x < 0 || target.y < 0 || n < 2) return false;
// //         if (target.y + n > mapSize || target.x + n > mapSize) return false;

// //         ops.push_back({target.x + (chidimu * 2), target.y + (chidimu * 2), n});

// //         std::vector<std::vector<int>> square(n, std::vector<int>(n));
// //         for (int i = 0; i < n; ++i) {
// //             for (int j = 0; j < n; ++j) {
// //                 square[i][j] = board[target.y + i][target.x + j];
// //             }
// //         }

// //         std::vector<std::vector<int>> rotated = square;
// //         for (int i = 0; i < n; ++i) {
// //             for (int j = 0; j < n; ++j) {
// //                 rotated[j][n - 1 - i] = square[i][j];
// //             }
// //         }

// //         for (int i = 0; i < n; ++i) {
// //             for (int j = 0; j < n; ++j) {
// //                 board[target.y + i][target.x + j] = rotated[i][j];
// //             }
// //         }
// //         return true;
// //     }

// //     // Ruby: find_number
// //     Vector2Int find_number(Vector2Int target) {
// //         if (target.y < 0 || target.x < 0 || target.y >= mapSize || target.x >= mapSize) {
// //             return {-1, -1};
// //         }
// //         int pos_val = board[target.y][target.x];
// //         for (int i = 0; i < mapSize; ++i) {
// //             for (int j = 0; j < mapSize; ++j) {
// //                 if (board[i][j] == pos_val && (i != target.y || j != target.x)) {
// //                     return {j, i};
// //                 }
// //             }
// //         }
// //         return {-1, -1};
// //     }

// //     // --- すべての 'align' 関数の完全な移植 ---

// //     // Ruby: align
// //     bool align(Vector2Int target) {
// //         Vector2Int pos = find_number(target);
// //         if (target + Vector2Int{0, 1} == pos) return true;
// //         if (target.x == pos.x) {
// //             int size = std::abs(pos.y - target.y);
// //             if (!rotate_subsquare({pos.x - (size - 1), target.y + 1}, size)) {
// //                 if (!rotate_subsquare({pos.x, target.y + 2}, size - 1)) {
// //                     rotate_subsquare({pos.x, pos.y - (mapSize - pos.x - 1)}, mapSize - pos.x);
// //                 }
// //             }
// //         } else if (target.y == pos.y) {
// //             int size = std::abs(pos.x - target.x);
// //             if (size == 1) {
// //                 rotate_subsquare(pos);
// //             } else if (!rotate_subsquare(pos, size)) {
// //                 rotate_subsquare(pos, mapSize - pos.y);
// //             }
// //         } else if (target.y + 1 == pos.y) {
// //             int size = std::abs(pos.x - target.x) + 1;
// //             if (!rotate_subsquare(pos, size)) {
// //                 rotate_subsquare(pos, mapSize - pos.y);
// //             }
// //         } else if (target.x > pos.x) {
// //             if (pos.x + pos.y <= target.x + target.y + 1) {
// //                 rotate_subsquare({pos.x, target.y + 1}, pos.y - target.y);
// //             } else {
// //                 rotate_subsquare({pos.x, pos.y - (target.x - pos.x)}, target.x - pos.x + 1);
// //             }
// //         } else if (target.x < pos.x) {
// //             if (pos.y == mapSize - 1) {
// //                 if (!rotate_subsquare({pos.x - (pos.y - (target.y + 2)), target.y + 2}, pos.y - (target.y + 2) + 1)) {
// //                     rotate_subsquare({0, pos.y - pos.x}, pos.x + 1);
// //                 }
// //             } else {
// //                 if (!rotate_subsquare({pos.x - (mapSize - pos.y - 1), pos.y}, mapSize - pos.y)) {
// //                     rotate_subsquare({0, pos.y}, pos.x + 1);
// //                 }
// //             }
// //         }
// //         return false;
// //     }

// //     // Ruby: alignhidariue
// //     bool alignhidariue(Vector2Int target) {
// //         Vector2Int pos = find_number(target);
// //         if (target == pos + Vector2Int{1, 0}) return true;
// //         if (find_number({0, 0}) == Vector2Int{0, 1} && find_number({1, 0}) == Vector2Int{1, 1}) return true;
// //         if (target.x == pos.x) {
// //             if (!rotate_subsquare({0, target.y + 2}, pos.y - (target.y + 1))) {
// //                 if (pos.y == target.y + 2) {
// //                     rotate_subsquare({0, target.y + 1});
// //                 } else if (pos.y == target.y + 1) {
// //                     if (find_number({0, target.y}) == Vector2Int{0, target.y + 1}) {
// //                         return true;
// //                     } else {
// //                         for(int i=0; i<3; ++i) rotate_subsquare({0, target.y});
// //                     }
// //                 }
// //             }
// //         } else if (target.x == pos.x + 1) {
// //              if (!rotate_subsquare({0, target.y + 2}, pos.y - (target.y + 1))) {
// //                 if (pos.y == target.y + 2) {
// //                     rotate_subsquare({0, target.y + 1});
// //                 } else if (pos.y == target.y + 1) {
// //                     rotate_subsquare(pos);
// //                 }
// //             }
// //         } else if (target.x < pos.x) {
// //             if (pos.y == mapSize - 1) {
// //                 if (!rotate_subsquare({pos.x - (pos.y - (target.y + 2)), target.y + 2}, pos.y - (target.y + 2) + 1)) {
// //                     rotate_subsquare({0, pos.y - pos.x}, pos.x + 1);
// //                 }
// //             } else {
// //                 if (!rotate_subsquare({pos.x - (mapSize - pos.y - 1), pos.y}, mapSize - pos.y)) {
// //                     rotate_subsquare({0, pos.y}, pos.x + 1);
// //                 }
// //             }
// //         }
// //         return false;
// //     }
    
// //     // Ruby: alignhidariue2
// //     bool alignhidariue2(Vector2Int target) {
// //         Vector2Int pos = find_number(target);
// //         if (target - Vector2Int{1, 0} == pos) return true;
// //         if (find_number({0,0}) == Vector2Int{0,1} && find_number({1,0}) == Vector2Int{1,1}) return true;
// //         if (target.x == pos.x) {
// //             if (!rotate_subsquare({0, target.y + 1}, pos.y - target.y)) {
// //                 if (pos.y == target.y + 1) {
// //                      for(int i=0; i<3; ++i) rotate_subsquare({0, target.y});
// //                 }
// //             }
// //         } else if (target.x == pos.x + 1) {
// //             if (!rotate_subsquare({0, target.y + 1}, pos.y - target.y)) {
// //                 if (pos.y == target.y + 1) {
// //                     rotate_subsquare(pos);
// //                 }
// //             }
// //         } else if (target.x < pos.x) {
// //             if (pos.y < mapSize / 2) {
// //                 if (!rotate_subsquare({pos.x - (mapSize - pos.y - 1), pos.y}, mapSize - pos.y)) {
// //                     rotate_subsquare({0, pos.y}, pos.x + 1);
// //                 }
// //             } else {
// //                 if (!rotate_subsquare({pos.x - (pos.y - target.y - 1), target.y + 1}, pos.y - target.y)) {
// //                     rotate_subsquare({0, pos.y - pos.x}, pos.x + 1);
// //                 }
// //             }
// //         }
// //         return false;
// //     }

// //     // Ruby: align2
// //     bool align2(Vector2Int target) {
// //         Vector2Int pos = find_number(target);
// //         if (target + Vector2Int{1, 0} == pos) return true;
// //         if (target.y == pos.y) {
// //             int size = pos.x;
// //             if (!rotate_subsquare({1, pos.y}, size)) {
// //                 rotate_subsquare({pos.x - (mapSize - pos.y - 1), pos.y}, mapSize - pos.y);
// //             }
// //         } else if (target.x == pos.x) {
// //             int size = std::abs(pos.y - target.y);
// //             if (size == 1) {
// //                 rotate_subsquare(target);
// //             } else {
// //                 rotate_subsquare(target + Vector2Int{0, 1}, size);
// //             }
// //         } else if (target.x + 1 == pos.x) {
// //             int size = pos.y - target.y + 1;
// //             rotate_subsquare(target + Vector2Int{1, 0}, size);
// //         } else if (target.y > pos.y) {
// //             if (pos.x == mapSize - 1) {
// //                 rotate_subsquare({pos.x - (mapSize - pos.y - 1), pos.y}, mapSize - pos.y);
// //             } else {
// //                 if (!rotate_subsquare(pos, mapSize - pos.x)) {
// //                     rotate_subsquare(pos, mapSize - pos.y);
// //                 }
// //             }
// //         } else if (target.y < pos.y) {
// //             if (pos.y - pos.x >= target.y - (target.x + 1)) {
// //                 rotate_subsquare({pos.x - (pos.x - 1), pos.y - (pos.x - 1)}, pos.x);
// //             } else if (pos.y > pos.x) {
// //                 rotate_subsquare({pos.x - (pos.x - 1 - 1), pos.y - (pos.x - 1 - 1)}, pos.x - 1);
// //             } else if (pos.x <= pos.y) {
// //                 rotate_subsquare({pos.x - (pos.y - 1 - 1), pos.y - (pos.y - 1 - 1)}, pos.y - 1);
// //             } else if (!rotate_subsquare({pos.x - (mapSize - pos.y - 1), pos.y}, mapSize - pos.y)) {
// //                  if (!rotate_subsquare({pos.x - (mapSize - pos.x - 1), pos.y}, mapSize - pos.x)) {
// //                      if (!rotate_subsquare({2, pos.y}, pos.x - 1)) {
// //                          rotate_subsquare({2, pos.y}, pos.y - 1);
// //                      }
// //                  }
// //             }
// //         }
// //         return false;
// //     }
    
// //     // Ruby: alignhidarisita
// //     bool alignhidarisita(Vector2Int target) {
// //         Vector2Int pos = find_number(target);
// //         if (target + Vector2Int{0, 1} == pos) return true;
// //         if (find_number({0, mapSize-2}) == Vector2Int{0, mapSize-1} && find_number({1, mapSize-2}) == Vector2Int{1, mapSize-1}) return true;
// //         if (target.y == pos.y) {
// //             if (pos.x == target.x + 2) {
// //                 for(int i=0; i<3; ++i) rotate_subsquare({1, target.y});
// //             } else if (pos.x == target.x + 1) {
// //                 if (find_number({0, mapSize-1}) == Vector2Int{0, mapSize-1}) {
// //                     return true;
// //                 } else {
// //                     for(int i=0; i<3; ++i) rotate_subsquare({0, target.y});
// //                 }
// //             } else if (pos.y > pos.x) {
// //                 rotate_subsquare({pos.x - (pos.x - 1 - 1), pos.y - (pos.x - 1 - 1)}, pos.x - 1);
// //             } else { // pos.y <= pos.x
// //                 rotate_subsquare({pos.x - (pos.y - 1 - 1), pos.y - (pos.y - 1 - 1)}, pos.y - 1);
// //             }
// //         } else if (target.y < pos.y) {
// //             if (pos.x == 1 || pos.x == 2) {
// //                 rotate_subsquare({1, target.y});
// //             } else {
// //                 rotate_subsquare({2, pos.y - (pos.x - 1 - 1)}, pos.x - 1);
// //             }
// //         } else if (target.y > pos.y) {
// //             if (pos.x == mapSize - 1) {
// //                 rotate_subsquare({pos.x - (mapSize - pos.y - 1), pos.y}, mapSize - pos.y);
// //             } else {
// //                 if (!rotate_subsquare(pos, mapSize - pos.x)) {
// //                     rotate_subsquare(pos, mapSize - pos.y);
// //                 }
// //             }
// //         }
// //         return false;
// //     }

// //     // Ruby: alignhidarisita2
// //     bool alignhidarisita2(Vector2Int target) {
// //         Vector2Int pos = find_number(target);
// //         if (target + Vector2Int{0, 1} == pos) return true;
// //         if (find_number({0, mapSize - 2}) == Vector2Int{0, mapSize - 1} && find_number({1, mapSize - 2}) == Vector2Int{1, mapSize - 1}) return true;
// //         if (target.y == pos.y) {
// //             if (pos.x == target.x + 1) {
// //                 for(int i=0; i<3; ++i) rotate_subsquare({1, target.y});
// //             } else if (pos.y > pos.x) {
// //                 rotate_subsquare({pos.x-(pos.x - 1 - 1),pos.y-(pos.x - 1 - 1)},pos.x - 1);
// //             } else { // pos.y <= pos.x
// //                 rotate_subsquare({pos.x-(pos.y - 1 - 1),pos.y-(pos.y - 1 - 1)},pos.y - 1);
// //             }
// //         } else if (target.y < pos.y) {
// //             if (pos.x == 2) {
// //                 rotate_subsquare({2, mapSize - 2});
// //             } else {
// //                 rotate_subsquare({pos.x-(pos.x-target.x-1),pos.y-(pos.x-target.x-1)},pos.x-target.x);
// //             }
// //         } else if (target.y > pos.y) {
// //              if (pos.x == mapSize - 1) {
// //                 rotate_subsquare({pos.x - (mapSize - pos.y - 1),pos.y},mapSize - pos.y);
// //             } else {
// //                 if (!rotate_subsquare(pos,mapSize - pos.x)) {
// //                     rotate_subsquare(pos,mapSize - pos.y);
// //                 }
// //             }
// //         }
// //         return false;
// //     }


// //     // Ruby: algorithm
// //     void algorithm() {
// //         for (int i = 1; i < (mapSize - 1); ++i) {
// //             int x = mapSize - i;
// //             while (!align({x, 0}));
// //         }
// //         while (!alignhidariue({1, 0}));
// //         while (!alignhidariue2({1, 1}));
// //         for (int i = 2; i < (mapSize - 2); ++i) {
// //             while (!align2({0, i}));
// //         }
// //         while (!alignhidarisita({0, mapSize - 2}));
// //         while (!alignhidarisita2({1, mapSize - 2}));
// //     }

// //     // Ruby: chidimu_board
// //     void chidimu_board() {
// //         if (board.size() < 2) return;
// //         board.erase(board.begin(), board.begin() + 2);
// //         for (auto& row : board) {
// //             if (row.size() < 2) continue;
// //             row.erase(row.begin(), row.begin() + 2);
// //         }
// //         chidimu++;
// //         mapSize -= 2;
// //     }

// // public:
// //     PuzzleSolver(std::vector<std::vector<int>> initial_board)
// //         : board(std::move(initial_board)), chidimu(0) {
// //         if (board.empty()) {
// //             mapSize = 0;
// //         } else {
// //             mapSize = board.size();
// //         }
// //     }

// //     // Rubyのmain()関数のフローを再現
// //     std::vector<std::vector<int>> solve() {
// //         if (mapSize == 0) return {};
        
// //         int initial_map_size = mapSize;
// //         for (int i = 0; i <= (((initial_map_size - 4) / 2) - lastsize); ++i) {
// //             algorithm();
// //             chidimu_board();
// //         }

// //         if (find_number({mapSize - 1, mapSize - 1}) == Vector2Int{mapSize - 2, mapSize - 2}) {
// //             for(int i = 0; i < 3; ++i) rotate_subsquare({mapSize - 2, mapSize - 2});
// //             for(int i = 0; i < 2; ++i) rotate_subsquare({mapSize - 4, mapSize - 2});
// //             for(int i = 0; i < 3; ++i) rotate_subsquare({mapSize - 3, mapSize - 2});
// //         }
        
// //         return ops;
// //     }
// // };

// // // --- ユーザー向けAPI ---

// // /**
// //  * @brief パズルを解き、操作手順のリストを返す
// //  * @param field 初期状態の盤面
// //  * @return 操作手順のリスト。各要素は {x, y, n} の形式。
// //  */
// // std::vector<std::vector<int>> solve_puzzle(std::vector<std::vector<int>> field) {
// //     if (field.empty() || (!field.empty() && (field.size() % 2 != 0))) {
// //         // 不正な入力
// //         return {};
// //     }
// //     PuzzleSolver solver(std::move(field));
// //     return solver.solve();
// // }

// // std::vector<std::vector<int>> RubyMainLogic(Logic::Data& data)
// // {
// //     return solve_puzzle(data.map);
// // }

// // // ここから上は追加したもの






void RubyMainLogic(Logic& logic, Logic::Data& data, std::vector<std::vector<int>>& ops) {
    int N = data.size;

    // 盤面上(x, y)と同じ値がある座標を返す
    auto find_number = [&](int x, int y) -> std::pair<int,int> {
        int target = data.map[y][x];
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                if (data.map[i][j] == target && (i != y || j != x)) {
                    return {j, i};
                }
            }
        }
        return {-1, -1};
    };

    // 回転操作（LogicのRotationのみを使う）
    auto rotate_subsquare = [&](int x, int y, int n) -> bool {
        if (x < 0 || y < 0 || n <= 0 || x + n > N || y + n > N) return false;
        logic.Rotation(data, x, y, n);
        ops.push_back({x, y, n});
        return true;
    };

    // Rubyのalign処理
    auto align = [&](int x, int y) -> bool {
        auto [target_x, target_y] = find_number(x, y);
        if (target_x == -1 || target_y == -1) return false;
        if (y != N - 2) {
            if (x != N - 1 && x != N - 2) {
                if (x < target_x) {
                    if (y < target_y) {
                        if (target_y == N - 1)
                            rotate_subsquare(target_x - 1, target_y - 1, 2);
                        else
                            for (int k = 0; k < 3; ++k) rotate_subsquare(target_x - 1, target_y, 2);
                    } else if (y == target_y) {
                        if (target_x == N - 1)
                            rotate_subsquare(target_x - 1, target_y, 2);
                        else
                            for (int k = 0; k < 3; ++k) rotate_subsquare(target_x, target_y, 2);
                    }
                } else if (x == target_x) {
                    if (y + 1 < target_y)
                        rotate_subsquare(target_x, target_y - 1, 2);
                    else if (y + 1 == target_y)
                        return false;
                } else if (x > target_x) {
                    if (y < target_y) {
                        if (target_y == N - 1)
                            for (int k = 0; k < 3; ++k) rotate_subsquare(target_x, target_y - 1, 2);
                        else
                            rotate_subsquare(target_x, target_y, 2);
                    }
                    // Rubyのpass分岐: 何もしない
                }
            } else {
                if (x == N - 2) {
                    if (target_x == x + 1 && target_y == y) {
                        int yy = y + 1, xx = x;
                        auto [target_xx, target_yy] = find_number(xx, yy);
                        if (target_xx == xx + 1 && target_yy == yy)
                            return false;
                        else if (target_xx == xx) {
                            if (target_yy == yy + 1)
                                rotate_subsquare(xx, yy, 2);
                            else
                                rotate_subsquare(target_xx, target_yy - 1, 2);
                        } else if (target_xx > xx) {
                            if (target_yy != N - 1)
                                for (int k = 0; k < 3; ++k) rotate_subsquare(target_xx - 1, target_yy, 2);
                            else
                                rotate_subsquare(target_xx - 1, target_yy - 1, 2);
                        } else if (target_xx < xx) {
                            if (target_yy != N - 1)
                                rotate_subsquare(target_xx, target_yy, 2);
                            else
                                for (int k = 0; k < 3; ++k) rotate_subsquare(target_xx, target_yy - 1, 2);
                        }
                    } else if (target_x == x) {
                        if (target_y == y + 1)
                            rotate_subsquare(x, y, 2);
                        else
                            rotate_subsquare(target_x, target_y - 1, 2);
                    } else if (target_x > x) {
                        if (target_y != N - 1)
                            for (int k = 0; k < 3; ++k) rotate_subsquare(target_x - 1, target_y, 2);
                        else
                            rotate_subsquare(target_x - 1, target_y - 1, 2);
                    } else if (target_x < x) {
                        if (target_y != N - 1)
                            rotate_subsquare(target_x, target_y, 2);
                        else
                            for (int k = 0; k < 3; ++k) rotate_subsquare(target_x, target_y - 1, 2);
                    }
                }
            }
        } else {
            if (target_x == x + 1 && target_y == y)
                for (int k = 0; k < 3; ++k) rotate_subsquare(x, y, 2);
            else if (target_x == x && target_y == y + 1)
                return false;
            else if (target_y == y)
                rotate_subsquare(target_x - 1, target_y, 2);
            else if (target_x == x + 1 && target_y == y + 1)
                rotate_subsquare(target_x, target_y - 1, 2);
            else
                rotate_subsquare(target_x - 1, target_y - 1, 2);
        }
        return true;
    };

    // メインループ
    for (int y = 0; y <= (N / 2) - 2; ++y) {
        for (int x = 0; x <= N - 2; ++x) {
            while (align(x, y * 2));
        }
    }
    for (int x = 0; x < N - 2; ++x) {
        while (align(x, N - 2));
    }
    auto [target_xxx, target_yyy] = find_number(N - 2, N - 2);
    if (target_xxx == N - 1 && target_yyy == N - 1) {
        rotate_subsquare(N - 4, N - 2, 2);
        rotate_subsquare(N - 3, N - 2, 2);
        for (int k = 0; k < 3; ++k) rotate_subsquare(N - 2, N - 2, 2);
        for (int k = 0; k < 2; ++k) rotate_subsquare(N - 4, N - 2, 2);
        for (int k = 0; k < 3; ++k) rotate_subsquare(N - 3, N - 2, 2);
    }
}

std::vector<std::vector<int>> Solve(Logic::Data &data)
{
    std::vector<std::vector<int>> resultInfo;
    Logic logic;

    RubyMainLogic(logic, data, resultInfo);

    return resultInfo;
}

void ThreadTask1(Logic logic, Logic::Data data)
{    
    logic.MapPrint(data);
    std::cout << std::endl << "pair count:" << logic.CountPair(data) << std::endl;
}

void ThreadTask2(Logic logic, Logic::Data data, std::vector<std::vector<int>> resultInfo)
{    
    logic.MapPrint(data);
    logic.PrintResult(resultInfo);
    std::cout << std::endl << "result size:" << resultInfo.size() << std::endl;
    std::cout << std::endl << "pair count:" << logic.CountPair(data) << std::endl;
}

std::vector<std::vector<int>> MySort::RunMySort(Logic::Data maindata)
{
    system("cls");
    std::vector<std::vector<int>> resultInfo; // 最終的な捜査結果を保存する配列
    Data data = maindata; // problem.jsonの読み込み
    Logic logic;

    std::thread consoleThread(ThreadTask1, logic, data);

    resultInfo = Solve(data);
    // resultInfo = RubyMainLogic(data);

    // ここに送信部分をつけると最速で送れる

    consoleThread.join();
    std::thread consoleThread2(ThreadTask2, logic, data, resultInfo);
    consoleThread2.join();

    // std::vector<std::vector<int>> temp = RubyMainLogic(maindata);
    // Logic::Data tempdata = maindata;
    // BeseResultData(tempdata, temp);
    // std::cout << "\ncount pair" << CountPair(tempdata) << "\n";
    // return temp;
    return resultInfo;
}