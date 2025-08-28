#ifndef INCLUDELIST_HPP
#define INCLUDELIST_HPP

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <chrono>
#include <thread>
#include <fstream>
#include <sstream>
#include <mutex>
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <windows.h>
#include <winsock2.h>
#include <iphlpapi.h>

#define HEIGHT 11   // 縦向きのペアを表す
#define WIDTH 10    // 横向きのペアを表す

class Logic // 今回の問題で使用するアルゴリズムで共通して使える関数をまとめたクラス
{
    public:
        struct Data
        {
            int size;
            std::vector<std::vector<int>> map; // 問題
            std::vector<std::vector<int>> pair; // y x 要素

            Data(int s) : size(s), map(s, std::vector<int>(s)), pair(3, std::vector<int>(s*s)){} // コンストラクタ <- オブジェクトが作られる瞬間に自動的に呼ばれる特別な名前の関数 オブジェクトの初期設定
        };

        void MapInit(Data& data);                                                                           // 仮マップの作成
        void MapPrint(Data& data);                                                                          // マップをコンソール上に描画
        void Rotation(Data& data, int x, int y, int size);                                                  // 回転させる関数
        void RotationSamePoint(Data& data, int x, int y, int size, int trynum);                             // 同じところを回転させる関数
        void SearchPair(Data& data);                                                                        // 要素をもとにペアの座標を二次元行列にソートし,わかりやすくまとめる関数
        void SearchPairCheck(Data& data, std::vector<std::pair<int,int>> index);                            // コンソール上にSearchPairの情報を書き込む
        void MakePair(Data& data, int element);                                                             // 要素をもとにペアの作成
        void PairInfo(Data data, std::vector<int> &donepair, std::vector<int> &direction);                  // 完成しているペアの要素の取り出しと,完成しているペアの向きを取り出す関数
        void ResultDataPushBack(std::vector<std::vector<int>> &result, std::vector<int> pushBackData);      // リザルト形式の二次元配列にデータを追加する関数
        void PrintResult(std::vector<std::vector<int>> result);                                             // resultをコンソールに表示する関数
        void BeseResultData(Logic::Data& data, std::vector<std::vector<int>> resultInfo);                   // resultをもとにデータを再構築する関数
        void RemoveMatrixRow(std::vector<std::vector<int>>& matrix, size_t row_to_remove);                  // 二次元ベクターの指定された行を削除する関数
        void AddRow(std::vector<std::vector<int>>& matrix, size_t index, const std::vector<int>& new_row);  // 二次元配列の特定の行の次に要素を追加する関数
        int AxisElementY(Logic::Data data, int axisElement);                                                // 総和形式でY座標を取得する関数
        int AxisElementX(Logic::Data data, int axisElement);                                                // 総和形式でX座標を取得する関数
        int RotateSizeJudge(Data& data, int x, int y, int size);                                             // ペアを作る際に本当に作れるかの判定
        int CountPair(Data data);                                                                           // 現在作成されているペア数を返す関数
        int CheckPair(Logic::Data data, int element);                                                       // ペアが出来ているかどうかを判定し,出来ていないならfalse,出来ているならtureを返す
        int RotateAxis(Logic::Data data);                                                                   // 回転軸の総和を求める関数
        int RotateSize(Logic::Data data, int rotateAxisNum, int rotateOrien);                               // 総和からの数字で回転サイズを求める関数(mapのsizeが4の場合1~13の間でサイズを判定する)
        Data ReadProblem();                                                                                 // jsonファイルを読み込んで問題をdata型として出力する関数
};

class Comms : public Logic // 通信部分のクラス Communicationsの略
{
    public:
        WSADATA wasData;

        struct CommsData
        {
            const std::string IPAddres;
            const int port;
            httplib::Headers headers;

            CommsData(const std::string IP, const int PORT):
            IPAddres(IP),
            port(PORT) {}
        };

