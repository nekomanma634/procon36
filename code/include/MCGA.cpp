#include <IncludeList.hpp>

struct Individual // 個体の作成
{
    //
};

void MCGA::MyTeamAlgorithm()
{
    int size = 4;
    Logic::Data data(size);

    MapInit(data);
    MapPrint(data);
}