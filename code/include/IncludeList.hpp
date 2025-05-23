#ifndef INCLUDELIST_HPP
#define INCLUDELIST_HPP

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <cmath>

class Logic
{
    public:
        struct Data
        {
            int size;
            std::vector<std::vector<int>> map; // 二次元配列の作成(ベクトルのベクトル)
            std::vector<std::vector<int>> pair; // y,x,要素 の順

            Data(int s) : size(s), map(s, std::vector<int>(s)), pair(3, std::vector<int>(s*s)){} // コンストラクタ <- オブジェクトが作られる瞬間に自動的に呼ばれる特別な名前の関数 オブジェクトの初期設定
        };
};

class Field : public  Logic // Logicをpublic継承
{
    public:
        void MapInit(Data& data);
        void MapPrint(Data& data);
        void Rotation(Data& data, int x, int y, int size);
        void SearchPair(Data& data);
        void SearchPairCheck(Data& data, std::vector<std::pair<int,int>> index);
        void MakePair(Data& data, int element);
};

#endif //INCLUDELIST_HPP