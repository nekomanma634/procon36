#include <IncludeList.hpp>

void Field::Rotation(Data& data, int x, int y, int size)
{
    std::vector<int> temp(size-1); // 外周を回転させる

    for(int i = 0; i < data.size/2; i++)
    {
        for(int j = 0; j < size-1; j++)
        {
            temp[j] = data.map[y][x+j];

            data.map[y][x+j] = data.map[y+size-1-j][x];

            data.map[y+size-1-j][x] = data.map[y+size-1][x+size-1-j];

            data.map[y+size-1][x+size-1-j] = data.map[y+j][x+size-1];

            data.map[y+j][x+size-1] = temp[j];
        }
        x++; // 原点をずらして考える
        y++;
        size = size-2; // (8 -> 4 -> 2) : (7 -> 5 -> 3)　にするため-
    }
}

void Field::SearchPairCheck(Data& data, std::vector<std::pair<int,int>> index)
{
    printf("\ny: ");
    for(int i = 0; i < data.size*data.size; i++)
    {
        printf("%d  ",data.pair[0][i]);
    }
    printf("\nx: ");
    for(int i = 0; i < data.size*data.size; i++)
    {
        printf("%d  ",data.pair[1][i]);
    }
    printf("\nN: ");
    for(int i = 0; i < data.size*data.size; i++)
    {
        printf("%d  ",data.pair[2][i]);
    }
    printf("\n\nindex: ");
    for(int i = 0; i < data.size*data.size; i++)
    {
        printf("%d  ",index[i].first);
    }
    printf("\nindex i ");
    for(int i = 0; i < data.size*data.size; i++)
    {
        printf("%d  ",index[i].second);
    }
    printf("\n");
}

void Field::SearchPair(Data& data) // 同じ数を配列内で隣(x軸)にしてy軸にy,x,要素 の順にして並べ替える mapを左から右で見て判定 (->) の繰り返し
{
    int Ycoord = 0;
    int Xcoord = 0;

    std::vector<std::pair<int,int>> index(data.size*data.size); // 要素　番地
    std::vector<std::vector<int>> temp(2, std::vector<int>(data.size * data.size));

    for(size_t i = 0; i < data.size; i++)
    {
        for(size_t j = 0; j < data.size; j++)
        {
            data.pair[0][data.size*i+j] = Ycoord; // y
            data.pair[1][data.size*i+j] = Xcoord; // x
            data.pair[2][data.size*i+j] = data.map[i][j];
            index[data.size*i+j] = {data.pair[2][data.size*i+j], data.size*i+j};
            Xcoord++;
        }
        Ycoord++;
        Xcoord = 0;
    }

    std::sort(index.begin(), index.end()); // ソート

    std::vector<std::vector<int>> NewPair(3, std::vector<int>(data.size * data.size));

    for(size_t i = 0; i < data.size * data.size; i++) // index -> NewPair -> data.pair
    {
        NewPair[0][i] = data.pair[0][index[i].second]; // ソート順にy座標を格納  index[i].second は、ソートされた後の i 番目の要素が元のどの位置にあったかを示す
        NewPair[1][i] = data.pair[1][index[i].second]; // ソート順にx座標を格納
        NewPair[2][i] = index[i].first;                 // ソート後のmapの値（要素の値）を格納
    }

    data.pair = NewPair; // 新しいソート済みデータを元の data.pair に代入 (ディープコピーされる)

    Field func;
    func.SearchPairCheck(data,index);
}

void Field::MakePair(Data& data, int element)
{
    int changeX = data.pair[1][element*2]-data.pair[1][element*2+1];
    int changeY = data.pair[0][element*2]-data.pair[0][element*2+1];
    int size = std::sqrt(changeX*changeX)+std::sqrt(changeY*changeY);
    int add = -1; // 隣り合わせになるときの移動経路を調整するための変数,xの値にのみ使用

    if(changeX*-1 < 0)
    {
        add = 1;
    }

    int line[2][3] = { // 単純な変異(そろえる数の位置は含まない)
        {changeX*-1, changeY*-1-1, 0}, // x y 使用できるかできないかのbool値
        {changeX*-1+add, changeY*-1, 0}
    }; // (x-1,y) (x,y-1) の場合を書く(この順になっている)
    
    // lineが正しいかどうかをmap.pairを参照し確認する (data.pair[1][0]-line[0][0] < 0)

    printf("\nsize: %d\n",size);

    if((size > 1)&&(size < data.size)) //sizeが1以下またはsizeが上限なら回転しない 6の場合 2~5
    {
        if(data.pair[0][element*2] == data.pair[0][element*2+1]) // y = y'
        {
            printf("\ny = y'\n");

            if(data.pair[1][element*2] < data.pair[1][element*2+1]) // x < x' (右に移動)
            {
                printf("\nx < x'\n");
                printf("\nrotate, x:%d y:%d size:%d\n", data.pair[1][element*2], data.pair[0][element*2], size);
                Rotation(data, data.pair[1][element*2], data.pair[0][element*2], size);
            }
            else if(data.pair[1][element*2] > data.pair[1][element*2+1]) // x > x' (左に移動_いらない)
            {
                printf("\nx > x'\n");
                printf("\nrotate, x:%d y:%d size:%d\n", data.pair[1][element*2]-(size-1), data.pair[0][element*2]-(size-1), size);
                Rotation(data, data.pair[1][element*2]-(size-1), data.pair[0][element*2]-(size-1), size);
            }
        }
        else if(data.pair[1][element*2] == data.pair[1][element*2+1]) // x = x'
        {
            printf("\nx = x'\n");

            if(data.pair[0][element*2] < data.pair[0][element*2+1]) // y < y' (下に移動)
            {
                printf("\ny < y'\n");
                printf("\nrotate, x:%d y:%d size:%d\n", data.pair[1][element*2]-(size-1), data.pair[0][element*2], size);
                Rotation(data, data.pair[1][element*2]-(size-1), data.pair[0][element*2], size);
            }
            else if(data.pair[0][element*2] > data.pair[0][element*2]) // y > y' (上に移動_いらない)
            {
                printf("\ny > y'\n");
                printf("\nrotate, x:%d y:%d size:%d\n", data.pair[1][element*2], data.pair[0][element*2]-(size-1), size);
                Rotation(data, data.pair[1][element*2], data.pair[0][element*2]-(size-1), size);
            }
        }
        else if(data.pair[1][element*2] > data.pair[1][element*2+1]) // y > y'
        {
            printf("\nx = x'\n");

            if(data.pair[0][element*2] < data.pair[0][element*2+1]) // x < x' (下に移動)
            {
                printf("\nx < x'\n");
                printf("\nrotate, x:%d y:%d size:%d\n", data.pair[1][element*2]-size, data.pair[0][element*2]-size, size);
                Rotation(data, data.pair[1][element*2]-size, data.pair[0][element*2]-size, size);
            }
            else if(data.pair[0][element*2] > data.pair[0][element*2]) // x > x' (上に移動_いらない)
            {
                printf("\nx > x'\n");
                printf("\nrotate, x:%d y:%d size:%d\n", data.pair[1][element*2], data.pair[0][element*2]-(size-1), size);
                Rotation(data, data.pair[1][element*2], data.pair[0][element*2]-(size-1), size);
            }
        }
    }

    MapPrint(data);
}