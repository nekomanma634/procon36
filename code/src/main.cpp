#include <IncludeList.hpp>

int main()
{
    int size = 5;

    Procon::Data data(size);
    Procon::Function Function;

    Function.MapInit(data);
    Function.MapPrint(data);

    Function.Rotation(data, 0, 0, 5); // x,y,sizeを保存する
    Function.MapPrint(data);

    Function.SearchPairInit(data);

    return 0;
}