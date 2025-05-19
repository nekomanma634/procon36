#include <IncludeList.hpp>

int main()
{
    int size = 4;
    ProconFormat::Data data(size);
    ProconFormat::Function Function;

    Function.MapInit(data);
    Function.MapPrint(data);

    Function.Rotation(data, 0, 0, 2);
    Function.MapPrint(data);

    return 0;
}