#include <IncludeList.hpp>

int main()
{
    system("cls");
    int size = 7;
    int element = 0;

    Field::Data data(size);
    Field Function;

    Function.MapInit(data);
    data.map = {
        {10,10,10,10,10,10,10},
        {10,10,10,10,10,10,10},
        {10,10,10,10,10,10,10},
        {10,10,10,10,10,10,10},
        {10,10,10,10,10,10,10},
        {10,10,10,0,10,0,10},
        {10,10,10,10,10,10,10},
    };
    Function.MapPrint(data);

    // Function.Rotation(data, 0, 0, 4); // x,y,sizeを保存する
    // Function.MapPrint(data);

    Function.SearchPair(data);

    std::cin >> element;

    Function.MakePair(data,element);

    return 0;
}