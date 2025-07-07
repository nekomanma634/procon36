#include <IncludeList.hpp>

void PrintResult(std::vector<std::vector<int>> result, int count)
{
    for(int i = 0; i < count; i++)
    {
        printf("\nY_%d X_%d size_%d\n", result[0][i], result[1][i], result[2][i]);
    }
}

void SetResult(std::vector<std::vector<int>>& result, int x, int y)
{
    for(int i = 0; i < 3; i++)
    {
        // result.push_back(temp);
        // result.emplace_back(y, x, 2);
        result.emplace_back(std::initializer_list<int>{y, x, 2});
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
        for(int j = 0; j < data.size-1; j++) // X
        {
            // y = i * 2　になる

            printf("\n");
            printf("X_%d Y_%d", j, i*2);
            printf("\n");

            if((data.map[i*2][j] == data.map[i*2][j+1])&&(j < data.size-1)) // 横型のペアが出て気いる場合
            {
                printf("\nrepair\n");
                RotationSamePoint(data, j, i*2, 2, 3);
                SetResult(result, j, i*2);
                count += 3;
            }
            else if(data.map[i*2][j] != data.map[i*2+1][j]) // 縦型のペアができていない場合　(隔絶された要素の場合_縦型のペアができていたならばパス)
            {
                //
            }
        }
    }
    PrintResult(result, count);
    printf("\ncount_%d\n",count);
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