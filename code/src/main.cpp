#include <IncludeList.hpp>

int main()
{
    SetConsoleOutputCP(CP_UTF8); // コンソール上での文字コードの設定
    int timer = clock();

    Algorithm *algorithm = new SA;   // Algorithm型のポインタに作成したのクラスのオブジェクトを作成し代入している
    algorithm -> MyTeamAlgorithm();         // ->　でポインタがさすオブジェクトのメンバーにアクセス

    printf("Execution Time: %.4lf sec\n\n", 1.0 * (clock() - timer) / CLOCKS_PER_SEC);
    return 0;
}