#include <IncludeList.hpp>

void PrintResult(std::vector<std::vector<int>> result, int count)
{
    for(int i = 0; i < count; i++)
    {
        printf("\nX_%d Y_%d size_%d\n", result[1][i], result[0][i], result[2][i]);
    }
}

void SetResult(std::vector<std::vector<int>>& result, int y, int x, int count)
{
    //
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
    std::vector<std::vector<int>> section(2, std::vector<int>(2)); // sectionの大きさは2*2
    std::vector<std::vector<int>> result; // y x size
    int count = 0;

    SearchPair(data);

    for(int i = 0; i < data.size/2; i++) // Y 作成するペアの個数分のソートなため
    {
        for(int j = 0; j < data.size; j++) // X
        {
            // y = i * 2　になる

            printf("\n");
            printf("X_%d Y_%d", j, i*2);
            printf("\n");

            if((data.map[i*2][j] == data.map[i*2][j+1])&&(j < data.size-1)) // 横型のペアが出て気いる場合
            {
                printf("\nrepair\n");
                RotationSamePoint(data, j, i*2, 2, 3);
                SetResultTriple(result, i*2, j);
                count += 3;
            }
            else if(data.map[i*2][j] != data.map[i*2+1][j]) // 縦型のペアができていない場合　(隔絶された要素の場合_縦型のペアができていたならばパス)
            {
                int element = data.map[i*2][j]; // 要素
                int distanceY = data.pair[0][element*2+1] - data.pair[0][element*2]; // 変位Y data.pair[0][element*2]現在地点の要素(X軸) data.pair[0][element*2]別な場所にある要素
                int distanceX = data.pair[1][element*2+1] - data.pair[1][element*2]; // 変位X
                int mirrorEleY = data.pair[0][element*2+1]; // 別の要素のY
                int mirrorEleX = data.pair[1][element*2+1]; // 別の要素のX

                if(distanceY == 0) // 自要素に対してx軸方向にある場合
                {
                    Rotation(data, mirrorEleX-1, mirrorEleY, 2);
                }

            }
        }
    }
    printf("\ncount_%d\n", count);
    PrintResult(result, count);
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