#include <IncludeList.hpp>

void GA::InitPopulation(Logic::Data seedData, std::vector<std::vector<int>> seedInfo, std::vector<GA::Individual>& population, int populationSize)
{
    population.push_back(GA::Individual(seedData, seedInfo)); // 最初の一つだけseedの情報をそのまま入れておく
    for(int i = 1; i < populationSize; i++)
    {
        GA::Individual pushbackIndi(seedData, seedInfo);

        for(int j = 0; j < seedInfo.size()/2; j++)
        {
            MutationGene(pushbackIndi, seedInfo);   // 突然変異を数回行い近似解を作成する
        }

        population.push_back(pushbackIndi);         // infoの方はseedinfoから少し変更を加えたものも入れるようにする
    }
}

double GA::CalculateFitness(Logic::Data data, std::vector<std::vector<int>> gene) // 値が多い方が好ましい
{
    // int pairNum = CountPair(data);
    // int pairWeight = 50;
    // double pairSuccessRate = (double)(data.size*data.size/2) / (double)pairNum; // 最大値がペアが作成される最大の個数　ペアができないと1から増えていく

    // return (double)pairNum * pairWeight - gene.size(); // ペアの完成を評価し、遺伝子長（手数）をペナルティとする

    const int PAIR_WEIGHT = 50;
    int pairNum = CountPair(data);
    int maxPairs = data.size * data.size / 2;

    // すべてのペアが完成した場合
    if (pairNum == maxPairs && maxPairs > 0) 
    {
        // 全ペア完成という大きな成果を評価し、さらに手数が少ないことを評価する
        // PAIR_WEIGHTの10倍など、通常では到達し得ない高いスコアをベースとする
        double completionBonus = maxPairs * PAIR_WEIGHT * 10;
        return completionBonus - gene.size();
    }
    else
    {
        // 通常時：ペアの数を評価し、手数をペナルティとして引く
        return (double)pairNum * PAIR_WEIGHT - gene.size();
    }
}

int GA::SelectParent(Logic::Data seedData, std::vector<GA::Individual> population)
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
        population[number[i]].data = seedData;                                                              // dataの初期化
        BeseResultData(population[number[i]].data, population[number[i]].gene);                             // 遺伝子に基づいたdataの変更
        fitnessNum.push_back(CalculateFitness(population[number[i]].data, population[number[i]].gene));
        population[number[i]].data = seedData;                                                              // dataの初期化
    }

    auto maxIt = std::max_element(fitnessNum.begin(), fitnessNum.end());
    int maxIndex = std::distance(fitnessNum.begin(), maxIt);  // maxItを使用

    return number[maxIndex];
}

