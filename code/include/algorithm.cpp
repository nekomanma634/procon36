#include <IncludeList.hpp>

void ProconFormat::Function::Rotation(Data& data, int x, int y, int size)
{
    int RoopNumber = 0;

    std::vector<int> temp(size-1); // 外周を回転させる

    if((data.size%2 == 0)&&(data.size > 2)) // 四角形の個数の判定 <- 外周を回転させるため
    {
        RoopNumber = data.size/2;
    }

    for(int i = 0; i < data.size/2; i++)
    {
        for(int j = 0; j < size-1; j++)
        {
            temp[j] = data.map[y][x+j];

            data.map[y][x+j] = data.map[y+size-1-j][x];

            data.map[y+size-1-j][x] = data.map[y+size-1][x+size-1-j];

            data.map[y+size-1][x+size-1-j] = data.map[y+j][x+size-1];

            data.map[y+j][x+size-1] = temp[j];
        }
        x++; // 原点をずらして考える
        y++;
        size = size-2; // (8 -> 4 -> 2) : (7 -> 5 -> 3)　にするため-
    }
}