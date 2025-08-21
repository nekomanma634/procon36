#include <IncludeList.hpp>

std::vector<std::vector<int>> SA::RunSA(Logic::Data maindata, std::vector<std::vector<int>> seedResult)
{
    std::cout << "SA\n\n";
    Logic::Data data = maindata;
    std::vector<std::vector<int>> resultInfo = seedResult;

    BeseResultData(data, seedResult);
    MapPrint(data);

    return resultInfo;
}