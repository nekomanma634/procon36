#include <IncludeList.hpp>

void TypePower::MakePair(Logic::Data data) // 左上を原点として右,下の順に選んでいく関数
{
    std::vector<std::vector<int>> section(2, std::vector<int>(2)); // sectionの大きさは2*2

    SearchPair(data);

    for(int i = 0; i < data.size/2; i++) // 作成するペアの個数分のソートなため
    {
        for(int j = 0; j < data.size; j++)
        {
            int x = j;
            int y = i;
            printf("\nX_%d Y_%d\n",x,y);
        }
    }
}

void TypePower::RunTypePower(Logic::Data data)
{
    system("cls");
    MapInit(data);
    MapPrint(data);
    MakePair(data);
    MapPrint(data);
}

void TypePower::MyTeamAlgorithm(void)
{
    int size = 6;

    Logic::Data data(size);

    RunTypePower(data);
}