std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>> GA::SmithWaterman(GA::Individual parent1, GA::Individual parent2, int matchScore, int missMatchScore, int gapPenalty)
{
    int matrixI = parent1.gene.size()+1;                 // 一つ大きくとる
    int matrixJ = parent2.gene.size()+1;                 // 一つ大きくとる
    int similarity = 0;                                  // 類似性の記録用の変数
    int maxI = 0, maxJ = 0;                              // 最高スコアの位置を保存しておく変数
    int maxScore = 0;                                    // 最高スコアを保存しておく変数
    std::vector<std::vector<int>> resultElemntParent1;   // 結果1つ目の親の結果を保存する変数
    std::vector<std::vector<int>> resultElemntParent2;   // 結果2つ目の親の結果を保存する変数
    std::vector<std::vector<int>> matrix(matrixI, std::vector<int>(matrixJ, 0)); // 要素0で初期化

    for(int i = 1; i < matrixI; i++) // スコアリングマトリックスの作成
    {
        for(int j = 1; j < matrixJ; j++)
        {
            if((parent1.gene[i-1][0] == parent2.gene[j-1][0])&&(parent1.gene[i-1][1] == parent2.gene[j-1][1])&&(parent1.gene[i-1][2] == parent2.gene[j-1][2])) // 遺伝子が一致するとき
            {
                similarity = matchScore;
            }
            else // 遺伝子が一致しないとき
            {
                similarity = missMatchScore;
            }

            int diagScore = matrix[i-1][j-1] + similarity; // 三つのパスからスコアを計算
            int upScore = matrix[i-1][j] + gapPenalty;
            int leftScore = matrix[i][j-1] + gapPenalty;

            int currentScore = std::max({0, diagScore, upScore, leftScore}); // 現在のセルスコアの決定
            matrix[i][j] = currentScore;

            if(maxScore < currentScore) // 最高スコアを更新
            {
                maxScore = currentScore;
                maxI = i;
                maxJ = j;
            }
        }
    }

    int currentI = maxI;
    int currentJ = maxJ;

    while(matrix[currentI][currentJ] != 0) // トレースバックの開始
    {
        int currentScore = matrix[currentI][currentJ]; // 現在のスコアとパスのチェック        
        int scorediag = matrix[currentI-1][currentJ-1] + (((parent1.gene[currentI-1][0] == parent2.gene[currentJ-1][0])&&(parent1.gene[currentI-1][1] == parent2.gene[currentJ-1][1])&&(parent1.gene[currentI-1][2] == parent2.gene[currentJ-1][2])) ? matchScore : missMatchScore);
        int scoreUpoerien = matrix[currentI-1][currentJ] + gapPenalty;
        int scoreLeft = matrix[currentI][currentJ-1] + gapPenalty;

        if(currentScore == scorediag) // 現在地点から見て左上とスコアが同じだったら
        {
            resultElemntParent1.push_back(parent1.gene[currentI-1]);
            resultElemntParent2.push_back(parent2.gene[currentJ-1]);
            currentI--;
            currentJ--;
        }
        else if(currentScore == scoreUpoerien) // 上の場合
        {
            resultElemntParent1.push_back(parent1.gene[currentI-1]);
            currentI--;
        }
        else //(currentScore == scoreLeft) // 左の場合
        {
            resultElemntParent2.push_back(parent2.gene[currentJ-1]);
            currentJ--;
        }
    }

    std::reverse(resultElemntParent1.begin(), resultElemntParent1.end()); // 配列を正しい順番にする
    std::reverse(resultElemntParent2.begin(), resultElemntParent2.end());

    return {resultElemntParent1, resultElemntParent2};
}

std::pair<GA::Individual, GA::Individual> GA::CrossingGene(Logic::Data seedData, GA::Individual parent1, GA::Individual parent2)
{
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count(); // 乱数の初期設定
    std::mt19937 gen(seed);

    int parent1Point = (parent1.gene.size()-1) / 2; // 一点交叉の交叉点をそれぞれの遺伝子の中点にして範囲外にならない程度にランダムに足し引きする
    int parent2Point = (parent2.gene.size()-1) / 2;
    std::vector<std::vector<int>> childope1; // 子遺伝子の作成用の変数
    std::vector<std::vector<int>> childope2;
    std::uniform_int_distribution calucRandP(0, 1); // 足すか引くかを決定する乱数
    std::uniform_int_distribution parent1RandP(0, parent1Point / 2); // どれだけの範囲で移動させるかの乱数
    std::uniform_int_distribution parent2RandP(0, parent2Point / 2);

    if(calucRandP(gen) == 0) // 足す場合
    {
        parent1Point = parent1Point + parent1RandP(gen);
        parent2Point = parent2Point + parent2RandP(gen);
    }
    else // 引く場合
    {
        parent1Point = parent1Point - parent1RandP(gen);
        parent2Point = parent2Point - parent2RandP(gen);
    }

    for(int i = 0; i < parent1Point; i++) // child2の遺伝子の作成
    {
        childope2.push_back(parent1.gene[i]);
    }
    for(int i = parent1Point; i < parent2.gene.size(); i++)
    {
        childope2.push_back(parent2.gene[i]);
    }

    for(int i = 0; i < parent2Point; i++) // child1の遺伝子の作成
    {
        childope1.push_back(parent2.gene[i]);
    }
    for(int i = parent2Point; i < parent1.gene.size(); i++)
    {
        childope1.push_back(parent1.gene[i]);
    }

    Individual child1(seedData, childope1);
    Individual child2(seedData, childope2);

    return {child1, child2};
}

