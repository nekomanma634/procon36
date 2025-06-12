#include <IncludeList.hpp>

void MoveBestPair(Logic::Data data, std::vector<int> donepair, std::vector<int> direction)
{
    int count = 0; // すでにできているペアの数
    std::vector<std::vector<int>> currentmap;
    std::vector<std::vector<int>> conceivable; // 考えられる変更後のマップ

    for(int i = 0; i < data.size*data.size/2; i++)
    {
        (donepair[i] != -1) ? count++ : 0; 
    }

    if(count > 0) // ペアができているならば実行する
    {
        currentmap.assign(data.map.begin(), data.map.end()); // mapの状態を代入

        printf("\n\n");
        for(int i = 0; i < data.size; i++)
        {
            for(int j = 0; j < data.size; j++)
            {
                printf("%d    ",currentmap[i][j]);
            }
            printf("\n\n");
        }

        //
    }
    printf("\n\ncount pair:%d\n\n",count);
}

void GraphAlgorithm::MyTeamAlgorithm(void) // 2nのすべての数字におけるBFS探索を行い結果を照合し効果的な移動をする
{
    int size = 4;
    std::vector<int> donepair(size*size/2); // 既にできているペアの要素
    std::vector<int> direction(size*size/2); // 既にできているペアの向き

    Logic::Data data(size);

    system("cls");
    
    MapInit(data); // 仮マップの作成

    SearchPair(data);

    MapPrint(data);

    PairInfo(data, donepair, direction);

    printf("Check Pair\n");
    for(int i = 0; i < size*size/2; i++)
    {
        printf("%d ",donepair[i]);
    }
    printf("\n");

    printf("direction Pair\n");
    for(int i = 0; i < size*size/2; i++)
    {
        (direction[i] == HEIGHT) ? printf("tate ") : ((direction[i] == WIDTH) ? printf("yoko ") : printf("0 "));
    }
    printf("\n\n\n");

    // ペア移動の考えうるすべてのパターンを選び最適な移動を選ぶ
    MoveBestPair(data, donepair, direction);
}