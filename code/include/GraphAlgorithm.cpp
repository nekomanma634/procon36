#include <IncludeList.hpp>

bool CheckPair(Logic::Data data, int element); // ペアかどうかを判定する

void GraphAlgorithm::MyTeamAlgorithm(void) // 2nのすべての数字におけるBFS探索を行い結果を照合し効果的な移動をする
{
    int size = 4;
    int passelemnt[size*2];

    Logic::Data data(size);

    system("cls");
    
    MapInit(data); // 仮マップの作成

    SearchPair(data);

    MapPrint(data);

    for(int i = 0; i < size*2; i++)
    {
        passelemnt[i] = (CheckPair(data, i) == 1) ? i : -1; // ペアができている要素を配列に入れる　できてなければ-1を入れる
    }

    for(int i = 0; i < size*2; i++)
    {
        printf("%d ",passelemnt[i]);
    }    
    printf("\n");
}

bool CheckPair(Logic::Data data, int element)
{
    if((data.pair[0][element*2]+1 == data.pair[0][element*2+1])&&(data.pair[1][element*2] == data.pair[1][element*2+1])) // y+1 == y' (上下でペア)
    {
        return true;
    }
    else if(data.pair[0][element*2]-1 == data.pair[0][element*2+1]&&(data.pair[1][element*2] == data.pair[1][element*2+1])) // y-1 == y' (上下でペア)
    {
        return true;
    }
    else if(data.pair[1][element*2]+1 == data.pair[1][element*2+1]&&(data.pair[0][element*2] == data.pair[0][element*2+1])) // x+1 == x' (左右でペア)
    {
        return true;
    }
    else if(data.pair[1][element*2]-1 == data.pair[1][element*2+1]&&(data.pair[0][element*2] == data.pair[0][element*2+1])) // x-1 == x' (左右でペア)
    {
        return true;
    }
    else
    {
        return false;
    }
}