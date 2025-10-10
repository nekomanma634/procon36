#include <IncludeList.hpp>

int BeamSearch::CalculateFitness(std::vector<std::vector<int>> opsss)
{
    Data temp = BS_Data;
    BeseResultData(temp, opsss);

    int pairNum = CountPair(temp);
    int maxPair = temp.map.size() * temp.map.size() / 2;
    int pairWeight = 50;
    float fitness = 0.0f;

    if(pairNum == maxPair && maxPair > 0)
    {
        fitness = maxPair * pairWeight * 10 - opsss.size();
    }
    else
    {
        fitness = pairNum * pairWeight - opsss.size();
    }

    return fitness;
}

std::vector<int> BeamSearch::Selectops()
{
    std::random_device rd;
    std::mt19937 gen(rd());

    int Axis = RotateAxis(BS_Data);

    std::vector<int> numbers(Axis);
    std::iota(numbers.begin(), numbers.end(), 1);
    std::shuffle(numbers.begin(), numbers.end(), gen);
    std::uniform_int_distribution<> distrib(1, Axis);

    int randAxisPoint = distrib(gen);
    int n = RotateSize(BS_Data, 0, randAxisPoint);
    int x = AxisElementX(BS_Data, randAxisPoint);
    int y = AxisElementY(BS_Data, randAxisPoint);

    return {x, y, n};

}

std::vector<std::vector<int>> BeamSearch::RunBS()
{
    int candidatesNum = 10;                     // 錯綜する候補数
    std::vector<std::vector<int>> hypothesis;   // 候補を保存しておく二次元配列(opsと合わせてから評価する)
    // std::vector<std::pair<float, int>> fitness;
    std::pair<std::vector<float>, std::vector<int>> fitness;
    std::vector<std::vector<int>> temp = ops;   // opsと合わせて評価するための配列
    
    Data tempdata = BS_Data;
    int idx = 0;

    while(CountPair(tempdata) != (tempdata.map.size() * tempdata.map.size() / 2))
    {
        tempdata = BS_Data;

        for(int i = 0; i < candidatesNum; i++)
        {
            hypothesis.push_back(Selectops());
        }

        for(int i = 0; i < candidatesNum; i++)
        {
            temp.push_back(hypothesis[i]);
            fitness.first.push_back(CalculateFitness(temp));
            fitness.second.push_back(i);

            temp = ops;
        }

        std::sort(fitness.first.begin(), fitness.first.end(), std::greater<float>());
        ops.push_back(hypothesis[fitness.second[0]]);

        BeseResultData(tempdata, ops);

        idx++;
        if(idx % 1000 == 0)
        {
            std::cout << "\ncout:" << idx << "\n";
            for(int i = 0; i < ops.size(); i++)
            {
                std::cout << "\n" << ops[i][0] << ops[i][1] << ops[i][2];
            }
            std::cout << "\n";
        }
    }
}