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

    std::ofstream ofs("../match.json");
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
    std::ifstream file("../"+filename);

    if(!file.is_open())
    {
        std::cerr << "Error: Could not open file" << filename << std::endl;
        return " ";
    }

    std::stringstream buffer;
    buffer << file.rdbuf(); // readbuffer

    return buffer.str();
}