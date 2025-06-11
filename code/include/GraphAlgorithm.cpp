#include <IncludeList.hpp>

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
}