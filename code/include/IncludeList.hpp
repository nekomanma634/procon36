#ifndef INCLUDELIST_HPP
#define INCLUDELIST_HPP

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <cmath>

class Logic // テンプレートメソッドの使用
{
    public:
        struct Data
        {
            int size;
            std::vector<std::vector<int>> map; // 二次元配列の作成(ベクトルのベクトル)
            std::vector<std::vector<int>> pair; // y,x,要素 の順

            Data(int s) : size(s), map(s, std::vector<int>(s)), pair(3, std::vector<int>(s*s)){} // コンストラクタ <- オブジェクトが作られる瞬間に自動的に呼ばれる特別な名前の関数 オブジェクトの初期設定
        };

        // virtual void 
};

class Field : public  Logic // Logicをpublic継承
{
    public:
        void MapInit(Data& data);                                                // 仮マップの作成
        void MapPrint(Data& data);                                               // マップをコンソール上に描画
        void Rotation(Data& data, int x, int y, int size);                       // 回転させる関数
        void SearchPair(Data& data);                                             // ペアの座標を要素をもとに二次元行列にソートし,わかりやすくまとめる関数
        void SearchPairCheck(Data& data, std::vector<std::pair<int,int>> index); // コンソール上にSearchPairの情報を書き込む
        void MakePair(Data& data, int element);                                  // 要素をもとにペアの作成
        int PairSizeJudge(Data& data, int x, int y, int size);                   // ペアを作る際に本当に作れるかの判定
};

#endif //INCLUDELIST_HPP