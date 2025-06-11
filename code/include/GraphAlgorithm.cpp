#include <IncludeList.hpp>

void GraphAlgorithm::MyTeamAlgorithm(void) // 2nのすべての数字におけるBFS探索を行い結果を照合し効果的な移動をする
{
    int size = 4;
    int passelemnt[size*size/2];

    Logic::Data data(size);

    system("cls");
    
    MapInit(data); // 仮マップの作成

    SearchPair(data);

    MapPrint(data);

    for(int i = 0; i < size*size/2; i++)
    {
        passelemnt[i] = (CheckPair(data, i) == 1) ? i : -1; // ペアができている要素を配列に入れる　できてなければ-1を入れる
    }

    for(int i = 0; i < size*size/2; i++)
    {
        printf("%d ",passelemnt[i]);
    }
    printf("\n");
}