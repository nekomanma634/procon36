#include <IncludeList.hpp>
#include <queue>

bool JudgePair(Logic::Data data, int x, int y) // ペアができているかどうかを座標で確認する関数
{
    if(x + 1 < data.size && data.map[y][x] == data.map[y][x+1]) // 右に同じ数があるなら
    {
        return true;
    }
    else if(y + 1 < data.size && data.map[y][x] == data.map[y+1][x]) // 下に同じ数があるなら
    {
        return true;
    }
    else if(x - 1 >= 0 && data.map[y][x] == data.map[y][x-1]) // 左に同じ数があるなら
    {
        return true;
    }
    else if(y - 1 >= 0 && data.map[y][x] == data.map[y-1][x]) // 上に同じ数があるなら
    {
        return true;
    }

    return false;
}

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

void MakePair(Logic::Data &data, int x, int y, std::vector<std::vector<int>>& resultInfo)
{
    // Logic logic;
    // logic.SearchPair(data);
    // int element = data.map[y][x];

    // int max_elements = data.size * data.size;
    // int pair_size = static_cast<int>(data.pair[0].size());

    // // 要素番号とペア配列の妥当性チェック
    // if (element < 0 || element * 2 + 1 >= pair_size) {
    //     return;
    // }

    // // ペア座標取得
    // int current_y = data.pair[0][element * 2];
    // int current_x = data.pair[1][element * 2];
    // int pair_y = data.pair[0][element * 2 + 1];
    // int pair_x = data.pair[1][element * 2 + 1];

    // // 境界チェック用ラムダ
    // auto is_valid = [&](int px, int py) {
    //     return px >= 0 && px + 1 < data.size && py >= 0 && py + 1 < data.size;
    // };

    // // 隣接なら何もしない
    // if (std::abs(current_x - pair_x) <= 1 && std::abs(current_y - pair_y) <= 1) {
    //     return;
    // }

    // // X座標が同じ場合
    // if (pair_x == current_x) {
    //     int dy = pair_y - current_y;
    //     int step = (dy > 0) ? 1 : -1;
    //     for (int i = 1; i < std::abs(dy); ++i) {
    //         int ry = pair_y - i * step;
    //         if (is_valid(pair_x, ry)) {
    //             logic.Rotation(data, pair_x, ry, 2);
    //             logic.ResultDataPushBack(resultInfo, {pair_x, ry, 2});
    //         }
    //     }
    // }
    // // Y座標が同じ場合
    // else if (pair_y == current_y) {
    //     int dx = pair_x - current_x;
    //     int step = (dx > 0) ? 1 : -1;
    //     for (int i = 1; i < std::abs(dx); ++i) {
    //         int rx = pair_x - i * step;
    //         if (is_valid(rx, pair_y)) {
    //             logic.Rotation(data, rx, pair_y, 2);
    //             logic.ResultDataPushBack(resultInfo, {rx, pair_y, 2});
    //         }
    //     }
    // }
    // // 対角線上の場合
    // else {
    //     int move_count = 0;
    //     const int MAX_DIAGONAL_MOVES = 20;

    //     // Y座標を揃える
    //     while (current_y != pair_y && move_count < MAX_DIAGONAL_MOVES) {
    //         logic.SearchPair(data);

    //         // ペア配列の境界確認
    //         if (element * 2 + 1 >= static_cast<int>(data.pair[0].size())) break;

    //         current_y = data.pair[0][element * 2];
    //         current_x = data.pair[1][element * 2];
    //         pair_y = data.pair[0][element * 2 + 1];
    //         pair_x = data.pair[1][element * 2 + 1];

    //         if (current_y == pair_y) break;

    //         if (current_y < pair_y) {
    //             if (is_valid(current_x, current_y)) {
    //                 logic.Rotation(data, current_x, current_y, 2);
    //                 logic.ResultDataPushBack(resultInfo, {current_x, current_y, 2});
    //             } else {
    //                 break;
    //             }
    //         } else {
    //             if (is_valid(current_x, current_y - 1)) {
    //                 logic.Rotation(data, current_x, current_y - 1, 2);
    //                 logic.ResultDataPushBack(resultInfo, {current_x, current_y - 1, 2});
    //             } else {
    //                 break;
    //             }
    //         }
    //         move_count++;
    //     }

    //     // X座標を揃える
    //     move_count = 0;
    //     while (current_x != pair_x && move_count < MAX_DIAGONAL_MOVES) {
    //         logic.SearchPair(data);

    //         if (element * 2 + 1 >= static_cast<int>(data.pair[0].size())) break;

    //         current_y = data.pair[0][element * 2];
    //         current_x = data.pair[1][element * 2];
    //         pair_y = data.pair[0][element * 2 + 1];
    //         pair_x = data.pair[1][element * 2 + 1];

    //         if (current_x == pair_x) break;

    //         if (current_x < pair_x) {
    //             if (is_valid(current_x, current_y)) {
    //                 logic.Rotation(data, current_x, current_y, 2);
    //                 logic.ResultDataPushBack(resultInfo, {current_x, current_y, 2});
    //             } else {
    //                 break;
    //             }
    //         } else {
    //             if (is_valid(current_x - 1, current_y)) {
    //                 logic.Rotation(data, current_x - 1, current_y, 2);
    //                 logic.ResultDataPushBack(resultInfo, {current_x - 1, current_y, 2});
    //             } else {
    //                 break;
    //             }
    //         }
    //         move_count++;
    //     }
    // }
}

std::vector<std::vector<int>> Solve(Logic::Data &data)
{
    std::vector<std::vector<int>> resultInfo;
    Logic logic;

    // for(int y = 0; y < data.size; y++) // マップを一個ずつ確認していく
    // {
    //     for(int x = 0; x < data.size; x++)
    //     {
    //         if(JudgePair(data, x, y) == false) // ペアが作成されていないなら
    //         {
    //             // std::cout << std::endl << x << " " << y << std::endl;
    //             MakePair(data, x, y, resultInfo);
    //             // logic.MapPrint(data);

    //             // std::cout << std::endl;
    //             // std::cout << std::endl << "cout:" << y*data.size+x << std::endl << std::endl << std::endl <<std::endl << std::endl;
    //             logic.SearchPair(data);
    //         }
    //     }
    // }
    RubyMainLogic(logic, data, resultInfo);
    std::cout << "end" << std::endl;

    return resultInfo;
}

std::vector<std::vector<int>> MySort::RunMySort(Logic::Data maindata)
{
    system("cls");
    std::vector<std::vector<int>> resultInfo; // 最終的な捜査結果を保存する配列
    Data data = maindata; // problem.jsonの読み込み

    MapPrint(data);
    
    std::cout << std::endl << "pair count:" << CountPair(data) << std::endl;

    resultInfo = Solve(data);

    MapPrint(data);

    PrintResult(resultInfo);
    std::cout << std::endl << "result size:" << resultInfo.size() << std::endl;
    std::cout << std::endl << "pair count:" << CountPair(data) << std::endl;

    return resultInfo;
}