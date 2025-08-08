#include <IncludeList.hpp>

void CommsTest::MyTeamAlgorithm(void)
{
    system("cls");

    comms.MakeMatchData(); // matchData.jsonの作成

    int tempPort;
    std::string tempIpAddres;
    std::string tempPath; // APIサーバのパス指定(固定)

    while(1)
    {
        std::cout << "Creating and starting a match." << std::endl << "Please enter your IP address, port number, path." << std::endl;   

        std::cin >> tempIpAddres; // ipアドレスの設定
        std::cin >> tempPort; // ポートの設定
        std::cin >> tempPath; // パスの設定

        std::cout << std::endl << "Comms Setting---------------------------------------------------------" << std::endl << std::endl << "IP::" << tempIpAddres << std::endl << "Port::" << tempPort << std::endl;
        std::cout << "URL__http://" << tempIpAddres << ":" << tempPort << tempPath << std::endl << std::endl;
        std::cout << "----------------------------------------------------------------------" << std::endl << std::endl;

        std::cout << "This is ok? Ans is Yes or No." << std::endl << "If you enter anything else, the process will end." << std::endl;
        std::string Ans;
        std::cin >> Ans;

        if((Ans == "yes")||(Ans == "Yes")||(Ans == "y")||(Ans == "Y"))
        {
            std::cout << std::endl;
            break;
        }
        else if((Ans == "no")||(Ans == "No")||(Ans == "n")||(Ans == "N"))
        {
            system("cls");
        }
        else
        {
            std::cout << "end process" << std::endl;
            std::exit(1);
        }
    }

    const std::string ipAddres = tempIpAddres; // constに代入し変更不可にする
    const int port = tempPort;
    const std::string path = tempPath;
    const std::string filename = "match.json"; // サーバーに送信するファイルの名前
    const std::string contentType = "application/json"; // 送信するデータの形式をjsonに指定
    std::string matchData = comms.ReadFileToString(filename); // ファイルの中身を読み込み

    if(matchData.empty()) // 読み込みに失敗したらプロセスを終了する
    {
        std::exit(1);
    }

    httplib::Client cli(ipAddres, port); // インスタンスの作成

    if(auto res = cli.Post(path.c_str(), matchData, contentType))
    {
        if(res->status == 200) // postリクエストが成功したとき
        {
            std::cout << "post request successful." << std::endl;
            std::cout << "status code::" << res->status << std::endl;
            std::cout << "response body::" << res->body << std::endl;
        }
        else // ポストできたけど成功しなかったとき
        {
            std::cout << "post request failed." << std::endl; 
            std::cout << " status code::" << res->status << std::endl;
            std::cout << "response body::" << res->body << std::endl;
        }
    }
    else // そもそもポストできなかったとき
    {
        auto err = res.error();
        std::cout << "post request failed. error code::" << httplib::to_string(err) << std::endl;
    }
}