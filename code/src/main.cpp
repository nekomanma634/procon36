#include <IncludeList.hpp>

int main()
{
    int ti = clock();

    Algorithm *m = new TypeA;
    m -> MyTeamAlgorithm();

    printf("Execution Time: %.4lf sec\n\n", 1.0 * (clock() - ti) / CLOCKS_PER_SEC);
    return 0;
}