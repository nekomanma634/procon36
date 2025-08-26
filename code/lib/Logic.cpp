#include <IncludeList.hpp>

void Logic::MapInit(Data& data)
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

Logic::Data Logic::ReadProblem()
{
    const std::string& filename = "../problem/problem.json"; 
    std::ifstream file(filename);
    nlohmann::json jsondata;

    if(!file.is_open())
    {
        std::cerr << "Error: Could not open file" << filename << std::endl;
        std::exit(1);
    }

    try
    {
        file >> jsondata; // ファイルの中身を移せなかったら
    }
    catch (nlohmann::json::parse_error& e)
    {
        std::cerr << "Error: JSON parse error - " << e.what() << std::endl;
        std::exit(1);
    }

    nlohmann::json fielddata = jsondata["problem"]["field"];

    if(fielddata.contains("entities") && fielddata["entities"].is_array())
    {
        std::vector<std::vector<int>> map = fielddata["entities"].get<std::vector<std::vector<int>>>();
        Data data(map.size());

        data.map = map;

        return data;
    }

    Data data(0);
    return data;
}

void Logic::MapPrint(Data& data)
{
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

int Logic::RotateSizeJudge(Data& data, int x, int y, int size)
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
                if(RotateSizeJudge(data, data.pair[1][element*2], data.pair[0][element*2], size) == 0)
                {
                    Rotation(data, data.pair[1][element*2], data.pair[0][element*2], size);
                }
            }
        }
        else if(data.pair[1][element*2] == data.pair[1][element*2+1]) // x = x'
        {
            if(data.pair[0][element*2] < data.pair[0][element*2+1]) // y < y' (下に移動)
            {
                if(RotateSizeJudge(data, data.pair[1][element*2]-(size-1), data.pair[0][element*2], size) == 0)
                {
                    Rotation(data, data.pair[1][element*2]-(size-1), data.pair[0][element*2], size);
                }
            }
        }
        else if(data.pair[0][element*2] < data.pair[0][element*2+1]) // y < y' (y軸下方向_移動する点から見て下方向)
        {
            if(data.pair[1][element*2] < data.pair[1][element*2+1]) // x < x' (右下に移動)
            {
                if(RotateSizeJudge(data, data.pair[1][element*2]-(size-line[0][0]), data.pair[0][element*2], size) == 0)
                {
                    Rotation(data, data.pair[1][element*2]-(size-line[0][0]), data.pair[0][element*2], size);
                }
            }
            else if(data.pair[1][element*2] > data.pair[1][element*2+1]) // x > x' (左下に移動)
            {
                if(RotateSizeJudge(data,  data.pair[1][element*2+1], data.pair[0][element*2+1]-line[0][1], size) == 0)
                {
                    Rotation(data,  data.pair[1][element*2+1], data.pair[0][element*2+1]-line[0][1], size);
                }
            }
        }
    }
}

int Logic::RotateAxis(Logic::Data data) // 回転軸の総和を出す関数
{
    int totalAxis = 0;

    for(int i = 2; i < data.size; i++)
    {
        totalAxis = totalAxis + std::pow(i, 2);
    }

    return totalAxis;
}

int Logic::RotateSize(Logic::Data data, int rotateAxisNum, int rotateOrien)
{
    int resultSize = 2; // 外回りだから2から始まる
    int judgeNum = 0;
    
    for(int i = data.size-1; i > 1; i--) // mapサイズが4だったら3~2までの二回を繰り返しデクリメントしていく
    {
        judgeNum = judgeNum + i*i; // size=4の場合) 9 13

        if((rotateOrien <= judgeNum) && (rotateOrien > 0)) // size=4の場合)1~13選択されている数がサイズの二乗より小さかったら
        {
            return resultSize;
        }

        resultSize++;
    }

    std::cout << "\n not 1~map.size \n";
    return -1;
}
int Logic::AxisElementX(Logic::Data data, int axisElement, int rotateSize)
{
    int x = 0;
    int index = 0;

    // axisElementが0以下の場合のエラーハンドリング
    if (axisElement <= 0) {
        return 0;
    }

    for(int i = data.size-1; i > 1; i--)
    {
        if(i*i >= axisElement)
        {
            if(i == data.size-1)
            {
                x = (axisElement - 1) % i;  // 0ベースのインデックスに修正
                return x;
            }
            else
            {
                x = (axisElement - index - 1) % i;  // 0ベースのインデックスに修正
                return x;
            }
        }
        else
        {
            index = index + i*i;
        }
    }

    return 0;  // デフォルト値を返す
};

int Logic::AxisElementY(Logic::Data data, int axisElement, int rotateSize)
{
    int y = 0;
    int index = 0;

    // axisElementが0以下の場合のエラーハンドリング
    if (axisElement <= 0) {
        return 0;
    }

    for(int i = data.size-1; i > 1; i--)
    {
        if(i*i >= axisElement)
        {
            if(i == data.size-1)
            {
                y = (axisElement - 1) / i;  // 0ベースのインデックスに修正
                return y;
            }
            else
            {
                y = (axisElement - index - 1) / i;  // 0ベースのインデックスに修正
                return y;
            }
        }
        else
        {
            index = index + i*i;
        }
    }

    // ここに到達した場合のエラーハンドリング
    return 0;  // デフォルト値を返す
};

void Logic::ResultDataPushBack(std::vector<std::vector<int>> &result, std::vector<int> pushBackData)
{
    result.push_back(pushBackData);
}

void Logic::PrintResult(std::vector<std::vector<int>> result)
{
    for(const auto& row : result)
    {
        for(const auto& element : row)
        {
            std::cout << element << " ";
        }
        std::cout << std::endl;
    }
}

int Logic::CountPair(Data data)
{
    int count = 0;

    for(int i = 0; i < data.size*data.size/2; i++)
    {
        if(data.pair[0][i*2] == data.pair[0][i*2+1]) //y軸が同じとき
        {
            if((data.pair[1][i*2] == data.pair[1][i*2+1]+1)) // 右にペア
            {
                count++;
            }
            else if((data.pair[1][i*2] == data.pair[1][i*2+1]-1)) // 左にペア
            {
                count++;
            }
        }
        else if(data.pair[1][i*2] == data.pair[1][i*2+1]) // x軸が同じとき
        {
            if(data.pair[0][i*2] == data.pair[0][i*2+1]+1) // 下にペア
            {
                count++;
            }
            else if(data.pair[0][i*2] == data.pair[0][i*2+1]-1) // 上にペア
            {
                count++;
            }
        }
    }

    return count;
}

void Logic::BeseResultData(Logic::Data& data, std::vector<std::vector<int>> resultInfo)
{
    for(int i = 0; i < resultInfo.size(); i++)
    {
        Rotation(data, resultInfo[i][0], resultInfo[i][1], resultInfo[i][2]);
    }

    SearchPair(data);
}

void Logic::RemoveMatrixRow(std::vector<std::vector<int>>& matrix, size_t row_to_remove)
{
    if(row_to_remove < matrix.size())
    {
        matrix.erase(matrix.begin() + row_to_remove); // 行を削除
    }
}

void Logic::AddRow(std::vector<std::vector<int>>& matrix, size_t index, const std::vector<int>& new_row)
{
    if(index >= 0 && index <= matrix.size())
    {
        matrix.insert(matrix.begin() + index, new_row);
    }
}