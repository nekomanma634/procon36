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

    for(int i = 0; i < gaParameters.populationSize; i++) // すべての個体のfitnessの値をベクターに代入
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

void MCGA::ReloadGneMap(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters Parameters)
{
    for(int i = 0; i < Parameters.populationSize; i++)
    {
        population[i].genedata = data;
    }
}

void MCGA::MutationGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters)
{
    std::vector<int> result(3);
    std::random_device rd; // 乱数の作成
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(1, 100); // 範囲の設定
    std::uniform_int_distribution<int> ElementDist(0, gaParameters.populationSize-1);
    std::vector<int> rotatePoint(RotateAxis(data)); // 回転軸の個数のベクター
    InitVector(rotatePoint); // 要素の初期化
    std::uniform_int_distribution<int> disthoge(0, rotatePoint.size()-1); // 範囲の設定

    int element = ElementDist(rng);

    if(gaParameters.mutationRate*100 >= dist(rng)) // 突然変異する処理
    {
        printf("\n\n-----mutation-----\n\n");
        // for(int i = 0; i < gaParameters.geneMax; i++)
        // {
        //     population[element].gene[0][i]; // x
        //     population[element].gene[1][i]; // y
        //     population[element].gene[2][i]; // size
        // }

        for(int i = 0; i < gaParameters.geneMax; i++)
        {
            result = ConvertVector(data, rotatePoint, disthoge(rng));
            population[element].gene[0][i] = result[0]; // y
            population[element].gene[1][i] = result[1]; // x
            population[element].gene[2][i] = result[2]; // size
            Rotation(population[element].genedata, population[element].gene[0][i], population[element].gene[1][i], population[element].gene[2][i]);
        }
    }
}

void MCGA::CrossingGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters, std::vector<int> selectPopu)
{
    std::random_device rd; // 乱数の作成
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(1, 1000); // 範囲の設定
    std::vector<std::vector<int>> tempGeneA(3, std::vector<int>(gaParameters.geneMax)); // 交差率の高い遺伝子を保存するベクター
    std::vector<std::vector<int>> tempGeneB(3, std::vector<int>(gaParameters.geneMax)); // 交差率が比較的低い遺伝子を保存するベクター
    MapPrint(population[0].genedata);
    // PrintInitGene(population[0].gene, gaParameters.geneMax);
    // PrintInitGene(population[9].gene, gaParameters.geneMax);
    ReloadGneMap(data, population, gaParameters);
    // GenePrint(population[0].genedata, population[0].genemap);

    double crossingRaite = (population[selectPopu[0]].fitness - population[selectPopu[1]].fitness) * 2 + 0.5;
    int judgeRand = crossingRaite * 1000;

    for(int j = 0; j < gaParameters.geneMax; j++)
    {
        tempGeneA[0][j] = population[selectPopu[0]].gene[0][j]; // x
        tempGeneA[1][j] = population[selectPopu[0]].gene[1][j]; // y
        tempGeneA[2][j] = population[selectPopu[0]].gene[2][j]; // size

        tempGeneB[0][j] = population[selectPopu[1]].gene[0][j]; // x
        tempGeneB[1][j] = population[selectPopu[1]].gene[1][j]; // y
        tempGeneB[2][j] = population[selectPopu[1]].gene[2][j]; // size
    }

    // PrintInitGene(tempGeneA, gaParameters.geneMax);
    // PrintInitGene(tempGeneB, gaParameters.geneMax);

    printf("\ncrossing raite__%f\n", crossingRaite);
    printf("\ncrossing raite__%d\n", judgeRand);

    for(int i = 1; i < gaParameters.populationSize; i++) // 厳密には交叉の処理になっていない.親同士の遺伝子の交換ではないから.
    {
        for(int j = 0; j < gaParameters.geneMax; j++)
        {
            if(judgeRand >= dist(rng)) // 確率をもとにランダムに生成された数字を判別 高い方の交叉率の処理
            {
                population[i].gene[0][j] = tempGeneA[0][j]; // y
                population[i].gene[1][j] = tempGeneA[1][j]; // x
                population[i].gene[2][j] = tempGeneA[2][j]; // size
            }
            else // 交差率の低い方の場合
            {
                population[i].gene[0][j] = tempGeneB[0][j]; // y
                population[i].gene[1][j] = tempGeneB[1][j]; // x
                population[i].gene[2][j] = tempGeneB[2][j]; // size
            }
        }
    }

    for(int i = 0; i < gaParameters.geneMax; i++) // エリート遺伝子の引継ぎ
    {
        population[0].gene[0][i] = tempGeneA[0][i]; // y
        population[0].gene[1][i] = tempGeneA[1][i]; // x
        population[0].gene[2][i] = tempGeneA[2][i]; // size
    }

    MutationGene(data, population, gaParameters);

    for(int i = 0; i < gaParameters.populationSize; i++) // すべての個体の遺伝子を変更する
    {
        for(int j = 0; j < gaParameters.geneMax; j++)
        {
            Rotation(population[i].genedata, population[i].gene[0][j], population[i].gene[1][j], population[i].gene[2][j]);
        }
    }

    for(int i = 0; i < gaParameters.populationSize; i++)
    {
        population[i].CalculateFitness(gaParameters.geneMax,gaParameters.geneMax);
    }
}

void MCGA::RunGA(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters parameters)
{
    InitPopulation(data, population, parameters); // 個体の初期化
    InitGene(data, population, parameters); // 初期遺伝子の作成

    for(int i = 0; i < parameters.maxGenerations; i++)
    {
        CrossingGene(data, population, parameters, SelectionGene(data, population, parameters)); // 親遺伝子の選択をして交叉し遺伝子に値を代入する

        // for(int i = 0; i < parameters.populationSize; i++)
        // {
        //     PrintInitGene(population[i].gene, parameters.geneMax);
        // }

        // for(int i = 0; i < parameters.populationSize; i++)
        // {
        //     printf("\nfitness_%f\n", population[i].fitness);
        // }

        // for(int i = 0; i < parameters.populationSize; i++)
        // {
        //     GenePrint(data, population[i].genemap);
        // }
    }
}

void MCGA::MyTeamAlgorithm()
{
    int size = 6;
    system("cls");

    Logic::Data data(size);
    MapInit(data);
    MapPrint(data);

    GAParameters parameters(1000, 0, 30, 20, 0.8, 0.7); // 個体群のサイズ(個体の数) 遺伝子の最小値 遺伝子の最大値 最大世代数 交差率 突然変異率
    std::vector<MCGA::Individual> population; // 個体群の作成 (構造体のベクター)

    RunGA(data, population, parameters);
}