        void MakeMatch();                                                                                   // マッチを作成する(サーバーにjsonファイルを投げる関数)戻り値はgetに必要な情報
        void UPdataMatch(CommsData commsdata);                                                              // ゲットリクエストを出して新たに試合情報を取得する
        void PostResult(CommsData commsdata, std::vector<std::vector<int>> resultdata);                     // 回答を送信する関数
        void Kakashikun(CommsData commsdata);                                                               // 簡易サーバーで使用する相手側の高専の接続確認をさせる関数(本番では不使用)
        void MakeMatchData();                                                                               // マッチのjsonファイルを作成する関数
        void InitWinsock();                                                                                 // Winsockの初期化
        void WriteCommsdata(CommsData commsdata);                                                           // IPアドレスとポートをコンソールに表示する関数
        void PrintTime(std::tm* timeInfo);                                                                  // 時間をコンソールに表示する関数
        void WaitingStartTime(const std::tm& targetTm);                                                     // 指定時間まで待機する関数
        void CreateProblemJson(std::string resBody);                                                        // 送られてきた問題をjsonファイルとして出力する関数
        void CreateResultJson(std::vector<std::vector<int>> resultdata);                                    // ResultData形式の物を送信可能なjson形式として出力する関数
        httplib::Headers MakeHeaders(std::string key, const std::string token);                             // ヘッダーを作成する関数
        std::tm* GetTime(std::time_t unixTime);                                                             // スタート時間と現在時刻を取得することが出来る関数(引数が0の場合は現在時刻を返す)
        std::tm DereferenceTmptr(std::tm* tmPtr);                                                           // tm*をtmとして返す関数
        std::string GetLocalIpv4();                                                                         // ローカルIP(v4)を取得する関数
        std::string ReadFileToString(const std::string& filename);                                          // jsonファイルをstring型の文字列として読み取るためのヘルパー関数
        std::string GetIpv4Addres();                                                                        // IPアドレスを直接入力することで取得する関数
        CommsData GetCommsData();                                                                           // IPアドレスとポートを取得する関数
        CommsData GetStart();                                                                               // 試合が開始されるまで待機して開始されたら問題を取得する関数
};

class Algorithm : public  Logic // Logicをpublic継承
{
    public:
        virtual void MyTeamAlgorithm(void) = 0; // 仮想関数の作成
        void RunAlgorithm(void);

        virtual ~Algorithm() {}
};

class CommsTest : public Algorithm // 通信部分のテスト実行用のクラス
{
    private:
        Comms comms;
    public:
        void MyTeamAlgorithm(void);

        explicit CommsTest() {}
        ~CommsTest() {}
};

class MySort : public Logic // 単純なソートアルゴリズム(最初に実行する)ペアを作成して(又はできているペアを)移動させてそろえていく
{
    public:
        std::vector<std::vector<int>> RunMySort(Logic::Data maindata);

        explicit MySort() {}
        ~MySort() {}
};

class SA : public Logic // 焼きなまし法
{
    private:
        struct SAparameter
        {
            double T_initial;   // 初期温度
            double T_final;     // 終了温度
            double alpha;       // 冷却率

            SAparameter(double T_INITIAL, double T_FINAL, double ALPHA): T_initial(T_INITIAL), T_final(T_FINAL), alpha(ALPHA) {}
        };

        bool CalculationRating(Logic::Data data, Logic::Data tempdata, std::vector<std::vector<int>> resultInfo, std::vector<std::vector<int>> actionInfo); // x y size の形式のデータから評価値を計算してdoubleで返す
        bool Boltzmann(Logic::Data data, Logic::Data actiondata, std::vector<std::vector<int>> resultInfo, std::vector<std::vector<int>> actionInfo, double temperature);         // 解が悪化した際に一定確率で解を受け入れるための計算
        void CreateApprox(Logic::Data& actiondata, std::vector<std::vector<int>>& actionInfo); // 近似解の作成
    public:
        std::vector<std::vector<int>> RunSA(Logic::Data maindata, std::vector<std::vector<int>> seedResult);

        explicit SA() {}
        ~SA() {}
};