std::pair<GA::Individual, GA::Individual> GA::SVLC_CrossingGene(Logic::Data seedData, GA::Individual parent1, GA::Individual parent2)
{
    // std::vector<std::vector<int>> similar1;     // parent2に対してparent1が対応している遺伝子を保存する変数
    // std::vector<std::vector<int>> similar2;     // parent1に対してparent2が対応している遺伝子を保存する変数
    // std::vector<std::vector<int>> childope1;    // 子遺伝子の作成用の変数
    // std::vector<std::vector<int>> childope2;
    // std::tie(similar1, similar2) = SmithWaterman(parent1, parent2, 1, -500, -500); // 試しに共通部分を一つだけ見つけて交差する

    // int parent1ElemntIt = parent1.gene.size();
    // int parent2ElemntIt = parent2.gene.size();

    // for(int i = 0; i < parent1.gene.size(); i++) // 共通部が始まる要素番号の取得
    // {
    //     if(parent1.gene[i] == similar1[0]) // 共通部の始まりと一致したら
    //     {
    //         parent1ElemntIt = i;           // forでそのまま使うから-1しなくていい
    //         break;
    //     }
    // }
    // for(int i = 0; i < parent2.gene.size(); i++) // 共通部が始まる要素番号の取得
    // {
    //     if(parent2.gene[i] == similar2[0]) // 共通部の始まりと一致したら
    //     {
    //         parent2ElemntIt = i;           // forでそのまま使うから-1しなくていい
    //         break;
    //     }
    // }

    // if((parent1ElemntIt < parent1.gene.size())&&(parent2ElemntIt < parent2.gene.size())) // 見つかった場合
    // {
    //     for(int i = 0; i < parent2ElemntIt; i++) // child1の遺伝子の作成
    //     {
    //         childope1.push_back(parent2.gene[i]);
    //     }
    //     for(int i = 0; i < similar2.size(); i++)
    //     {
    //         childope1.push_back(similar2[i]);
    //     }
    //     for(int i = parent1ElemntIt+similar1.size(); i < parent1.gene.size(); i++)
    //     {
    //         childope1.push_back(parent1.gene[i]);
    //     }

    //     for(int i = 0; i < parent1ElemntIt; i++) // child2の遺伝子の作成
    //     {
    //         childope2.push_back(parent1.gene[i]);
    //     }
    //     for(int i = 0; i < similar1.size(); i++)
    //     {
    //         childope2.push_back(similar1[i]);
    //     }
    //     for(int i = parent2ElemntIt+similar2.size(); i < parent2.gene.size(); i++)
    //     {
    //         childope2.push_back(parent2.gene[i]);
    //     }
    // }
    // else // 要素番号を見つけられなかった場合
    // {
    //     return CrossingGene(seedData, parent1, parent2); // 見つからなかった場合は単純な一点交叉を行う
    // }

    // Individual child1(seedData, childope1);
    // Individual child2(seedData, childope2);

    // return {child1, child2};
    std::vector<std::vector<int>> similar1;
    std::vector<std::vector<int>> similar2;
    std::vector<std::vector<int>> childope1;
    std::vector<std::vector<int>> childope2;
    
    // SmithWatermanは先行して実行する必要がある
    std::tie(similar1, similar2) = SmithWaterman(parent1, parent2, 1, -500, -500);

    // SmithWatermanの結果が空の場合、共通部分がないため一点交叉にフォールバック
    if (similar1.empty() || similar2.empty())
    {
        return CrossingGene(seedData, parent1, parent2);
    }

    int parent1ElemntIt = parent1.gene.size();
    int parent2ElemntIt = parent2.gene.size();

    // --- スレッドによる並列処理 ---
    
    // 1. 共通部分の開始インデックスを並列で探索
    std::thread t1([&]()
    {
        for(int i = 0; i < parent1.gene.size(); i++)
        {
            if(parent1.gene[i] == similar1[0])
            {
                parent1ElemntIt = i;
                break;
            }
        }
    });

    std::thread t2([&]()
    {
        for(int i = 0; i < parent2.gene.size(); i++)
        {
            if(parent2.gene[i] == similar2[0])
            {
                parent2ElemntIt = i;
                break;
            }
        }
    });

    // 両方の探索スレッドが完了するのを待つ
    t1.join();
    t2.join();

    if ((parent1ElemntIt < parent1.gene.size()) && (parent2ElemntIt < parent2.gene.size())) // 見つかった場合
    {
        // 2. 二つの子の遺伝子生成を並列で実行
        std::thread child_thread1([&]()
        {
            childope1.reserve(parent2.gene.size()); // 事前にメモリ確保
            childope1.insert(childope1.end(), parent2.gene.begin(), parent2.gene.begin() + parent2ElemntIt);
            childope1.insert(childope1.end(), similar2.begin(), similar2.end());
            childope1.insert(childope1.end(), parent1.gene.begin() + parent1ElemntIt + similar1.size(), parent1.gene.end());
        });

        std::thread child_thread2([&]()
        {
            childope2.reserve(parent1.gene.size()); // 事前にメモリ確保
            childope2.insert(childope2.end(), parent1.gene.begin(), parent1.gene.begin() + parent1ElemntIt);
            childope2.insert(childope2.end(), similar1.begin(), similar1.end());
            childope2.insert(childope2.end(), parent2.gene.begin() + parent2ElemntIt + similar2.size(), parent2.gene.end());
        });

        // 両方の子の遺伝子生成スレッドが完了するのを待つ
        child_thread1.join();
        child_thread2.join();
    }
    else // 要素番号を見つけられなかった場合
    {
        return CrossingGene(seedData, parent1, parent2);
    }

    Individual child1(seedData, childope1);
    Individual child2(seedData, childope2);

    return {child1, child2};
}

