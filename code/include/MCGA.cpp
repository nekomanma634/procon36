#include <IncludeList.hpp>

void GenePrint(Logic::Data data, std::vector<std::vector<int>> genemap)
{
    for(int i = 0; i < data.size; i++)
    {
        for(int j = 0; j < data.size; j++)
        {
            printf("%d    ", genemap[i][j]);
        }
        printf("\n\n");
    }
    printf("\n\n\n");
}

void MCGA::MyTeamAlgorithm()
{
    int size = 4;

    Logic::Data data(size);
    MapInit(data);

    MCGA::Individual individual(data, 3000); // Logic::Dataと上限手数

    MapPrint(data);
    printf("\n\n\ngene print\n\n\n");
    GenePrint(data, individual.genemap);

    individual.CalculateFitness(1500); // 実際に動かした手数を入れる
}