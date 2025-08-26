#include <IncludeList.hpp>

bool SA::CalculationRating(Logic::Data data, Logic::Data tempdata, std::vector<std::vector<int>> resultInfo, std::vector<std::vector<int>> actionInfo)
{
    int pairNum[2] = {Logic::CountPair(data), Logic::CountPair(tempdata)};
    size_t operationSize[2] = {resultInfo.size(), actionInfo.size()};

    double pairSuccessRate[2] = {
        ((double)pairNum[0] / (double)(data.size * data.size / 2)), 
        ((double)pairNum[1] / (double)(data.size * data.size / 2))
    };
    int pairRateSet = 100;

    // 括弧を追加して計算順序を明確化
    double currentScore = (double)operationSize[0] - (pairSuccessRate[0] * pairRateSet);
    double newScore = (double)operationSize[1] - (pairSuccessRate[1] * pairRateSet);

    // 値が少ない方が良い（手数が少なく、ペア数が多い）
    return newScore < currentScore;
}

void SA::CreateApprox(Logic::Data& actiondata, std::vector<std::vector<int>>& actionInfo)
{
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> createDist(0, 100);
    
    // RotateAxisが0を返す場合の安全な処理
    int maxAxis = RotateAxis(actiondata);
    if(maxAxis <= 0)
    {
        std::cout << "Warning: RotateAxis returned " << maxAxis << ", using default range" << std::endl;
        maxAxis = 10; // デフォルト値
    }
    std::uniform_int_distribution<int> changeSizeDist(1, maxAxis);

    try
    {
        if(actionInfo.empty())
        {
            // 空の場合は新しい操作を1つ追加
            int changeOrien = changeSizeDist(gen);
            int changeSize = RotateSize(actiondata, maxAxis, changeOrien);
            
            // RotateSizeが有効な値を返すかチェック
            if(changeSize < 2 || changeSize >= actiondata.size)
            {
                changeSize = 2; // デフォルトサイズ
            }
            
            int x = AxisElementX(actiondata, changeOrien, changeSize);
            int y = AxisElementY(actiondata, changeOrien, changeSize);
            
            // 座標が有効範囲内かチェック
            if(RotateSizeJudge(actiondata, x, y, changeSize) == 0)
            {
                actionInfo.push_back({x, y, changeSize});
            }
            else
            {
                // 安全な座標を設定
                actionInfo.push_back({0, 0, 2});
            }
        }
        else
        {
            std::uniform_int_distribution<int> removeDist(0, actionInfo.size() - 1);
            int randomIndex = removeDist(gen);

            // ランダムな操作の種類を選択
            int operationType = createDist(gen);

            if(operationType < 30) // 30%の確率で要素のサイズを変更
            {
                int changeOrien = changeSizeDist(gen);
                int newSize = RotateSize(actiondata, maxAxis, changeOrien);
                
                if(newSize < 2 || newSize >= actiondata.size)
                {
                    newSize = 2; // デフォルトサイズ
                }
                
                // 境界チェックを行ってから更新
                if(RotateSizeJudge(actiondata, actionInfo[randomIndex][0], actionInfo[randomIndex][1], newSize) == 0)
                {
                    actionInfo[randomIndex][2] = newSize;
                }
            }
            else if(operationType < 60) // 30%の確率で新しい要素を追加
            {
                int changeOrien = changeSizeDist(gen);
                int changeSize = RotateSize(actiondata, maxAxis, changeOrien);
                
                if(changeSize < 2 || changeSize >= actiondata.size)
                {
                    changeSize = 2;
                }
                
                int x = AxisElementX(actiondata, changeOrien, changeSize);
                int y = AxisElementY(actiondata, changeOrien, changeSize);
                
                // 境界チェックと重複チェック
                if(RotateSizeJudge(actiondata, x, y, changeSize) == 0 && actionInfo.size() < 15)
                {
                    std::vector<int> newRow = {x, y, changeSize};
                    AddRow(actionInfo, randomIndex, newRow);
                }
            }
            else if(operationType < 80 && actionInfo.size() > 1) // 20%の確率で要素を削除
            {
                RemoveMatrixRow(actionInfo, randomIndex);
            }
            // 20%の確率で何も変更しない
        }

        // 安全にデータを適用
        if(!actionInfo.empty())
        {
            BeseResultData(actiondata, actionInfo);
            SearchPair(actiondata);
        }
    }
    catch(const std::exception& e)
    {
        std::cout << "Error in CreateApprox: " << e.what() << std::endl;
        // エラーが発生した場合は元のデータを維持
    }
}