void GA::MutationGene(GA::Individual& child, std::vector<std::vector<int>> seedInfo) // 突然変異率は動的にする
{
    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count(); // 乱数の初期設定
    std::mt19937 gen(seed);

    std::uniform_int_distribution<int> selectRand(0, 1); // 要素を消すか,要素を置換するかを選択する乱数
    int select = selectRand(gen);

    std::uniform_int_distribution<int> geneSizeRand(0, child.gene.size()-1); // 遺伝子の要素番号をランダムに選択する
    int deleteRand = geneSizeRand(gen);                                      // 削除する遺伝子の要素番号をランダムに選択する

    int axis = RotateAxis(child.data);                          // 回転軸の総和を保存する変数
    std::uniform_int_distribution<int> dataAxisRand(1, axis);   // 回転軸の総和からランダムに回転軸を生成

    int axisOrien = dataAxisRand(gen);                          // 回転軸の総和からランダムに回転軸を生成したものを保存する変数
    int rotateSize = RotateSize(child.data, axis, axisOrien);   // 回転するサイズを保存する変数

    if(rotateSize < 2 || rotateSize >= child.data.size)         // 変なサイズになってたら基本サイズの2で修正
    {
        rotateSize = 2;
    }

    int x = AxisElementX(child.data, axisOrien);
    int y = AxisElementY(child.data, axisOrien);

    if(RotateSizeJudge(child.data, x, y, rotateSize) == 0) //&& select == 0)   // **要素の置換** 本当に回転できるなら要素を追加する
    {
        int changeSizeIndex = geneSizeRand(gen);                            // 要素を一つ消して別の内容の要素を一つ追加する
        std::vector<int> newRow = {x, y, rotateSize};
        child.gene[changeSizeIndex] = newRow;                               // 直接代入して値を変化させる
    }
    // else if(child.gene.size() > seedInfo.size()/5)                          // **要素の削除** 後で専用の関数を作成して遺伝子の長さを動的に操作するようにする
    // {
    //     RemoveMatrixRow(child.gene, deleteRand);
    // }
}

