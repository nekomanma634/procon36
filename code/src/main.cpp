#include <IncludeList.hpp>

int main()
{
    int size = 5;

    ProconFormat::Data data(size);
    ProconFormat::Function Function;

    Function.MapInit(data);
    Function.MapPrint(data);

    Function.Rotation(data, 0, 0, 5);
    Function.MapPrint(data);

    return 0;
}