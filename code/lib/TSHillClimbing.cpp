#include <IncludeList.hpp>

double TSandHC::CalculationRating(Logic::Data data, std::vector<std::vector<int>> info)
{
    int pairNum = Logic::CountPair(data);
    int infoSize = info.size();
    int pairRateSet = 50; // ペアが出来ていることに対する重み

    double pairRate = (double)pairNum / (double)(data.size * data.size / 2); // そのmapにおいてできるはずのペア数と実際にペアができている数との比

    return (double)infoSize - (pairRate * pairRateSet);
}

void TSandHC::CreateApprox(Logic::Data& data, bool deleteElement, std::vector<std::vector<int>>& info)
{
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count(); // 乱数の初期設定
    std::mt19937 gen(seed);

    int maxAxis = RotateAxis(data);                                     // とりあえずエラー処理は書かない方針で
    std::uniform_int_distribution<int> changeSizeOrienDist(1, maxAxis);      // 総和軸の長さをもとにしている乱数
    std::uniform_int_distribution<int> removeDist(0, info.size() - 1);  // infoの長さをもとにしている乱数
    int randomIndex = removeDist(gen);
    int changeOrien = changeSizeOrienDist(gen);
    int newSize = RotateSize(data, maxAxis, changeOrien);

    if(newSize < 2 || newSize >= data.size) // newsizeのエラー処理
    {
        newSize = 2;
    }

    if(deleteElement == true && !info.empty())  // 解を削除する場合
    {
        if(info.size() > 1)                     // infoの長さが2以上なら
        {
            RemoveMatrixRow(info, randomIndex); // 解の削除
        }
    }
    else // しない場合(サイズの変更)
    {
        if(RotateSizeJudge(data, info[randomIndex][0], info[randomIndex][1], newSize) == 0) // 本当に回転できるサイズなかの確認
        {
            info[randomIndex][2] = newSize; // sizeの変更
        }
    }
}

std::vector<std::vector<int>> TSandHC::RunTSandHC(Logic::Data seedData, std::vector<std::vector<int>> seedResult)
{
    Logic::Data data = seedData;                            // 初期状態の問題を保存
    std::vector<std::vector<int>> bestInfo = seedResult;    // 一番良い解を保存する変数
    std::vector<std::vector<int>> actionInfo = seedResult;  // 値を変化させていく変数

    Parameter parameter(5000, 100);                        // 解を削除した後に解が優れるようになるか確かめる回数とメインループの最大反復回数
    int iterationsNum = 1;                                  // 反復した回数を記録する変数
    bool end = false;                                       // 解が少しでも優れたら止まる

    while(end == false && parameter.maxIterations >= iterationsNum) // 解が少しでも優れたときかつ最大試行回数になったら
    {
        int bestRate = CalculationRating(data, bestInfo);       // 評価値の計算(最良)

        CreateApprox(data, true, actionInfo);                   // 解の中の一つを削除
        int actionRate = CalculationRating(data, actionInfo);   // 評価値の計算(変更後の物)

        data = seedData;
        BeseResultData(data, actionInfo);
        std::cout << "CountPair:" << Logic::CountPair(data) << std::endl;
        if((actionRate < bestRate) && (Logic::CountPair(data) == (data.size * data.size / 2))) // この時点で解が優れているならループを抜ける
        {
            std::cout << "Improvement found! New Best Rate: " << bestRate << std::endl;
            end = true;
            break;
        }

        data = seedData;                                        // dataの初期化
        std::vector<std::vector<int>> tempInfo = actionInfo;    // 要素を一つ消した状態で保存しておく変数

        for(int i = 0; i < parameter.ratingMaxIterations; i++)
        {
            CreateApprox(data, false, actionInfo);                  // ランダムに解の中のサイズを変更
            int actionRate = CalculationRating(data, actionInfo);   // 評価値の計算(変更後の物)
            
            data = seedData;
            BeseResultData(data, actionInfo);
            std::cout << "CountPair:" << Logic::CountPair(data) << std::endl;
            if((actionRate < bestRate) && Logic::CountPair(data) == (data.size * data.size / 2)) // この時点で解が優れているならループを抜ける
            {
                std::cout << "Improvement found! New Best Rate: " << bestRate << std::endl;
                end = true;
                break;
            }

            actionInfo = tempInfo;                                  // actioninfoを解を削除した段階まで戻す
            data = seedData;                                        // dataの初期化
        }

        if(iterationsNum % 10 == 0 || end == true) // 途中経過の表示
        {
            std::cout << std::endl << 
            "iterations:"       << iterationsNum        << std::endl <<
            "BestRate:"         << bestRate             << std::endl <<
            "ActionRate:"       << actionRate           << std::endl <<
            "seedResultsize:"   << seedResult.size()    << std::endl <<
            "bestResultSize:"   << bestInfo.size()      << std::endl;
        }

        actionInfo = tempInfo; // actionInfoをもとのinfoにして再起
        iterationsNum++;
    }

    std::cout << std::endl << 
    "iterations:"       << iterationsNum        << std::endl <<
    "seedResultsize:"   << seedResult.size()    << std::endl <<
    "bestResultSize:"   << bestInfo.size()      << std::endl;

    PrintResult(bestInfo);
    BeseResultData(data, bestInfo);
    MapPrint(data);

    return bestInfo;
}