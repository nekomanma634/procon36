#include <IncludeList.hpp>

int main()
{
    int timer = clock();

    Algorithm *algorithm = new GraphAlgorithm; // Algorithm型のポインタにTypeAのクラスのオブジェクトを作成し代入している
    algorithm -> MyTeamAlgorithm(); // ->　でポインタがさすオブジェクトのメンバーにアクセス

    printf("Execution Time: %.4lf sec\n\n", 1.0 * (clock() - timer) / CLOCKS_PER_SEC);
    return 0;
}