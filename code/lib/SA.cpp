#include <IncludeList.hpp>

void SA::MyTeamAlgorithm(void)
{
    system("cls");
    std::cout << "SA Algorithm" << std::endl;

    std::vector<std::vector<int>> resultInfo; // x y sizeの順
    Data data = ReadProblem(); // 問題の読み込み
    
    MapPrint(data);

    // std::cout << "総和:" << RotateAxis(data) << std::endl << "回転する範囲:" << RotateSize(data, RotateAxis(data), 13) << std::endl;
    // ResultDataPushBack(resultInfo, {2,1,1});
    // PrintResult(resultInfo);
}