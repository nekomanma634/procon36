#include <IncludeList.hpp>

void TestType::MyTeamAlgorithm(void)
{
    system("cls");

    int mapsize = 4;
    int size,x,y,element;
    int select;
    bool end = false;

    Logic::Data data(mapsize); //データを保存する構造体
    MapInit(data);
    MapPrint(data);

    while(end == false)
    {
        SearchPair(data);

        printf("\n0_kaiten 1_makepair 2_end\n");
        std::cin >> select;

        switch(select)
        {
            case 0:
                printf("\n x y size\n");
                std::cin >> x;
                std::cin >> y;
                std::cin >> size;
                printf("\nx:%d y:%d size:%d\n",x, y, size);
                Rotation(data, x, y, size);
                
                MapPrint(data);
            break;

            case 1:
                printf("\nelement\n");
                std::cin >> element;
                printf("\nelement:%d\n",element);
                MakePair(data, element);
                
                MapPrint(data);
            break;

            case 2:
                end = true;
            break;
        }
    }
}