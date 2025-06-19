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

void MCGA::GeneticAlgorithm(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters parameters)
{
    std::vector<int> rotatePint;
    population.reserve(parameters.populationSize); // 個体群の個数の設定

    for(int i = 0; i < parameters.populationSize; ++i) // 個体群のそれぞれの要素の設定
    {
        population.emplace_back(data, parameters.crossoverRate);
    }
}

void MCGA::RunGA(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters parameters)
{
    GeneticAlgorithm(data, population, parameters);
    MapPrint(data);
    printf("\n\n\ngene print\n\n\n");
    GenePrint(data, population[0].genemap);

    population[0].movement = 15;

    population[0].CalculateFitness(population[0].movement, parameters.geneMax); // 実際に動かした手数を入れる
}

void MCGA::MyTeamAlgorithm()
{
    int size = 4;

    Logic::Data data(size);
    MapInit(data);

    GAParameters parameters(10, 0, 30, 10, 0.8, 0.1); // 個体群のサイズ 遺伝子の最小値 遺伝子の最大値 最大世代数 交差率 突然変異率
    std::vector<MCGA::Individual> population; // 個体群の作成 (構造体のベクター)

    RunGA(data, population, parameters);
}