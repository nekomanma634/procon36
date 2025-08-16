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
    playerInfo_1["token"] = "kushiro9c1b078d21baaf64b17501a8ec45953aec5962e4cd99381075a024b50";
    playerInfo_1["name"] = "釧路高専";
    playerArry.push_back(playerInfo_1);

    nlohmann::json playerInfo_2;
    playerInfo_2["token"] = "Kakashikun";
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

void Comms::CreateResultJson(std::vector<std::vector<int>> resultdata)
{
    nlohmann::json resultJson;
    nlohmann::json resultArray = nlohmann::json::array();

    for(int i = 0; i < resultdata.size(); i++) // 操作回数回のループで出力
    {
        resultArray.push_back({{"x", resultdata[i][0]}, {"y", resultdata[i][1]}, {"n", resultdata[i][2]}});
    }

    resultJson["ops"] = resultArray;

    std::ofstream ofs("../result/result.json");
    if(ofs.is_open())
    {
        ofs << resultJson.dump(4, ' ', false); //dumpでインデント4で成形,falseでキーのソートを無効化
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

void Comms::MakeMatch()
{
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
        if(res -> status == 200) // postリクエストが成功したとき
        {
            std::cout << "post request successful." << std::endl;
            std::cout << "status code::" << res -> status << std::endl;
            std::cout << "response body::" << res -> body << std::endl;
        }
        else // ポストできたけど成功しなかったとき
        {
            std::cout << "post request failed." << std::endl; 
            std::cout << " status code::" << res -> status << std::endl;
            std::cout << "response body::" << res -> body << std::endl;
        }
    }
    else // そもそもポストできなかったとき
    {
        auto err = res.error();
        std::cout << "post request failed. error code::" << httplib::to_string(err) << std::endl;
    }
}

void Comms::Kakashikun(CommsData commsdata)
{
    system("cls");

    httplib::Client cli(commsdata.IPAddres, commsdata.port);
    httplib::Headers headers = MakeHeaders("Procon-Token", "player2");

    if(auto res = cli.Get("/", headers))
    {
        if(res -> status == 200)
        {
            std::cout << "KAKASHI Get request successful" << std::endl;
            std::cout << "status code::" << res -> status << std::endl;
            std::cout << "response body::" << res -> body << std::endl;
            std::cout << "updata match json." << std::endl;

            CreateProblemJson(res -> body);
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
}

void Comms::PostResult(CommsData commsdata, std::vector<std::vector<int>> resultdata)
{
    system("cls");

    CreateResultJson(resultdata);

    httplib::Client cli(commsdata.IPAddres, commsdata.port);
    const std::string contentType = "application/json"; // 送信するデータをjson形式に設定
    std::string resultData = ReadFileToString("../result/result.json");

    if(auto res = cli.Post("/", commsdata.headers, resultData, contentType))
    {
        if(res -> status == 200)
        {
            std::cout << "Post request successful" << std::endl;
            std::cout << "status code::" << res -> status << std::endl;
            std::cout << "response body::" << res -> body << std::endl;
        }
        else
        {
            std::cout << "Post request failed." << std::endl << "status code::" << res -> status << std::endl;
            std::cout << "response body::" << res -> body << std::endl;
        }
    }
    else
    {
        auto err = res.error();
        std::cout << "Post request failed." << std::endl << "error code::" << httplib::to_string(err) << std::endl;
    }
}

Comms::CommsData Comms::GetStart()
{
    Comms::CommsData commsdata = GetCommsData(); // ipとポートを取得

    WriteCommsdata(commsdata); // ipとポートの出力

    httplib::Client cli(commsdata.IPAddres, commsdata.port);

    const std::string accessToken = "kushiro9c1b078d21baaf64b17501a8ec45953aec5962e4cd99381075a024b50";  // アクセストークンの設定
    httplib::Headers headers = MakeHeaders("Procon-Token", accessToken); // ヘッダーを作成するためのマップを作成

    while(1) // 情報が取得できるまで繰り返す
    {
        if(auto res = cli.Get("/", headers))
        {
            if(res -> status == 200)
            {
                std::cout << "Get request successful" << std::endl;
                std::cout << "status code::" << res -> status << std::endl;
                std::cout << "response body::" << res -> body << std::endl;

                CreateProblemJson(res -> body);

                break;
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

    std::ifstream problemfile("../problem/problem.json"); // jsonfileの読み込み
    nlohmann::json problemjson;
    problemfile >> problemjson;

    std::time_t startUnixTime = problemjson["startsAt"];

    std::tm StartTime = DereferenceTmptr(GetTime(startUnixTime));
    WaitingStartTime(StartTime); // 試合が開始されるまで待機

    if(auto res = cli.Get("/", headers))
    {
        if(res -> status == 200)
        {
            std::cout << "Get request successful" << std::endl;
            std::cout << "status code::" << res -> status << std::endl;
            std::cout << "response body::" << res -> body << std::endl;

            CreateProblemJson(res -> body);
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

    commsdata.headers = headers;
    return commsdata;
}

void Comms::UPdataMatch(CommsData commsdata)
{
    system("cls");

    httplib::Client cli(commsdata.IPAddres, commsdata.port);

    if(auto res = cli.Get("/", commsdata.headers))
    {
        if(res -> status == 200)
        {
            std::cout << "Get request successful" << std::endl;
            std::cout << "status code::" << res -> status << std::endl;
            std::cout << "response body::" << res -> body << std::endl;
            std::cout << "updata match json." << std::endl;

            CreateProblemJson(res -> body);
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
}

void Comms::InitWinsock()
{
    if(WSAStartup(MAKEWORD(2, 2), &wasData) != 0) // バージョン指定とエラー処理
    {
        std::cerr << "WSAStartup failed." << std::endl;
        std::exit(1); // winsockを初期化できなかったら
    }
}

void Comms::WriteCommsdata(CommsData commsdata)
{
    system("cls");
    std::cout << "IP Addres::" << commsdata.IPAddres << std::endl << "port::" << commsdata.port << std::endl;
}

std::string Comms::GetLocalIpv4()
{
    std::vector<std::string> addresses;
    ULONG bufferSize = 0; // IP_ADAPTER_INFOのサイズを格納する変数

    GetAdaptersInfo(nullptr, &bufferSize); // 最初の呼び出しで必要なバッファサイズを取得

    std::vector<BYTE> buffer(bufferSize); // 必要なサイズのバッファを確保
    PIP_ADAPTER_INFO pAdapterInfo = reinterpret_cast<PIP_ADAPTER_INFO>(buffer.data());

    if(GetAdaptersInfo(pAdapterInfo, &bufferSize) != ERROR_SUCCESS) // アダプター情報を取得(得られなかったらアドレスを返して関数を終了する)
    {
        std::cerr << "GetAdaptersInfo failed." << std::endl;
        std::exit(1);
    }

    PIP_ADAPTER_INFO pAdapter = pAdapterInfo;
    while(pAdapter) // IPアドレスが有効なアダプターのみ対象
    {
        if(pAdapter -> IpAddressList.IpAddress.String[0] != '\0' && std::string(pAdapter -> IpAddressList.IpAddress.String) != "0.0.0.0")
        {
            addresses.push_back(pAdapter -> IpAddressList.IpAddress.String);
        }
        pAdapter = pAdapter -> Next;
    }

    std::vector<std::string> ipv4Addresses = addresses;
    if(ipv4Addresses.empty()) // ipv4アドレスが存在しなかったら
    {
        std::cout << "No IPv4 addresses found." << std::endl;
    }
    else // ipv4アドレスが存在する場合
    {
        std::cout << "Found IPv4 addresses:" << std::endl;
        for(int i = 0; const auto& addr : ipv4Addresses)
        {
            std::cout << i << ":_ " << addr << std::endl;
            i++;
        }
    }

    int resultnum = 0;
    std::cout << "Please specify the address with numbers starting from 0 in order from the top." << std::endl;
    std::cin >> resultnum;

    return ipv4Addresses[resultnum];
}

std::string Comms::GetIpv4Addres()
{
    std::string ipv4Addres;

    std::cout << "Please enter your IP address and port number." << std::endl;
    std::cin >> ipv4Addres;

    return ipv4Addres;
}

Comms::CommsData Comms::GetCommsData()
{
    system("cls");

    int port;                   // ポート番号
    std::string ipv4Addres;     // ipv4アドレス
    std::string Searchjudge;
    std::string judgebreak;

    while(1)
    {
        std::cout << "Search for IP address? Yes,No" << std::endl;
        std::cin >> Searchjudge;

        if((Searchjudge == "yes")||(Searchjudge == "y")||(Searchjudge == "Yes")||(Searchjudge == "Y"))
        {
            ipv4Addres = GetLocalIpv4();
        }
        else if((Searchjudge == "no")||(Searchjudge == "No")||(Searchjudge == "n")||(Searchjudge == "N"))
        {
            ipv4Addres = GetIpv4Addres();
        }

        std::cout << "Please enter the port." << std::endl;
        std::cin >> port;

        std::cout << "Is this IP address, port okay? yes no" << std::endl << ipv4Addres  << std::endl << port << std::endl;
        std::cin >> judgebreak;

        if((judgebreak == "yes")||(judgebreak == "y")||(judgebreak == "Yes")||(judgebreak == "Y"))
        {
            break;
        }
        else if((judgebreak != "no")||(judgebreak != "No")||(judgebreak != "n")||(judgebreak != "N"))
        {
            std::exit(1);
        }
    }

    CommsData result(ipv4Addres, port);
    return result;
}

httplib::Headers Comms::MakeHeaders(std::string key, const std::string token)
{
    httplib::Headers headers; // ヘッダーを作成するためのマップを作成
    headers.emplace(key, token);

    return headers;
}

std::tm* Comms::GetTime(std::time_t unixTime)
{
    if(unixTime == 0) // 現在時刻の取得
    {
        std::time_t currentTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        return std::localtime(&currentTime);
    }
    else // unixtimeの変換
    {
        std::tm* localTimeInfo = std::localtime(&unixTime);
        return localTimeInfo;
    }
}

void Comms::PrintTime(std::tm* timeInfo)
{
    if(timeInfo)
    {
        char buffer[80];
        std::strftime(buffer, sizeof(buffer), "%H:%M:%S", timeInfo);

        std::cout << buffer << std::endl;
    }
}

std::tm Comms::DereferenceTmptr(std::tm* tmPtr)
{
    return *tmPtr;
}

void Comms::WaitingStartTime(const std::tm& targetTm)
{
    while(1) // 開始時間になるまで繰り返す
    {
        std::tm* nowTimeInfo = Comms::GetTime(0);

        if((nowTimeInfo -> tm_min > targetTm.tm_min) || (nowTimeInfo -> tm_min == targetTm.tm_min && nowTimeInfo -> tm_sec >= targetTm.tm_sec)) // 開始時刻になったらbreak
        {
            std::cout << "It's time for the game to start." << std::endl << "Processing will begin." << std::endl;
            break;
        }

        std::this_thread::sleep_for(std::chrono::seconds(1)); // 時間になっていないなら一秒待機
    }
}

void Comms::CreateProblemJson(std::string resBody)
{
    std::ofstream ofs("../problem/problem.json"); // getリクエストして受け取った問題をjsonfileとして出力
    nlohmann::json MyJson = nlohmann::json::parse(resBody);
    if(ofs.is_open())
    {
        ofs << MyJson.dump(4, ' ', false);
        ofs.close();
        std::cout << std::endl << std::endl << "Json file created." << std::endl << std::endl;
    }
    else
    {
        std::cerr << "The file could not be opened." << std::endl;
    }
}