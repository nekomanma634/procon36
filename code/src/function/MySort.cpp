#include <IncludeList.hpp>
#include <queue>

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