#include <IncludeList.hpp>

void CommsTest::MyTeamAlgorithm(void)
{
    comms.InitWinsock(); // winsockの初期化

    Comms::CommsData commsdata = comms.GetStart(); // 試合開始までの待機と初期設定
    comms.Kakashikun(commsdata); // 敵役の接続認証

    comms.UPdataMatch(commsdata); // マッチの更新

    std::vector<std::vector<int>> resultdata; // resultdata.push_back({0, 0, 2})で追加する　関数で値を変える際は&をつける
    comms.PostResult(commsdata, resultdata); // 結果の送信
    
    comms.UPdataMatch(commsdata); // マッチの更新

    WSACleanup(); // winsockの後処理
}