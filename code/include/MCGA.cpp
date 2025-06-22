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

int MCGA::RotateAxis(Logic::Data data) // 回転軸の総和を出す関数
{
    int totalAxis = 0;

    for(int i = 2; i < data.size; i++)
    {
        totalAxis = totalAxis + std::pow(i, 2);
    }

    return totalAxis;
}

void InitVector(std::vector<int>& rotatePoint) // 回転軸の個数のベクターの作成
{
    for(int i = 0; i < rotatePoint.size(); i++)
    {
        rotatePoint[i] = i; 
    }

    printf("\n\n");
    for(int i = 0; i < rotatePoint.size(); i++)
    {
        printf("%d  ",rotatePoint[i]); 
    }
    printf("\n\n");
}

std::vector<int> MCGA::ConvertVector(Logic::Data data, std::vector<int> rotatePoint, int selectNum)
{
    int rotateSize = 0;
    std::vector<int> result(3); // x y rotate_size
    std::vector<int> totalVPair(data.size-2); // マップにおける存在できる回転の大きさで分けたベクター(例:size4___9,12)

    for(int i = 2; i < data.size; i++)
    {
        totalVPair[data.size-1-i] = std::pow(i, 2);
    }

    for(int i = 0; i < data.size-3; i++)
    {
        totalVPair[i+1] = totalVPair[i] + totalVPair[i+1];
    }

    for(int i = 2; i < data.size; i++)
    {
        if((i-3 > -1)&&(selectNum <= totalVPair[i-2])&&(selectNum > totalVPair[i-3]))
        {
            rotateSize = i;
        }
        else if((selectNum <= totalVPair[i-2])&&(selectNum >= 0))
        {
            rotateSize = i;
            i = data.size;
        }
    }

    printf("\n\ntotalVPair___");
    for(int i = 0; i < data.size-2; i++)
    {
        printf("%d  ",totalVPair[i]); 
    }
    printf("\n\nrotate size__%d\n\n", rotateSize);

    return totalVPair;
}

void MCGA::RunGA(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters parameters)
{
    GeneticAlgorithm(data, population, parameters);
    MapPrint(data);
    printf("\n\n\ngene print\n\n\n");
    GenePrint(data, population[0].genemap);

    std::vector<int> rotatePoint(RotateAxis(data)); // 回転軸の個数のベクター
    InitVector(rotatePoint); // 要素の初期化
    std::random_device rd; // 乱数の作成
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(0, rotatePoint.size()-1); // 範囲の設定
    ConvertVector(data, rotatePoint, 26);
    // Rotation(population[0].genedata, dist(rng), dist(rng), dist(rng));

    printf("test\n\n");
    GenePrint(data, population[0].genemap);
    printf("\nrotation axis total__%d\n", RotateAxis(data));
    printf("\nrotate point vextor size__%d\n", rotatePoint.size()); // ベクターがあっているかの確認

    population[0].CalculateFitness(population[0].movement, parameters.geneMax); // 実際に動かした手数を入れる
}

void MCGA::MyTeamAlgorithm()
{
    int size = 6;
    system("cls");

    Logic::Data data(size);
    MapInit(data);

    GAParameters parameters(10, 0, 30, 10, 0.8, 0.1); // 個体群のサイズ 遺伝子の最小値 遺伝子の最大値 最大世代数 交差率 突然変異率
    std::vector<MCGA::Individual> population; // 個体群の作成 (構造体のベクター)

    RunGA(data, population, parameters);
}