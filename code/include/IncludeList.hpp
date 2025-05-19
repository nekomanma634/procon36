#ifndef INCLUDELIST_HPP
#define INCLUDELIST_HPP

#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
#include <algorithm>
#include <numeric>

class ProconFormat
{
    public:
        struct Data
        {
            int size;
            std::vector<std::vector<int>> map; // 二次元配列の作成(ベクトルのベクトル)

            Data(int s) : size(s), map(s, std::vector<int>(s)){} // コンストラクタ
        };

        struct Result
        {
            int x, y, n; // 回答フォーマットと同じ形式 <-　園の導きの情報
        };
        
        class Function
        {
            public:
                void MapInit(Data& data);
                void MapPrint(Data& data);
        };
};

#endif //INCLUDELIST_HPP