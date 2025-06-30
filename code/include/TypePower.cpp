#include <IncludeList.hpp>

int TypePower::InfoSection(Logic::Data data, std::vector<std::vector<int>> section, int pointX, int pointY) // sectionの原点は左上
{
    if(section[0][0] == section[0][1]) // 横 セクションの原点の要素に対しペアが作成されているかを判定する
    {
        RotationSamePoint(data, pointX, pointY, 2, 3);
        return 0;
    }
    else if(section[0][0] == section[1][0]) // 縦
    {
        return 0;
    }
    else
    {
        return section[0][0]; // ペアができていないなら要素を返す
    }
}

void TypePower::SelectSection(Logic::Data data) // 左上を原点として右,下の順に選んでいく関数
{
    std::vector<std::vector<int>> section(2, std::vector<int>(2)); // sectionの大きさは2*2

    for(int i = 0; i < data.size/2; i++)
    {
        //
    }
}

void TypePower::RunTypePower(Logic::Data data)
{
    system("cls");
    MapInit(data);
    MapPrint(data);
}

void TypePower::MyTeamAlgorithm(void)
{
    int size = 8;

    Logic::Data data(size);

    RunTypePower(data);
}