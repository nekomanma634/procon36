#include <IncludeList.hpp>

bool SA::CalculationRating(Logic::Data data, Logic::Data tempdata, std::vector<std::vector<int>> resultInfo, std::vector<std::vector<int>> actionInfo) // 変更後の解が今よりいいとtrue反対はfalse
{
    int pairNum[2] = {Logic::CountPair(data), Logic::CountPair(tempdata)}; // ペアが何個作成されているか 元のデータ,現在のデータの順
    size_t operationSize[2] = {resultInfo.size(), actionInfo.size()}; // 操作回数の確認

    double pairSuccessRate[2] = {((double)pairNum[0] / (double)(data.size * data.size / 2)), ((double)pairNum[1] / (double)(data.size * data.size / 2))}; // すべて揃って1
    int pairRateSet = 10; // ペアがそろっている個数に対しての重みの定数

    // std::cout << pairNum[0] << "\n" << pairNum[1] << "\n";
    // std::cout << pairSuccessRate[0] << "\n" << pairSuccessRate[1] << "\n";
    // std::cout << operationSize[0]-pairSuccessRate[0]*pairRateSet << "\n" << operationSize[1]-pairSuccessRate[1]*pairRateSet << "\n";

    if(operationSize[0]-pairSuccessRate[0]*pairRateSet > operationSize[1]-pairSuccessRate[1]*pairRateSet) // 変更後の方が優れているなら 値が少ない方が良い
    {
        return true;
    }

    return false;
}

void SA::CreateApprox(Logic::Data& actiondata, std::vector<std::vector<int>>& actionInfo)
{
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    int opeDelete = 1; // 操作結果を削除する確率
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> createDist(0, 100000);
    std::uniform_int_distribution<int> changeSizeDist(1, RotateAxis(actiondata)); // サイズを変化させるためのやつ

    // for(int i = 0; i < 3; i++)
    // {
        // std::cout << "\n" << i << std::endl;

        if(actionInfo.empty()) // 行数が0の場合はスキップ
        {
            std::cout << "actionInfo is empty, skipping." << std::endl;
        }
        else
        {
            std::uniform_int_distribution<int> removeDist(0, actionInfo.size() - 1); // 最新のサイズに基づいて乱数分布を生成
            int randomIndex = removeDist(gen);

            actionInfo[randomIndex][2] = RotateSize(actiondata, RotateAxis(actiondata), changeSizeDist(gen)); // sizeをランダムに変化させる

            if(createDist(gen) > opeDelete) // 要素の削除
            {
                RemoveMatrixRow(actionInfo, randomIndex);
            }
        }

    std::cout << "\n BeseResultData \n";
    PrintResult(actionInfo);
    BeseResultData(actiondata, actionInfo); // dataの変形
    std::cout << "\n SearchPair \n";
    SearchPair(actiondata);
}

bool SA::Boltzmann(Logic::Data data, Logic::Data actiondata, std::vector<std::vector<int>> resultInfo, std::vector<std::vector<int>> actionInfo, double temperature) // 解を受け入れる場合はtrue,受け入れない場合はfalse
{
    std::mt19937 mt(static_cast<long unsigned int>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
    std::uniform_real_distribution<> dist(0.0, 1.0);

    int pairNum[2] = {Logic::CountPair(data), Logic::CountPair(actiondata)}; // ペアが何個作成されているか 元のデータ,現在のデータの順
    size_t operationSize[2] = {resultInfo.size(), actionInfo.size()}; // 操作回数の確認

    double pairSuccessRate[2] = {((double)pairNum[0] / (double)(data.size * data.size / 2)), ((double)pairNum[1] / (double)(data.size * data.size / 2))}; // すべて揃って1
    int pairRateSet = 10;                                                                                                                                 // ペアがそろっている個数に対しての重みの定数
    double deltaE = (double)operationSize[1]-pairSuccessRate[1]*pairRateSet - (double)operationSize[0]-pairSuccessRate[0]*pairRateSet;                    // 悪化率

    double acceptanceProb = std::exp(-deltaE / temperature); // 受け入れる確率
    double randomValue = dist(mt);

    if(randomValue < acceptanceProb) // 解が受け入れられる場合
    {
        return true;
    }

    return false;
}

std::vector<std::vector<int>> SA::RunSA(Logic::Data maindata, std::vector<std::vector<int>> seedResult)
{
    std::cout << "SA\n\n";                                      // 初期設定
    Logic::Data Bestdata = maindata;                            // 優れている方のデータ
    Logic::Data actiondata = Bestdata;                          // 変化させるデータ
    std::vector<std::vector<int>> BestresultInfo = seedResult;  // 優れている方のデータ
    std::vector<std::vector<int>> actionInfo = seedResult;      // 変化させるデータ
    BeseResultData(Bestdata, seedResult);
    BeseResultData(actiondata, seedResult);
    MapPrint(Bestdata);
    SearchPair(Bestdata);
    SearchPair(actiondata);

    std::cout << "\nrotateAxis:" << RotateAxis(actiondata) << std::endl;
    SAparameter parameter(1000.0, 0.0, 0.99);            // 初期温度,終了温度,冷却率の順
    std::cout << std::fixed << std::setprecision(5);    // 小数点以下五桁で表示するようにする

    double T = parameter.T_initial; // 実際に扱う温度変数の宣言
    int iteration = 0;              // 焼きなまし法のループ回数

    while(T > parameter.T_final)
    {
        std::cout<<"\nmain roop\n";
        CreateApprox(actiondata, actionInfo);
        std::cout<<"\nCreateApprox\n";

        if(CalculationRating(Bestdata, actiondata, BestresultInfo, actionInfo) == true) // 変化後の方が良い場合
        {
            std::cout<<"\nCalculationRating\n";
            Bestdata = actiondata; // 値の更新
            BestresultInfo = actionInfo;
            SearchPair(Bestdata);
            BeseResultData(Bestdata, BestresultInfo);
        }
        else // 悪化した場合は確率的に採用
        {
            std::cout<<"\nCalculationRating(else)\n";
            if(Boltzmann(Bestdata, actiondata, BestresultInfo, actionInfo, T) == true) // 一定確率で受け入れる場合の処理
            {
                std::cout<<"\nBoltzmann\n";
                Bestdata = actiondata; // 値の更新
                BestresultInfo = actionInfo;
                SearchPair(Bestdata);
                BeseResultData(Bestdata, BestresultInfo);
            }
        }

        T *= parameter.alpha; // 温度の冷却

        // if(iteration % 1000 == 0) // 進行状況の表示
        // {
        //     //
        // }

        iteration++;
    }

    MapPrint(Bestdata);
    PrintResult(BestresultInfo);

    return BestresultInfo;
}