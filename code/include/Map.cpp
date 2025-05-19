#include <IncludeList.hpp>

void ProconFormat::Function::MapInit(Data& data)
{
    std::vector<int> random;
    int n = 0;

    if(data.size %2 != 0)
    {
        n = 1;
    }

    for(int i = 0; i < data.size*data.size/2+n; i++)
    {
        random.push_back(i); // numbersに要素iを追加
        random.push_back(i);
    }

    std::random_device rd; //乱数生成器
    std::mt19937 gen(rd());

    std::shuffle(random.begin(), random.end(), gen); // シャッフルtime

    for(int i = 0; i < data.size; i++)
    {
        for(int j = 0; j < data.size; j++)
        {
            data.map[i][j] = random[i*data.size+j];
        }
    }
}

void ProconFormat::Function::MapPrint(Data& data)
{
    // system("cls");
    printf("\n\n");

    for(int i = 0; i < data.size; i++)
    {
        for(int j = 0; j < data.size; j++)
        {
            printf("%d    ",data.map[i][j]);
        }
        printf("\n\n");
    }
}