#include <IncludeList.hpp>

void CommsTest::MyTeamAlgorithm(void)
{
    comms.InitWinsock();

    Comms::CommsData commsdata = comms.GetStart();

    comms.UPdataMatch(commsdata);

    ResultData resultdata(1);
    comms.PostResult(commsdata, resultdata);

    WSACleanup(); // winsockの後処理
}