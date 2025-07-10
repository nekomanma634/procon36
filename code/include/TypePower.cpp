#include <IncludeList.hpp>

void PrintResult(std::vector<std::vector<int>> result, int count)
{
    for(int i = 0; i < count; i++)
    {
        printf("\nX_%d Y_%d size_%d\n", result[1][i], result[0][i], result[2][i]);
    }
}

void SetResult(std::vector<std::vector<int>>& result, int y, int x, int size)
{
    if (result.size() < 3) // 少なくとも3つの内部ベクトルがあることを保証
    {
        result.resize(3);
    }

    result[0].push_back(y);
    result[1].push_back(x);
    result[2].push_back(size);
}

void SetResultTriple(std::vector<std::vector<int>>& result, int y, int x)
{
    if (result.size() < 3) // ベクトルの大きさが3以下であるなら
    {
        result.resize(3); // 少なくとも3つの内部ベクトルがあることを保証
    }

    for(int i = 0; i < 3; i++) // 変数の代入
    {
        result[0].push_back(y);
        result[1].push_back(x);
        result[2].push_back(2);
    }
}

void TypePower::MakePair(Logic::Data& data) // 左上を原点として右,下の順に選んでいく関数
{
    for(int i = 0; i < data.size/2; i++) // 総再起数はペア数になるようにする 縦にそろえていくため
    {
        for(int j = 0; j < data.size; j++) // x軸の大きさ
        {
            SearchPair(data); //要素座標の更新

            int eleY = i*2; // ソートの原点座標のY
            int eleX = j; // ソートの原点座標のX
            int element = data.map[eleY][eleX]; // ソートの原点座標にある要素

            printf("\nY_%d X_%d\n", eleY, eleX);

            if((data.map[eleY][eleX] == data.map[eleY][eleX+1]) && j < data.size-2) // 横にペアができている場合の処理(横がない場所はパスされる)
            {
                //
            }
            else if(data.map[eleY][eleX] != data.map[eleY+1][eleX])
            {
                //
            }
        }
    }
}

void TypePower::RunTypePower(Logic::Data& data)
{
    system("cls");
    MapInit(data);
    MapPrint(data);

    MakePair(data);

    MapPrint(data);
}

void TypePower::MyTeamAlgorithm(void)
{
    int size = 4;

    Logic::Data data(size);

    RunTypePower(data);
}