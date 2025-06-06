#include <IncludeList.hpp>

void Algorithm::RunAlgorithm(void)
{
    MyTeamAlgorithm();
}

void TypeA::MyTeamAlgorithm(void)
{
    system("cls");
    int size = 8;
    int element = 0;

    Logic::Data data(size);
    Logic Function;

    Function.MapInit(data);
    Function.MapPrint(data);

    Function.SearchPair(data);

    std::cin >> element;

    Function.MakePair(data,element);
}

void TypeB::MyTeamAlgorithm(void)
{
    printf("hello world");
}