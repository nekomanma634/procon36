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

struct GAParameters
{
    int populationSize;     // 個体群のサイズ
    int geneMin;            // 遺伝子の最小値
    int geneMax;            // 遺伝子の最大値
    int maxGenerations;     // 最大世代数
    double crossoverRate;   // 交差率 (0.0 <-> 1.0)
    double mutationRate;    // 突然変異率 (0.0 <-> 1.0)

    GAParameters(int PopulationSize, int GeneMin, int GeneMax, int MaxGenerations, double CrossOverRate, double MutationRate) :
    populationSize(PopulationSize),
    geneMin(GeneMin),
    geneMax(GeneMax),
    maxGenerations(MaxGenerations),
    crossoverRate(CrossOverRate),
    mutationRate(MutationRate) {}
};

void MCGA::RunGA(Logic::Data data, MCGA::Individual individual)
{
    MapPrint(data);
    printf("\n\n\ngene print\n\n\n");
    GenePrint(data, individual.genemap);

    individual.CalculateFitness(1500, individual.maxmove); // 実際に動かした手数を入れる
}

void MCGA::MyTeamAlgorithm()
{
    int size = 4;

    Logic::Data data(size);
    MapInit(data);

    GAParameters parameters(50, 0, 2000, 100, 0.8, 0.1);

    MCGA::Individual individual(data, parameters.geneMax); // Logic::Dataと上限手数
    RunGA(data, individual);
}