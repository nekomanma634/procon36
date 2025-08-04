#include <IncludeList.hpp>

void CommsTest::MyTeamAlgorithm(void)
{
    system("cls");

    int tempPort;
    std::string tempIpAddres;
    std::string tempPath; // APIサーバのパス指定(固定)

    while(1)
    {
        std::cout << "Please enter your IP address, port number, path." << std::endl;   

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
    httplib::Client cli(ipAddres, port); // インスタンスの作成
}