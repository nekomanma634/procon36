#ifndef INCLUDELIST_HPP
#define INCLUDELIST_HPP

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <cmath>
#include <ctime>
// #include <numeric>
// #include <future>
// #include <chrono>

#define HEIGHT 11
#define WIDTH 10

class Logic
{
    public:
        struct Data
        {
            int size;
            std::vector<std::vector<int>> map;
            std::vector<std::vector<int>> pair;

            Data(int s) : size(s), map(s, std::vector<int>(s)), pair(3, std::vector<int>(s*s)){} // コンストラクタ <- オブジェクトが作られる瞬間に自動的に呼ばれる特別な名前の関数 オブジェクトの初期設定
        };

        void MapInit(Data& data);                                                               // 仮マップの作成
        void MapPrint(Data& data);                                                              // マップをコンソール上に描画
        void Rotation(Data& data, int x, int y, int size);                                      // 回転させる関数
        void RotationSamePoint(Data& data, int x, int y, int size, int trynum);                 // 同じところを回転させる関数
        void SearchPair(Data& data);                                                            // 要素をもとにペアの座標を二次元行列にソートし,わかりやすくまとめる関数
        void SearchPairCheck(Data& data, std::vector<std::pair<int,int>> index);                // コンソール上にSearchPairの情報を書き込む
        void MakePair(Data& data, int element);                                                 // 要素をもとにペアの作成
        void PairInfo(Data data, std::vector<int> &donepair, std::vector<int> &direction);      // 完成しているペアの要素の取り出しと,完成しているペアの向きを取り出す関数
        int PairSizeJudge(Data& data, int x, int y, int size);                                  // ペアを作る際に本当に作れるかの判定
        int CheckPair(Logic::Data data, int element);                                           // ペアが出来ているかどうかを判定し,出来ていないならfalse,出来ているならtureを返す
        void MoveBestPair(Logic::Data data, std::vector<int> donepair, std::vector<int> direction);
};

class Algorithm : public  Logic // Logicをpublic継承
{
    public:
        virtual void MyTeamAlgorithm(void) = 0; // 仮想関数の作成
        void RunAlgorithm(void);

        virtual ~Algorithm() {}
};

class TestType : public Algorithm // テスト用のアルゴリズム
{
    public:
        void MyTeamAlgorithm(void);

        explicit TestType() {}
        ~TestType() {}
};

class TypePower : public Algorithm // 力技で解決するアルゴリズム
{
    public:
        void MyTeamAlgorithm(void);

        explicit TypePower() {}
        ~TypePower() {}
};

class GraphAlgorithm : public Algorithm
{
    public:
        void MyTeamAlgorithm(void);

        explicit GraphAlgorithm() {}
        ~GraphAlgorithm() {}
};

class MCGA : public Algorithm
{
    public:
        void MyTeamAlgorithm(void);

        explicit MCGA() {}
        ~MCGA() {}
};

#endif //INCLUDELIST_HPP