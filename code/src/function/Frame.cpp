#include <IncludeList.hpp>

void Frame::Run()
{
    SetConsoleOutputCP(CP_UTF8); // コンソール上での文字コードの設定
    int timer = clock();

    comms.InitWinsock(); // winsockの初期化

    // Comms::CommsData commsdata = comms.GetStart(); // 試合開始までの待機と初期設定
    // comms.Kakashikun(commsdata);

    Logic::Data maindata = logic.ReadProblem(); // now

    std::vector<std::vector<int>> sortResult = mysort.RunMySort(maindata); // now
    // RunSA(maindata, sortResult);
    // RunTSandHC(maindata, sortResult);

    ga.RunGA(maindata, sortResult); // now

    // Comms::PostResult(commsdata, RunSA(maindata, sortResult)); // 結果の送信
    // comms.PostResult(commsdata, sortResult);   
    // comms.UPdataMatch(commsdata); // マッチの更新

    WSACleanup(); // winsockの後処理
    printf("Execution Time: %.4lf sec\n\n", 1.0 * (clock() - timer) / CLOCKS_PER_SEC);
}