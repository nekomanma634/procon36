#include <IncludeList.hpp>

void GenePrint(Logic::Data data, std::vector<std::vector<int>> genemap)
{
    for(int i = 0; i < data.size; i++)
    {
        for(int j = 0; j < data.size; j++)
        {
            printf("%d    ", data.map[i][j]);
        }
        printf("\n\n");
    }
    printf("\n\n\n");
}

void MCGA::InitPopulation(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters parameters) // parametersをもとに個体の設定 (population <= 一個体)
{
    population.reserve(parameters.populationSize); // 個体群の個数の設定

    for(int i = 0; i < parameters.populationSize; ++i) // 個体群のそれぞれの要素の設定
    {
        population.emplace_back(data, parameters.geneMax); // crossoverRateが入っていたが修正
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
}

std::vector<int> MCGA::ConvertVector(Logic::Data data, std::vector<int> rotatePoint, int selectNum)
{
    int rotateSize = 0;
    bool end = false;
    std::vector<int> result(3); // y x rotate_size
    std::vector<int> totalVPair(data.size-2); // マップにおける存在できる回転の大きさで分けたベクター(例:size4___9,12)

    for(int i = 2; i < data.size; i++)
    {
        totalVPair[data.size-1-i] = std::pow(i, 2);
    }

    for(int i = 0; i < data.size-3; i++)
    {
        totalVPair[i+1] = totalVPair[i] + totalVPair[i+1];
    }

    for(int i = 1; i < data.size; i++)
    {
        if(totalVPair[i-1] >= selectNum)
        {
            if(end == false)
            {
                rotateSize = i+1;
                end = true;
            }
        }
    }

    if(rotateSize > 2)
    {
        int rotateAxissize = data.size-rotateSize+1;
        int rotateAxissizeX = (selectNum-totalVPair[rotateSize-3]) % rotateAxissize; // data.size-rotateSize+1 <- 対応した回転軸の求める式
        int rotateAxissizeY = ((selectNum-totalVPair[rotateSize-3]) - rotateAxissizeX) / rotateAxissize;

        (rotateAxissizeY == rotateAxissize) ? 0 : result[0] = rotateAxissizeY;
        (rotateAxissizeY == rotateAxissize) ? result[2] = rotateSize+1 : result[2] = rotateSize;
        result[1] = rotateAxissizeX;
    }
    else if(rotateSize == 2)
    {
        (((selectNum-selectNum % (data.size-1)) / (data.size-1)) == data.size-1) ? 0 : result[0] = ((selectNum-selectNum % (data.size-1)) / (data.size-1));
        (((selectNum-selectNum % (data.size-1)) / (data.size-1)) == data.size-1) ? result[2] = rotateSize+1 : result[2] = rotateSize;
        result[1] = selectNum % (data.size-1);
    }

    // printf("\nslectnum_%d\n", selectNum);
    return result;
}

void MCGA::InitGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters)
{
    std::vector<int> result(3);
    std::vector<int> rotatePoint(RotateAxis(data)); // 回転軸の個数のベクター
    InitVector(rotatePoint); // 要素の初期化
    std::random_device rd; // 乱数の作成
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(0, rotatePoint.size()-1); // 範囲の設定

    // for(int i = 0; i < gaParameters.geneMax; i++)
    // {
    //     result = ConvertVector(data, rotatePoint, dist(rng));
    //     population[0].gene[0][i] = result[0]; // x,y,size
    //     population[0].gene[1][i] = result[1];
    //     population[0].gene[2][i] = result[2];
    // }

    for(int j = 0; j < gaParameters.populationSize; j++)
    {
        for(int i = 0; i < gaParameters.geneMax; i++)
        {
            result = ConvertVector(data, rotatePoint, dist(rng));
            population[j].gene[0][i] = result[0]; // y
            population[j].gene[1][i] = result[1]; // x
            population[j].gene[2][i] = result[2]; // size
        }
    }

    for(int j = 0; j < gaParameters.populationSize; j++)
    {
        for(int i = 0; i < gaParameters.geneMax; i++)
        {
            Rotation(population[j].genedata, population[j].gene[0][i], population[j].gene[1][i], population[j].gene[2][i]);
        }
    }

    for(int i = 0; i < gaParameters.populationSize; i++)
    {
        population[i].CalculateFitness(gaParameters.geneMax,gaParameters.geneMax);
    }
}

