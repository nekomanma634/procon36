#include <IncludeList.hpp>

GPU::GPU(Logic::Data data)
{
    flatMap = FlattingMap(data.map);
}

std::vector<int> GPU::FlattingMap(std::vector<std::vector<int>> map)
{
    std::vector<int> resultMap;
    resultMap.reserve(map.size() * map.size());

    for(int i = 0; i < map.size(); i++)
    {
        for(int j = 0; j < map.size(); j++)
        {
            resultMap.push_back(map[i][j]);
        }
    }

    return resultMap;
}