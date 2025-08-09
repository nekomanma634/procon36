#include <IncludeList.hpp>

void CommsTest::MyTeamAlgorithm(void)
{
    system("cls");
    comms.InitWinsock();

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
            ipv4Addres = comms.GetLocalIpv4();
        }
        else if((Searchjudge == "no")||(Searchjudge == "No")||(Searchjudge == "n")||(Searchjudge == "N"))
        {
            ipv4Addres = comms.GetIpv4Addres();
        }

        std::cout << "Please enter the port." << std::endl;
        std::cin >> port;

        std::cout << "Is this IP address,port okay?" << std::endl << ipv4Addres << std::endl;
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
    
    WSACleanup(); // winsockの後処理
}