void PrintInitGene(std::vector<std::vector<int>> initgene, int max)
{
    for(int i = 0; i < max; i++)
    {
        printf("%d %d %d",initgene[0][i],initgene[1][i],initgene[2][i]);
        printf("\n");
    }
    printf("\n\n");
}

std::vector<int> MCGA::SelectionGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters)
{
    std::vector<int> result(2); // 親個体の数
    std::vector<std::pair<double, int>> fitnessPair(gaParameters.populationSize);

    for(int i = 0; i < gaParameters.populationSize; i++)
    {
        fitnessPair[i] = {population[i].fitness, i};
    }

    std::sort(fitnessPair.begin(), fitnessPair.end());
    std::reverse(fitnessPair.begin(), fitnessPair.end());

    result = {fitnessPair[0].second, fitnessPair[1].second}; // 親個体の要素数を代入

    printf("\nselect gene_%f, elemnt_%d\n",fitnessPair[0].first,result[0]);
    printf("\nselect gene_%f, elemnt_%d\n",fitnessPair[1].first,result[1]);

    return result;
}

void MCGA::CrossingGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters, std::vector<int> selectPopu)
{
    std::random_device rd; // 乱数の作成
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(1, 1000); // 範囲の設定
    std::vector<std::vector<int>> tempGene(3, std::vector<int>(gaParameters.geneMax));

    double crossingRaite = (population[selectPopu[0]].fitness - population[selectPopu[1]].fitness) * 2 + 0.5;
    int judgeRand = crossingRaite * 1000;

    for(int i = 0; i < 2; i++) // 保存しておく親遺伝子の数が2個だから
    {
        for(int j = 0; j < gaParameters.geneMax; j++)
        {
            tempGene[0][j] = population[selectPopu[0]].gene[0][j]; // x
            tempGene[1][j] = population[selectPopu[0]].gene[1][j]; // y
            tempGene[2][j] = population[selectPopu[0]].gene[2][j]; // size
        }
    }

    printf("\ncrossing raite__%f\n", crossingRaite);
    printf("\ncrossing raite__%d\n", judgeRand);

    for(int i = 0; i < gaParameters.populationSize; i++) // すべての個体の遺伝子を変更する
    {
        for(int j = 0; j < gaParameters.maxGenerations; j++)
        {
            if(judgeRand >= dist(rng)) // 高い方の交叉率の処理
            {
                //
            }
            else
            {
                //
            }
        }
    }
}

void MCGA::RunGA(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters parameters)
{
    InitPopulation(data, population, parameters);
    // MapPrint(data);
    // printf("\n\n\ngene print\n\n\n");
    // GenePrint(data, population[0].genemap);

    InitGene(data, population, parameters);

    // for(int i = 0; i < parameters.populationSize; i++)
    // {
        // PrintInitGene(population[i].gene, parameters.geneMax);
    //     GenePrint(data, population[i].genemap);
    // }

    // SelectionGene(data, population, parameters);
    CrossingGene(data, population, parameters, SelectionGene(data, population, parameters));

    // GenePrint(data, population[0].genemap);
    printf("\nrotation axis total__%d\n", RotateAxis(data));

    // printf("\nfitness_%f\n", population[0].fitness);
    // for(int i = 0; i < parameters.populationSize; i++)
    // {
    //     printf("\nfitness_%f\n", population[i].fitness);
    // }
}

void MCGA::MyTeamAlgorithm()
{
    int size = 4;
    system("cls");

    Logic::Data data(size);
    MapInit(data);

    GAParameters parameters(10, 0, 30, 10, 0.8, 0.1); // 個体群のサイズ(個体の数) 遺伝子の最小値 遺伝子の最大値 最大世代数 交差率 突然変異率
    std::vector<MCGA::Individual> population; // 個体群の作成 (構造体のベクター)

    RunGA(data, population, parameters);
}