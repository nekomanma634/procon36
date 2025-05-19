#ifndef INCLUDELIST_HPP
#define INCLUDELIST_HPP

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

class ProconFormat
{
    public:
        struct Data
        {
            int size;
            std::vector<std::vector<int>> map; // 二次元配列の作成(ベクトルのベクトル)

            Data(int s) : size(s), map(s, std::vector<int>(s)){} // コンストラクタ <- オブジェクトが作られる瞬間に自動的に呼ばれる特別な名前の関数 オブジェクトの初期設定
        };

        struct Result // あとで直すかも
        {
            int x, y, n; // 回答フォーマットと同じ形式 <-　園の導きの情報
        };
        
        class Function
        {
            public:
                void MapInit(Data& data);
                void MapPrint(Data& data);
                void Rotation(Data& data, int x, int y, int size);
        };
};

#endif //INCLUDELIST_HPP