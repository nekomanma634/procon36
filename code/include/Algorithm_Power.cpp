#include <IncludeList.hpp>

void TypePower::MyTeamAlgorithm(void)
{
    system("cls");
    int size = 4;
    int element, x, y, xo, yo = 0;
    std::vector<int> Result(4);

    Logic::Data data(size); //データを保存する構造体
    Logic Function; // logicのobjectを作成

    Function.MapInit(data); // メンバーを使用
    Function.SearchPair(data);

    Function.MapPrint(data);

    for(int i = 0; i < size/2; i++)
    {
        for(int j = 0; j < size; j++)
        {
            element = data.map[i*2][(size-1)-j]; // 要素の取得(右から見る)

            if((data.pair[0][element*2] == i*2)&&(data.pair[1][element*2] == (size-1)-j)) // xとy座標が同じかどうか確かめる
            {
                y = data.pair[0][element*2+1]; // 移動させる数字のx,y
                x = data.pair[1][element*2+1];
                yo = data.pair[0][element*2]; // 基準の数字のx,y
                xo = data.pair[1][element*2];

                printf("\nelement:%d, x:%d, y:%d\n", element, x, y);

                if(x != xo) // x軸方向がずれているなら
                {
                    printf("\nabs:%d\n", xo-x); // +だと右に修正,-だと左に修正
                }
            }
        }
    }

    Function.MapPrint(data);
}