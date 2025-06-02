#include <IncludeList.hpp>

int main()
{
    system("cls");
    int size = 8;
    int element = 0;

    Field::Data data(size);
    Field Function;

    Function.MapInit(data);
    Function.MapPrint(data);

    Function.SearchPair(data);

    std::cin >> element;

    Function.MakePair(data,element);

    return 0;
}