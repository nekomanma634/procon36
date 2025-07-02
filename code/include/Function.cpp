#include <IncludeList.hpp>

void Logic::Rotation(Data& data, int x, int y, int size)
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

void Logic::RotationSamePoint(Data& data, int x, int y, int size, int trynum)
{
    for(int i = 0; i < trynum; i++)
    {
        Rotation(data, x, y, size);
    }
}

void Logic::SearchPairCheck(Data& data, std::vector<std::pair<int,int>> index)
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
    printf("\n");
}

void Logic::SearchPair(Data& data) // 同じ数を配列内で隣(x軸)にしてy軸にy,x,要素 の順にして並べ替える mapを左から右で見て判定 (->) の繰り返し
{
    int Ycoord = 0;
    int Xcoord = 0;

    std::vector<std::pair<int,int>> index(data.size*data.size); // 要素　番地
    std::vector<std::vector<int>> temp(2, std::vector<int>(data.size * data.size));

    for(int i = 0; i < data.size; i++)
    {
        for(int j = 0; j < data.size; j++)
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

    for(int i = 0; i < data.size * data.size; i++) // index -> NewPair -> data.pair
    {
        NewPair[0][i] = data.pair[0][index[i].second]; // ソート順にy座標を格納  index[i].second は、ソートされた後の i 番目の要素が元のどの位置にあったかを示す
        NewPair[1][i] = data.pair[1][index[i].second]; // ソート順にx座標を格納
        NewPair[2][i] = index[i].first;                // ソート後のmapの値（要素の値）を格納
    }

    data.pair = NewPair; // 新しいソート済みデータを元の data.pair に代入 (ディープコピーされる)
    // SearchPairCheck(data, index);
}

int Logic::PairSizeJudge(Data& data, int x, int y, int size)
{
    if((x+size > data.size)||(x < 0))
    {
        return -1;
    }
    else if((y+size > data.size)||(y < 0))
    {
        return -1;
    }

    return 0;
}

int Logic::CheckPair(Logic::Data data, int element)
{
    if((data.pair[0][element*2]+1 == data.pair[0][element*2+1])&&(data.pair[1][element*2] == data.pair[1][element*2+1])) // y+1 == y' (上下でペア)
    {
        return HEIGHT;
    }
    else if(data.pair[0][element*2]-1 == data.pair[0][element*2+1]&&(data.pair[1][element*2] == data.pair[1][element*2+1])) // y-1 == y' (上下でペア)
    {
        return HEIGHT;
    }
    else if(data.pair[1][element*2]+1 == data.pair[1][element*2+1]&&(data.pair[0][element*2] == data.pair[0][element*2+1])) // x+1 == x' (左右でペア)
    {
        return WIDTH;
    }
    else if(data.pair[1][element*2]-1 == data.pair[1][element*2+1]&&(data.pair[0][element*2] == data.pair[0][element*2+1])) // x-1 == x' (左右でペア)
    {
        return WIDTH;
    }
    else
    {
        return 0;
    }
}

void Logic::PairInfo(Data data ,std::vector<int> &donepair, std::vector<int> &direction)
{
    for(int i = 0; i < data.size*data.size/2; i++)
    {
        donepair[i] = (CheckPair(data, i) != false) ? i : -1; // ペアができている要素を配列に入れる　できてなければ-1を入れる
        direction[i] = CheckPair(data, i);
    }

    auto PartitionPoint = std::stable_partition(donepair.begin(), donepair.end(), [&](int n){return n != -1;}); // 数字が入っていればいらない数を左に寄せる
    auto PartitionPointD = std::stable_partition(direction.begin(), direction.end(), [&](int n){return n != 0;}); // 数字が入っていればいらない数を左に寄せる
}

void Logic::MakePair(Data& data, int element)
{
    int changeX = data.pair[1][element*2]-data.pair[1][element*2+1]; // x-x'
    int changeY = data.pair[0][element*2]-data.pair[0][element*2+1]; // y-y'
    int size = abs(changeX)+abs(changeY);
    int line[1][2] = {changeX*-1, changeY*-1-1}; // 単純な変異(そろえる数の位置は含まない) x y

    if((size > 1)&&(size < data.size)) //sizeが1以下,sizeが上限なら回転しない 6の場合 2~5
    {
        if(data.pair[0][element*2] == data.pair[0][element*2+1]) // y = y'
        {
            if(data.pair[1][element*2] < data.pair[1][element*2+1]) // x < x' (右に移動)
            {
                if(PairSizeJudge(data, data.pair[1][element*2], data.pair[0][element*2], size) == 0)
                {
                    Rotation(data, data.pair[1][element*2], data.pair[0][element*2], size);
                }
            }
        }
        else if(data.pair[1][element*2] == data.pair[1][element*2+1]) // x = x'
        {
            if(data.pair[0][element*2] < data.pair[0][element*2+1]) // y < y' (下に移動)
            {
                if(PairSizeJudge(data, data.pair[1][element*2]-(size-1), data.pair[0][element*2], size) == 0)
                {
                    Rotation(data, data.pair[1][element*2]-(size-1), data.pair[0][element*2], size);
                }
            }
        }
        else if(data.pair[0][element*2] < data.pair[0][element*2+1]) // y < y' (y軸下方向_移動する点から見て下方向)
        {
            if(data.pair[1][element*2] < data.pair[1][element*2+1]) // x < x' (右下に移動)
            {
                if(PairSizeJudge(data, data.pair[1][element*2]-(size-line[0][0]), data.pair[0][element*2], size) == 0)
                {
                    Rotation(data, data.pair[1][element*2]-(size-line[0][0]), data.pair[0][element*2], size);
                }
            }
            else if(data.pair[1][element*2] > data.pair[1][element*2+1]) // x > x' (左下に移動)
            {
                if(PairSizeJudge(data,  data.pair[1][element*2+1], data.pair[0][element*2+1]-line[0][1], size) == 0)
                {
                    Rotation(data,  data.pair[1][element*2+1], data.pair[0][element*2+1]-line[0][1], size);
                }
            }
        }
    }
}