bool SA::Boltzmann(Logic::Data data, Logic::Data actiondata, std::vector<std::vector<int>> resultInfo, std::vector<std::vector<int>> actionInfo, double temperature)
{
    // 温度が0以下の場合は受け入れない
    if (temperature <= 0.0) {
        return false;
    }

    std::mt19937 mt(static_cast<long unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
    std::uniform_real_distribution<> dist(0.0, 1.0);

    int pairNum[2] = {Logic::CountPair(data), Logic::CountPair(actiondata)};
    size_t operationSize[2] = {resultInfo.size(), actionInfo.size()};

    double pairSuccessRate[2] = {
        ((double)pairNum[0] / (double)(data.size * data.size / 2)), 
        ((double)pairNum[1] / (double)(data.size * data.size / 2))
    };
    int pairRateSet = 100;
    
    // 括弧を追加して計算を明確化
    double currentScore = (double)operationSize[0] - (pairSuccessRate[0] * pairRateSet);
    double newScore = (double)operationSize[1] - (pairSuccessRate[1] * pairRateSet);
    double deltaE = newScore - currentScore; // 悪化量（正の値が悪化）

    double acceptanceProb = std::exp(-deltaE / temperature);
    double randomValue = dist(mt);

    return randomValue < acceptanceProb;
}

std::vector<std::vector<int>> SA::RunSA(Logic::Data maindata, std::vector<std::vector<int>> seedResult)
{
    std::cout << "SA Start\n";
    
    // 入力データの検証
    if(maindata.size <= 0 || seedResult.empty())
    {
        std::cout << "Error: Invalid input data" << std::endl;
        return seedResult;
    }
    
    // 初期化
    Logic::Data bestData = maindata;
    Logic::Data currentData = maindata;
    std::vector<std::vector<int>> bestResultInfo = seedResult;
    std::vector<std::vector<int>> currentResultInfo = seedResult;
    
    try
    {
        // 初期データの設定
        BeseResultData(bestData, seedResult);
        SearchPair(bestData);
        
        int initialPairs = CountPair(bestData);
        std::cout << "Initial state - Pairs: " << initialPairs << std::endl;
        
        // 異常な値のチェック
        if(initialPairs > bestData.size * bestData.size)
        {
            std::cout << "Warning: Abnormal pair count detected: " << initialPairs << std::endl;
            return seedResult; // 安全のため早期リターン
        }
        
        currentData = bestData;
        
        // SAパラメータ
        SAparameter parameter(100000.0, 0.000001, 0.99);
        double T = parameter.T_initial;
        unsigned int long long iteration = 0;
        int acceptCount = 0;
        int improveCount = 0;
        unsigned int long long maxIterations = 1000000000000000; // 反復回数を減らして安全性を向上

        while(T > parameter.T_final) // hoken (T > parameter.T_final && iteration < maxIterations)
        {
            try
            {
                // 現在の解から近似解を生成
                Logic::Data actionData = currentData;
                std::vector<std::vector<int>> actionInfo = currentResultInfo;
                
                CreateApprox(actionData, actionInfo);
                
                // データの整合性チェック
                int actionPairs = CountPair(actionData);
                if(actionPairs > actionData.size * actionData.size)
                {
                    std::cout << "Warning: Abnormal pair count in action: " << actionPairs << std::endl;
                    T *= parameter.alpha; // 温度だけ下げて次のイテレーションへ
                    iteration++;
                    continue;
                }

                if(CalculationRating(currentData, actionData, currentResultInfo, actionInfo))
                {
                    // 解が改善された場合
                    currentData = actionData;
                    currentResultInfo = actionInfo;
                    improveCount++;
                    
                    // 最良解も更新
                    if(CalculationRating(bestData, actionData, bestResultInfo, actionInfo))
                    {
                        bestData = actionData;
                        bestResultInfo = actionInfo;
                    }
                }
                else
                {
                    // 悪化した場合、確率的に受け入れる
                    if(Boltzmann(currentData, actionData, currentResultInfo, actionInfo, T))
                    {
                        currentData = actionData;
                        currentResultInfo = actionInfo;
                        acceptCount++;
                    }
                    // 受け入れられない場合は現在の解を維持
                }

                // 温度の冷却
                T *= parameter.alpha;
                iteration++;
                
                // 進行状況の表示（頻度を下げる）
                if(iteration % 200 == 0)
                {
                    int bestPairs = CountPair(bestData);
                    int currentPairs = CountPair(currentData);
                    
                    std::cout << "Iter: " << iteration << ", T: " << std::fixed << std::setprecision(6) << T 
                             << ", Best: " << bestPairs << ", Current: " << currentPairs
                             << ", Acc: " << acceptCount << ", Imp: " << improveCount << std::endl;
                }
            }
            catch(const std::exception& e)
            {
                std::cout << "Error in iteration " << iteration << ": " << e.what() << std::endl;
                // エラーが発生した場合は温度を下げて続行
                T *= parameter.alpha;
                iteration++;
            }
        }

        std::cout << "\nSA Completed:" << std::endl;
        std::cout << "Final Temperature: " << T << std::endl;
        std::cout << "Total Iterations: " << iteration << std::endl;
        std::cout << "Accepted Solutions: " << acceptCount << std::endl;
        std::cout << "Improved Solutions: " << improveCount << std::endl;
        std::cout << "Best Pair Count: " << CountPair(bestData) << std::endl;
        std::cout << "Best Result Size: " << bestResultInfo.size() << std::endl;

        // 最終結果の表示（エラーが起きやすいので try-catch で囲む）
        try
        {
            MapPrint(bestData);
            PrintResult(bestResultInfo);
        }
        catch(const std::exception& e)
        {
            std::cout << "Error in final output: " << e.what() << std::endl;
        }

        return bestResultInfo;
    }
    catch(const std::exception& e)
    {
        std::cout << "Critical error in RunSA: " << e.what() << std::endl;
        return seedResult; // エラーが発生した場合は元の結果を返す
    }
}