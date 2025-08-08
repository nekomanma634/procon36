#include <IncludeList.hpp>

void Comms::MakeMatchData()
{
    int size = 4;
    int startTime = 0;
    int matchTime = 0;

    std::cout << "Create a match. Enter the size, match duration, and time until the start." << std::endl << std::endl;
    std::cin >> size;
    std::cin >> matchTime;
    std::cin >> startTime;

    Data data(size);
    MapInit(data);
    std::vector<std::vector<int>> Map = data.map;

    nlohmann::json MyJson; // jsonオブジェクトの作成

    nlohmann::json playerArry = nlohmann::json::array();

    nlohmann::json playerInfo_1;
    playerInfo_1["token"] = "player1";
    playerInfo_1["name"] = "高専1";
    playerArry.push_back(playerInfo_1);

    nlohmann::json playerInfo_2;
    playerInfo_2["token"] = "player2";
    playerInfo_2["name"] = "高専2";
    playerArry.push_back(playerInfo_2);

    MyJson["match"]["players"] = playerArry;

    nlohmann::json fieldArray = nlohmann::json::array();
    fieldArray = Map;
    MyJson["match"]["problem"]["field"]["size"] = size;
    MyJson["match"]["problem"]["field"]["entities"] = fieldArray;

    MyJson["match"]["duration"] = matchTime; // 試合時間
    MyJson["start"] = startTime; // スタート時間

    std::ofstream ofs("match.json");
    if(ofs.is_open())
    {
        ofs << MyJson.dump(4, ' ', false); //dumpでインデント4で成形,falseでキーのソートを無効化
        ofs.close();
        std::cout << std::endl << std::endl << "Json file created." << std::endl << std::endl;
    }
    else
    {
        std::cerr << "The file could not be opened." << std::endl;
    }
}

std::string Comms::ReadFileToString(const std::string& filename)
{
    std::ifstream file(filename);

    if(!file.is_open())
    {
        std::cerr << "Error: Could not open file" << filename << std::endl;
        return " ";
    }

    std::stringstream buffer;
    buffer << file.rdbuf(); // readbuffer

    return buffer.str();
}

Comms::CommsData Comms::MakeMatch()
{
    SetConsoleOutputCP(CP_UTF8);
    system("cls");

    MakeMatchData(); // matchData.jsonの作成

    int tempPort;
    std::string tempIpAddres;
    std::string tempPath; // APIサーバのパス指定(固定)

    while(1)
    {
        std::cout << "Creating and starting a match." << std::endl << "Please enter your IP address, port number, path." << std::endl;   

        std::cin >> tempIpAddres;   // ipアドレスの設定
        std::cin >> tempPort;       // ポートの設定
        std::cin >> tempPath;       // パスの設定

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

    const std::string ipAddres = tempIpAddres;              // constに代入し変更不可にする
    const int port = tempPort;
    const std::string path = tempPath;
    const std::string filename = "match.json";              // サーバーに送信するファイルの名前
    const std::string contentType = "application/json";     // 送信するデータの形式をjsonに指定
    std::string matchData = ReadFileToString(filename);     // ファイルの中身を読み込み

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

    Comms::CommsData commsdata(ipAddres, port);
    return commsdata; // ipとportをリターンで返す(構造体でまとめている)
}

Comms::CommsData Comms::GetCommsDataInfo()
{
    std::cout << "Please enter your IP address and port number." << std::endl;
}