#include <IncludeList.hpp>

void CommsTest::MyTeamAlgorithm(void)
{
    comms.InitWinsock();
    
    Comms::CommsData commsdata = comms.GetCommsData();

    comms.WriteCommsdata(commsdata);

    httplib::Client cli(commsdata.IPAddres, commsdata.port);
    const std::string accessToken = "kushiro9c1b078d21baaf64b17501a8ec45953aec5962e4cd99381075a024b50";  // アクセストークンの設定

    httplib::Headers headers; // ヘッダーを作成するためのマップを作成
    headers.emplace("Procon-Token", accessToken);

    while(1)
    {
        if(auto res = cli.Get("/", headers))
        {
            if(res -> status == 200)
            {
                std::cout << "Get request successful" << std::endl;
                std::cout << "status code::" << res -> status << std::endl;
                std::cout << "response body::" << res -> body << std::endl;

                std::ofstream ofs("../problem/problem.json"); // getリクエストして受け取った問題をjsonfileとして出力
                nlohmann::json MyJson = nlohmann::json::parse(res -> body);
                if(ofs.is_open())
                {
                    ofs << MyJson.dump(4, ' ', false);
                    ofs.close();
                    std::cout << std::endl << std::endl << "Json file created." << std::endl << std::endl;
                    break;
                }
                else
                {
                    std::cerr << "The file could not be opened." << std::endl;
                }
            }
            else
            {
                std::cout << "Get request failed." << std::endl << "status code::" << res -> status << std::endl;
                std::cout << "response body::" << res -> body << std::endl;
            }
        }
        else
        {
            auto err = res.error();
            std::cout << "Get request failed." << std::endl << "error code::" << httplib::to_string(err) << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
        system("cls");
    }

    WSACleanup(); // winsockの後処理
}