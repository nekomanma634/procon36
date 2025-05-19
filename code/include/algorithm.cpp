#include <IncludeList.hpp>

void ProconFormat::Function::Rotation(Data& data, int x, int y, int size)
{
    int length = 0;

    int temp = data.map[y][x];             // 左上を一時保存 このままでおk

    // data.map[y][x] = data.map[y+1][x];     // 左下に左上の値を移動
    // data.map[y+1][x] = data.map[y+1][x+1]; // 右下に左下の値を移動
    // data.map[y+1][x+1] = data.map[y][x+1]; // 右上に右下の値を移動
    // data.map[y][x+1] = temp;               // 左上に右上の値を移動

    if(size %2 == 0) // 偶数である場合
    {
        length = size*2;
    }
    else // 奇数である場合
    {
        length = size*2-1;
    }

    // ここから下は現在,四つの頂点を90度移動するコード担っている
    for(int i = 0; i < size-1; i++) // 行列の間の数
    {
        data.map[y][x] = data.map[y+size-1][x];
    }

    for(int i = 0; i < size-1; i++) // 行列の間の数
    {
        data.map[y+size-1][x] = data.map[y+size-1][x+size-1];
    }

    for(int i = 0; i < size-1; i++) // 行列の間の数
    {
        data.map[y+size-1][x+size-1] = data.map[y][x+size-1];
    }

    for(int i = 0; i < size-1; i++) // 行列の間の数
    {
        data.map[y][x+size-1] = temp;
    }
}