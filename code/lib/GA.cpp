#include <IncludeList.hpp>

void GA::InitPopulation(Logic::Data seedData, std::vector<std::vector<int>> seedInfo, std::vector<GA::Individual>& population, int populationSize)
{
    for(int i = 0; i < populationSize; i++)
    {
        population.push_back(GA::Individual(seedData, seedInfo));
    }
}

double GA::CalculateFitness(Logic::Data data, std::vector<std::vector<int>> gene) // 値が少ない方が好ましい
{
    int pairNum = CountPair(data);
    int pairWeight = 5000;
    double pairSuccessRate = (double)(data.size*data.size/2) / (double)pairNum; // 最大値がペアが作成される最大の個数　ペアができないと1から増えていく

    return pairSuccessRate * pairWeight + gene.size();
}

int GA::SelectParent(std::vector<GA::Individual> population)
{
    std::vector<int> number;
    std::vector<double> fitnessNum;

    for(int i = 0; i < population.size()-1; i++)
    {
        number.push_back(i);
    }

    unsigned seed = std::chrono::steady_clock::now().time_since_epoch().count(); // 乱数の設定と配列の要素をシャッフル
    std::shuffle(number.begin(), number.end(), std::default_random_engine(seed));

    int tournamentSize = std::min(5, static_cast<int>(population.size())); // トーナメントサイズを動的に確保
    
    for(int i = 0; i < tournamentSize; i++)
    {
        fitnessNum.push_back(CalculateFitness(population[number[i]].data, population[number[i]].gene));
    }

    auto maxIt = std::max_element(fitnessNum.begin(), fitnessNum.end());
    int maxIndex = std::distance(fitnessNum.begin(), maxIt);  // maxItを使用

    return number[maxIndex];
}

void GA::RunGA(Logic::Data seedData, std::vector<std::vector<int>> seedInfo)
{
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count(); // 乱数の初期設定
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> actionRand(0.0, 1.0); // 交叉か突然変異か個体をそのまま移行するかの確率(1個体ごとに判定)

    GAparameter parameter(100, 1, 1000, 0.7, 0.1);                              // パラメーターの設定
    std::vector<GA::Individual> population;                                     // 個体の集まりである個体群の型作成
    InitPopulation(seedData, seedInfo, population, parameter.populationSize);   // パラメーターの設定に沿って個体群を形成

    for(int i = 0; i < parameter.maxGenerations; i++)   // メインループ
    {
        std::vector<GA::Individual> nextGeneration; // 新しい個体群を形成

        while(nextGeneration.size() < population.size())
        {
            Individual parent1idx = population[SelectParent(population)];
            Individual parent2idx = population[SelectParent(population)];
            // Individual child1;

            if(actionRand(gen) < parameter.crossoverRate) // 交叉
            {
                //
            }
            else // 交叉しない場合親をそのまま子とする
            {
                //
            }

            if(actionRand(gen) < parameter.mutationRate) // 突然変異(子個体の分すべて)
            {
                //
            }

            // 子を次世代にpush_back
            //             if (nextGeneration.size() < population.size()) {
            //     nextGeneration.push_back(child2);
            // }
        }
    }
}