GA::Individual GA::FindBestIndividual(std::vector<GA::Individual> population)
{
    std::pair<int, double> bestIndi = {0, 0.0};

    for(int i = 0; i < population.size(); i++)
    {
        double fitnessIdx = CalculateFitness(population[i].data, population[i].gene);

        if(fitnessIdx > bestIndi.second)
        {
            bestIndi = {i, fitnessIdx};
        }
    }

    Individual result(population[bestIndi.first]);
    result.fitness = CalculateFitness(population[bestIndi.first].data, population[bestIndi.first].gene);
    return result;
}

void GA::RunGA(Logic::Data seedData, std::vector<std::vector<int>> seedInfo)
{
    // auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count(); // 乱数の初期設定
    // std::mt19937 gen(seed);
    // std::uniform_real_distribution<double> actionRand(0.0, 1.0); // 交叉か突然変異か個体をそのまま移行するかの確率(1個体ごとに判定)

    // GAparameter parameter(200, 1, 1000, 0.7, 0.3);           // パラメーターの設定
    // std::vector<GA::Individual> population;                                     // 個体の集まりである個体群の型作成
    // InitPopulation(seedData, seedInfo, population, parameter.populationSize);   // パラメーターの設定に沿って個体群を形成

    // for(int i = 0; i < parameter.maxGenerations; i++)   // メインループ
    // {
    //     std::vector<GA::Individual> nextGeneration;     // 新しい個体群を形成

    //     while(nextGeneration.size() < population.size())
    //     {
    //         Individual parent1idx = population[SelectParent(seedData, population)];   // トーナメント選択で親を決定
    //         Individual parent2idx = population[SelectParent(seedData, population)];
    //         Individual child1 = parent1idx;                                 // 交叉しない場合はそのまま通る感じで(エリート選択)
    //         Individual child2 = parent2idx;

    //         if(actionRand(gen) < parameter.crossoverRate) // 交叉 (交叉しない場合,親で初期化しているのでそのまま通す)
    //         {
    //             std::tie(child1, child2) = SVLC_CrossingGene(seedData, parent1idx, parent2idx);
    //             // std::tie(child1, child2) = CrossingGene(seedData, parent1idx, parent2idx);
    //         }

    //         if(actionRand(gen) < parameter.mutationRate) // 突然変異(子個体の分すべて)
    //         {
    //             std::thread mutationThread(GA::MutationGene, this, std::ref(child1), seedInfo);
    //             std::thread mutationThread2(GA::MutationGene, this, std::ref(child2), seedInfo);

    //             mutationThread.join();
    //             mutationThread2.join();
    //         }

    //         nextGeneration.push_back(child1); // 子を次世代にpush_back
    //         if(nextGeneration.size() < population.size()) // 余裕があるか確認(2つ)
    //         {
    //             nextGeneration.push_back(child2);
    //         }
    //     }

    //     population = nextGeneration; // 個体群の更新

    //     if(i % 10 == 0) // 10世代ごとに内容を表示する
    //     {
    //         Individual bestIndi = FindBestIndividual(population);
    //         bestIndi.data = seedData;
    //         BeseResultData(bestIndi.data, bestIndi.gene);

    //         std::cout
    //         << "\n\n--------------------------------------------------------------------------------\n"
    //         << "Generation:"                << i                        << std::endl
    //         << "seed gene size:"            << seedInfo.size()          << std::endl
    //         << "best gene size:"            << bestIndi.gene.size()     << std::endl
    //         << "\n---best Individual---\n"
    //         << "pair count:"                << CountPair(bestIndi.data) << std::endl
    //         << "fitness:"                   << bestIndi.fitness;
    //         Logic::MapPrint(bestIndi.data);
    //         Logic::PrintResult(bestIndi.gene);
    //         std::cout << "--------------------------------------------------------------------------------\n\n";
            
    //         bestIndi.data = seedData;
    //     }
    // }

    auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> actionRand(0.0, 1.0);

    GAparameter parameter(10, 1, 1000, 0.7, 0.3);
    std::vector<GA::Individual> population;
    InitPopulation(seedData, seedInfo, population, parameter.populationSize);

    // 利用可能なハードウェアのスレッド数を取得（最低1スレッド）
    unsigned int numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) {
        numThreads = 2; // 取得できない場合のデフォルト値
    }

    for (int i = 0; i < parameter.maxGenerations; i++)
    {
        std::vector<GA::Individual> nextGeneration;
        std::mutex mtx; // nextGenerationへの同時書き込みを防ぐためのミューテックス

        // --- スレッドによる並列処理 ---
        std::vector<std::thread> threads;
        for (unsigned int t = 0; t < numThreads; ++t)
        {
            threads.emplace_back([&]() {
                // 各スレッドは、仕事がなくなるまで子を生成し続ける
                while (true)
                {
                    // 親を選択
                    Individual parent1 = population[SelectParent(seedData, population)];
                    Individual parent2 = population[SelectParent(seedData, population)];
                    Individual child1 = parent1;
                    Individual child2 = parent2;

                    // 交叉
                    if (actionRand(gen) < parameter.crossoverRate)
                    {
                        std::tie(child1, child2) = SVLC_CrossingGene(seedData, parent1, parent2);
                    }

                    // 突然変異
                    if (actionRand(gen) < parameter.mutationRate)
                    {
                        MutationGene(child1, seedInfo); // ここでのスレッド化はオーバーヘッドが大きいため、直接呼び出しに変更
                    }
                    if (actionRand(gen) < parameter.mutationRate) // 2つ目の子も独立して突然変異
                    {
                        MutationGene(child2, seedInfo);
                    }

                    // --- クリティカルセクション：共有データへのアクセスを保護 ---
                    std::lock_guard<std::mutex> lock(mtx);
                    if (nextGeneration.size() < population.size())
                    {
                        nextGeneration.push_back(child1);
                    }
                    if (nextGeneration.size() < population.size())
                    {
                        nextGeneration.push_back(child2);
                    }
                    else
                    {
                        break; // 新世代の個体数が目標に達したらループを抜ける
                    }
                }
            });
        }

        // すべてのスレッドが完了するのを待つ
        for (auto& th : threads)
        {
            th.join();
        }
        // --- 並列処理終了 ---

        population = nextGeneration; // 個体群の更新

        if(i % 10 == 0) // 10世代ごとに内容を表示する
        {
            Individual bestIndi = FindBestIndividual(population);
            bestIndi.data = seedData;
            BeseResultData(bestIndi.data, bestIndi.gene);

            std::cout
            << "\n\n--------------------------------------------------------------------------------\n"
            << "Generation:"                << i                        << std::endl
            << "seed gene size:"            << seedInfo.size()          << std::endl
            << "best gene size:"            << bestIndi.gene.size()     << std::endl
            << "\n---best Individual---\n"
            << "pair count:"                << CountPair(bestIndi.data) << std::endl
            << "fitness:"                   << bestIndi.fitness;
            Logic::MapPrint(bestIndi.data);
            Logic::PrintResult(bestIndi.gene);
            std::cout << "--------------------------------------------------------------------------------\n\n";
            
            bestIndi.data = seedData;
        }
    }
}