// #include <IncludeList.hpp>

// std::vector<std::vector<int>> SearchPointPair(Logic::Data data, int element)
// {
//     int Ax,Ay,Bx,By;
//     std::vector<std::vector<int>> result(2, std::vector<int>(2));

//     Ay = data.pair[0][element*2];
//     By = data.pair[0][element*2+1];
//     Ax = data.pair[1][element*2];
//     Bx = data.pair[1][element*2+1];

//     result[0][0] = Ay;
//     result[0][1] = Ax;
//     result[1][0] = By;
//     result[1][1] = Bx;

//     return result;
// }

// void Logic::MoveBestPair(Logic::Data data, std::vector<int> donepair, std::vector<int> direction)
// {
//     int count = 0; // すでにできているペアの数
//     Logic::Data logicdata(data.size);
//     std::vector<std::vector<int>> conceivable; // 考えられる変更後のマップ
//     std::vector<std::vector<int>> pairpoint(2,std::vector<int>(2));

//     for(int i = 0; i < data.size*data.size/2; i++)
//     {
//         (donepair[i] != -1) ? count++ : 0; 
//     }

//     if(count > 0) // ペアができているならば実行する
//     {
//         logicdata.map.assign(data.map.begin(), data.map.end()); // mapの状態を代入

//         printf("\n\n");
//         for(int i = 0; i < data.size; i++)
//         {
//             for(int j = 0; j < data.size; j++)
//             {
//                 printf("%d    ",logicdata.map[i][j]);
//             }
//             printf("\n\n");
//         }

//         for(int i = 0; i < count; i++)
//         {
//             pairpoint = SearchPointPair(data, donepair[i]);
//         }
//         // printf("\n\npair point   x::%d %d y::%d %d\n\n", pairpoint[0][1],pairpoint[1][1],pairpoint[0][0],pairpoint[1][0]);

//     }
//     printf("\n\ncount pair:%d\n\n",count);
// }

// void GraphAlgorithm::MyTeamAlgorithm(void) // 2nのすべての数字におけるBFS探索を行い結果を照合し効果的な移動をする
// {
//     int size = 4;
//     std::vector<int> donepair(size*size/2); // 既にできているペアの要素
//     std::vector<int> direction(size*size/2); // 既にできているペアの向き
//     std::vector<std::vector<int>> pairpoint(2,std::vector<int>(2));

//     Logic::Data data(size);

//     system("cls");
    
//     MapInit(data); // 仮マップの作成

//     SearchPair(data);

//     MapPrint(data);

//     PairInfo(data, donepair, direction);

//     printf("Check Pair\n");
//     for(int i = 0; i < size*size/2; i++)
//     {
//         printf("%d ",donepair[i]);
//     }
//     printf("\n");

//     printf("direction Pair\n");
//     for(int i = 0; i < size*size/2; i++)
//     {
//         (direction[i] == HEIGHT) ? printf("tate ") : ((direction[i] == WIDTH) ? printf("yoko ") : printf("0 "));
//     }
//     printf("\n\n\n");

//     // ペア移動の考えうるすべてのパターンを選び最適な移動を選ぶ
//     MoveBestPair(data, donepair, direction);
// }