class TSandHC : public Logic // タブー探索&山登り方
{
    // 解を一つ削除する -> n回サイズだけを変更して解が改善されるか確かめる -> 改善されなければ別の解を削除 -> 解が少しでも改善されたらストップ
    private:
        struct Parameter
        {
            int ratingMaxIterations;                          // 解を削除した後に解が優れるようになるか確かめる回数
            int maxIterations;                                // メインループの最大反復回数

            Parameter(int RATING_MAX_ITERATIONS, int MAX_ITERATIONS) : ratingMaxIterations(RATING_MAX_ITERATIONS), maxIterations(MAX_ITERATIONS) {}
        };

        double CalculationRating(Logic::Data data, std::vector<std::vector<int>> info);                         // 解の評価関数
        void CreateApprox(Logic::Data& data, bool deleteElement, std::vector<std::vector<int>>& info);          // 近似解の作成
    public:
        std::vector<std::vector<int>> RunTSandHC(Logic::Data seedData, std::vector<std::vector<int>> seedResult);
};

class GA : public Logic
{
    private:
        struct Individual // 個体のデータ型
        {
            Logic::Data data;                   // 個体ごとに用意するmap
            std::vector<std::vector<int>> gene; // 操作した順番を記録する変数(遺伝子)
            double fitness;                     // 適応度

            Individual(Logic::Data DATA, std::vector<std::vector<int>> operationInfo) : data(DATA), gene(operationInfo) {}
        };

        struct GAparameter
        {
            int populationSize;     // 個体群のサイズ
            int geneMin;            // 遺伝子の最小値
            int maxGenerations;     // 最大世代数
            double crossoverRate;   // 交差率 (0.0 <-> 1.0)
            double mutationRate;    // 突然変異率 (0.0 <-> 1.0)

            GAparameter(int PopulationSize, int GeneMin, int MaxGenerations, double CrossOverRate, double MutationRate) :
            populationSize(PopulationSize),
            geneMin(GeneMin),
            maxGenerations(MaxGenerations),
            crossoverRate(CrossOverRate),
            mutationRate(MutationRate) {}
        };

        void InitPopulation(Logic::Data seedData, std::vector<std::vector<int>> seedInfo,  std::vector<GA::Individual>& population, int populationSize);                                                // 個体群を形成する関数
        int SelectParent(Logic::Data seedData, std::vector<GA::Individual> population);                                                                                                                 // トーナメント選択で親を決定する関数
        double CalculateFitness(Logic::Data data, std::vector<std::vector<int>> gene);                                                                                                                  // 評価関数
        void MutationGene(GA::Individual& child, std::vector<std::vector<int>> seedInfo);                                                                                                               // 突然変異の部分の関数(確率によって解の一部を削除・追加する)
        std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>> SmithWaterman(GA::Individual parent1, GA::Individual parent2, int matchScore, int missMatchScore, int gapPenalty);      // 交叉で使用する,遺伝子の共通部分を捜索して,対応する要素を二つ返す関数
        std::pair<GA::Individual, GA::Individual> SVLC_CrossingGene(Logic::Data seedData, GA::Individual parent1, GA::Individual parent2);                                                              // 交叉部分の関数(SVLC方式)
        std::pair<GA::Individual, GA::Individual> CrossingGene(Logic::Data seedData, GA::Individual parent1, GA::Individual parent2);                                                                   // 単純な一点交叉を行う関数
        GA::Individual FindBestIndividual(std::vector<GA::Individual> population);
    public:
        void RunGA(Logic::Data seedData, std::vector<std::vector<int>> seedInfo);
};

class MCGA : public Algorithm
{
    private:
    struct Individual                           // 個体の作成
    {
        Logic::Data genedata;                   // genedata <- Individual内で使用するLogic::Data
        std::vector<std::vector<int>> genemap;  // 遺伝子 (遺伝子に振り分けられたマップ)
        std::vector<std::vector<int>> gene;     // 遺伝子 (回転のy座標,回転のx座標,回転範囲)
        int movement;                           // geneの大きさ (最大手数手数)
        double fitness;                         // 適応度

