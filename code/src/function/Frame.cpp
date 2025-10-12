#include <IncludeList.hpp>

void Frame::Run()
{
    SetConsoleOutputCP(CP_UTF8); // コンソール上での文字コードの設定
    int timer = clock();

    comms.InitWinsock(); // winsockの初期化

    Comms::CommsData commsdata = comms.GetStart(); // 試合開始までの待機と初期設定

    std::vector<std::vector<int>> bestResult;
    std::vector<std::vector<int>> tempGene;

    Logic::Data maindata = logic.ReadProblem();
    int maxPairNum = maindata.size * maindata.size / 2;

    std::vector<std::vector<int>> sortResult = mysort.RunMySort(maindata);      // ソートアルゴリズムの起動
    comms.CreateResultJson(sortResult);
    bestResult = sortResult;
    tempGene = sortResult;

    comms.PostResult(commsdata, bestResult);

    std::vector<std::vector<int>> bsResult = bs.RunBS();

    Logic::Data tempData = maindata;
    Logic::Data sorttempData = maindata;

    logic.BeseResultData(tempData, bsResult);
    logic.BeseResultData(sorttempData, sortResult);

    std::cout << "\n pair: " << logic.CountPair(tempData) << "\n";

    int num = logic.CountPair(tempData);
    if(num = tempData.map.size() * tempData.map.size() /2)
    {
        comms.PostResult(commsdata, bsResult);
    }

    for(int i = 0; i < bsResult.size(); i++)
    {
        std::cout << bsResult[i][0] << " " << bsResult[i][1] << " " << bsResult[i][2] << "\n";
    }
    std::cout << "\n size: " << bsResult.size() << "\n";

    WSACleanup(); // winsockの後処理
    printf("Execution Time: %.4lf sec\n\n", 1.0 * (clock() - timer) / CLOCKS_PER_SEC);
}