#include <IncludeList.hpp>

void Frame::Run()
{
    SetConsoleOutputCP(CP_UTF8); // コンソール上での文字コードの設定
    int timer = clock();
    Logic logic;

    InitWinsock(); // winsockの初期化

    // Comms::CommsData commsdata = GetStart(); // 試合開始までの待機と初期設定
    // Kakashikun(commsdata);

    Logic::Data maindata = logic.ReadProblem();

    std::vector<std::vector<int>> sortResult = RunMySort(maindata);
    // RunSA(maindata, sortResult);
    // RunTSandHC(maindata, sortResult);

    RunGA(maindata, sortResult);

    // Comms::PostResult(commsdata, RunSA(maindata, sortResult)); // 結果の送信   
    // Comms::UPdataMatch(commsdata); // マッチの更新

    WSACleanup(); // winsockの後処理
    printf("Execution Time: %.4lf sec\n\n", 1.0 * (clock() - timer) / CLOCKS_PER_SEC);
}