        void GeneMapInit(const Logic::Data& data) // constで誤ってdataの内容を書き換えないようにする
        {
            for(int i = 0; i < data.size; i++)
            {
                for(int j = 0; j < data.size; j++)
                {
                    genemap[i][j] = data.map[i][j];
                }
            }
        }

        Individual(Logic::Data data, int maxmove): // コンストラクタ g <- 手数
            genedata(data),
            movement(0),
            gene(3, std::vector<int>(maxmove)),
            fitness(0.0),
            genemap(data.size, std::vector<int>(data.size))
            {
                GeneMapInit(data);
            }

        double CalculateFitness(int Tmove, int maxMove) // Tmove <- 実際に動かした手数 適応度の計算関数 ペアがすべてできている: +0.5, できていない -0.5
        {
            Logic logic;
            std::vector<int> donepair(genedata.size*genedata.size/2);   // できているペアを保存する二次元配列
            std::vector<int> direction(genedata.size*genedata.size/2);  // 方向を記録する配列
            int count = 0;
            double fitnessMovenum = (double)(maxMove-Tmove)/10000 * (double)10000/maxMove * (double)0.5;
            double fitnesspair = 0.0;

            logic.SearchPair(genedata);
            logic.PairInfo(genedata, donepair, direction);

            for(int i = 0; i < genedata.size*genedata.size/2; i++)
            {
                (donepair[i] != -1) ? count++ : 0; // ペアの要素ではない-1を排除した回数を記録する
            }

            fitnesspair = (double)count / (double)(genedata.size*genedata.size); // ペアができているものとできるすべてのペアの比
            fitness = (double)fitnesspair + (double)fitnessMovenum;
            // printf("\n\n\n%f\n\n\n",fitness);
            // printf("\ncreated pair__%d\n",count);
            return fitness;
        }
    };

    struct GAParameters
    {
        int populationSize;     // 個体群のサイズ
        int geneMin;            // 遺伝子の最小値
        int geneMax;            // 遺伝子の最大値
        int maxGenerations;     // 最大世代数
        double crossoverRate;   // 交差率 (0.0 <-> 1.0)
        double mutationRate;    // 突然変異率 (0.0 <-> 1.0)

        GAParameters(int PopulationSize, int GeneMin, int GeneMax, int MaxGenerations, double CrossOverRate, double MutationRate) :
        populationSize(PopulationSize),
        geneMin(GeneMin),
        geneMax(GeneMax),
        maxGenerations(MaxGenerations),
        crossoverRate(CrossOverRate),
        mutationRate(MutationRate) {}
    };

    int RotateAxis(Logic::Data data);                                                                                                               // 回転軸の総和を求める関数
    std::vector<int> SelectionGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters);                   // 適応度の高い個体を選択する関数 (次世代の親個体の作成)
    std::vector<int> ConvertVector(Logic::Data data, std::vector<int> rotatePoint, int selectNum);                                                  // ランダムに出された文字をベクトルに変換する
    void CrossingGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters, std::vector<int> selectPopu);   // 交叉をして遺伝子を更新する関数
    void InitGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters);                                    // 初期遺伝子の生成
    void InitPopulation(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters);                              // 個体の設定
    void MutationGene(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters gaParameters);                                // 突然変異を発生させる関数
    void RunGA(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters Parameters);                                         // GAを動かす関数
    void ReloadGneMap(Logic::Data data, std::vector<MCGA::Individual>& population, MCGA::GAParameters Parameters);                                  // 遺伝子をもとに変化させたそれぞれのmapの初期化(問題のmapに代入)

    public:
        void MyTeamAlgorithm(void);

        explicit MCGA() {}
        ~MCGA() {}
};

class Frame : public Comms, public MySort, public SA, public TSandHC, public GA
{
    public:
        void Run();
};

#endif // INCLUDELIST_HPP