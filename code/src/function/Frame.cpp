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

    // BeamSearch BS(1, maindata);
    // bestResult = BS.RunBS();

    comms.PostResult(commsdata, bestResult);

    while(1)
    {
        std::vector<std::vector<int>> gaResult = ga.RunGA(maindata, tempGene);    // GAの起動

        Logic::Data tempData = maindata;
        logic.BeseResultData(tempData, gaResult);

        if(sortResult.size() > gaResult.size() && maxPairNum == logic.CountPair(tempData))
        {
            bestResult = gaResult;
            comms.CreateResultJson(gaResult); // test
            // comms.PostResult(commsdata, bestResult);
        }
        else
        {
            tempGene = gaResult;
        }

        tempData = maindata;
        // comms.UPdataMatch(commsdata);
    }

    WSACleanup(); // winsockの後処理
    printf("Execution Time: %.4lf sec\n\n", 1.0 * (clock() - timer) / CLOCKS_PER_SEC);
}