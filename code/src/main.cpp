#include <IncludeList.hpp>

int main()
{
    int size = 2000;

    Procon::Data data(size);
    Procon::Function Function;

    Function.MapInit(data);
    // Function.MapPrint(data);

    Function.Rotation(data, 0, 0, 4); // x,y,sizeを保存する
    // Function.MapPrint(data);

    Function.SearchPair(data);

    return 0;
}