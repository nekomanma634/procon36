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
#include <cuda_runtime.h>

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
        int RotateSizeJudge(Data& data, int x, int y, int size);                                            // ペアを作る際に本当に作れるかの判定
        int CountPair(Data data);                                                                           // 現在作成されているペア数を返す関数
        int CheckPair(Logic::Data data, int element);                                                       // ペアが出来ているかどうかを判定し,出来ていないならfalse,出来ているならtureを返す
        int RotateAxis(Logic::Data data);                                                                   // 回転軸の総和を求める関数
        int RotateSize(Logic::Data data, int rotateAxisNum, int rotateOrien);                               // 総和からの数字で回転サイズを求める関数(mapのsizeが4の場合1~13の間でサイズを判定する)
        Data ReadProblem();                                                                                 // jsonファイルを読み込んで問題をdata型として出力する関数
};

__global__ void CalculatingFitness(int *inPairNum, int *inGeneLen, float *outDeviceMem, int maxPair, int pairWeight, int element); // GPU処理で使うカーネル

// class GPU // GPUの処理を記述する関数
// {
//     private:
//         int geneNum;                                                        // 個体群における各個体の遺伝子数(個体数でもある)を保存する変数
//         int maxPair;                                                        // ペアが最大何個作成できるかの変数
//         std::vector<int> pairNum;                                           // それぞれのペア数を記録する変数
//         std::vector<int> geneLen;                                           // 各個体における遺伝子の長さ
//         std::vector<int> flatSeedMap;                                       // GPUに送りやす用にするため,二次元配列を平坦化しそれを保存する変数

//         int matchScore;                                                     // SWアルゴリズムで使う変数
//         int missMatchScore;
//         int gapPenalty;
//         std::vector<int> flatGene1;                                         // 一次元にした遺伝子を保存する変数
//         std::vector<int> flatGene2;
//     public:
//         std::vector<float> CalculateFitness();
//         std::vector<int> FlatingGene(std::vector<std::vector<int>> gene);
//         std::vector<std::vector<int>> RemoveFlat(std::vector<int> flatGene);
//         std::pair<std::vector<int>, std::vector<int>> SmithWatermanTraceback(const std::vector<int>& score_matrix, int matrix_width, const int* gene1, const int* gene2, int start_x, int start_y);
//         std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>> GPUSmithWaterman();

//         GPU(Logic::Data data, std::vector<int> GENELEN, std::vector<int> PAIRNUM, int GENENUM, int MAXPAIR);                                                               // calculateFitnessを使用する場合のコンストラクタ
//         GPU(std::vector<std::vector<int>> PARENT1_GENE, std::vector<std::vector<int>> PARENT2_GENE, int MATCHSCORE, int MISSMATCHSCORE, int GAPPENALTY); // SmithWatermanを使用する場合のコンストラクタ
// };

class GPU // GPUの処理を記述するクラス
{
public: // 外部から呼び出すインターフェース
    // MODIFIED: コンストラクタは最大サイズを受け取り、メモリを一度だけ確保する
    GPU(int maxGeneLen, int maxPopulationSize);

    // ADDED: デストラクタで確保したメモリを一度だけ解放する
    ~GPU();

    // MODIFIED: 計算メソッドは引数でデータを受け取るように変更
    std::vector<float> CalculateFitness(const std::vector<int>& geneLen,
                                        const std::vector<int>& pairNum,
                                        int maxPair,
                                        int pairWeight);

    std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>>
    GPUSmithWaterman(const std::vector<std::vector<int>>& parent1_gene,
                     const std::vector<std::vector<int>>& parent2_gene,
                     int matchScore,
                     int missMatchScore,
                     int gapPenalty);

private: // クラス内部でのみ使用する実装詳細
    // MOVED & MADE PRIVATE: これらは内部ヘルパー関数
    std::vector<int> FlatingGene(const std::vector<std::vector<int>>& gene);
    std::vector<std::vector<int>> RemoveFlat(const std::vector<int>& flatGene);
    std::pair<std::vector<int>, std::vector<int>> SmithWatermanTraceback(
        const std::vector<int>& score_matrix, int matrix_width,
        const std::vector<int>& flatGene1, const std::vector<int>& flatGene2,
        int start_x, int start_y, int matchScore, int missMatchScore, int gapPenalty);

    // REMOVED: 個別の計算データを保持するメンバ変数を削除
    // int geneNum;
    // int maxPair;
    // std::vector<int> pairNum;
    // ... (flatGene1, flatGene2 などもすべて削除)

    // ADDED: 使い回すためのデバイスメモリへのポインタをメンバ変数として保持
    // Smith-Waterman用
    int* d_gene1;
    int* d_gene2;
    int* d_score_matrix;
    int* d_max_score;
    int* d_max_pos_x;
    int* d_max_pos_y;
    int* d_lock;

    // Fitness計算用
    int* device_pairNum;
    int* device_geneLen;
    float* device_fitnessArray;

    // ADDED: 確保したメモリの最大サイズを保持するための変数
    int max_gene_len_;
    int max_population_size_;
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

class MySort : public Logic // 単純なソートアルゴリズム(最初に実行する)ペアを作成して(又はできているペアを)移動させてそろえていく
{
    public:
        std::vector<std::vector<int>> RunMySort(Logic::Data maindata);

        explicit MySort() {}
        ~MySort() {}
};

class TSandHC : public Logic // タブー探索&山登り方
{
    private: // 解を一つ削除する -> n回サイズだけを変更して解が改善されるか確かめる -> 改善されなければ別の解を削除 -> 解が少しでも改善されたらストップ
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
        std::unique_ptr<GPU> gpu_worker_;

        struct Individual                       // 個体のデータ型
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

        std::vector<GA::Individual> savePopulation; // 最大ペア数に達したときに個体群の遺伝子サイズを削るときの保険用の変数

        void InitPopulation(Logic::Data seedData, std::vector<std::vector<int>> seedInfo,  std::vector<GA::Individual>& population, int populationSize);                                                // 個体群を形成する関数
        void MutationGene(GA::Individual& child, std::vector<std::vector<int>> seedInfo);                                                                                                               // 突然変異の部分の関数(確率によって解の一部を削除・追加する)
        void CalculateFitness(GA::Individual& individual);                                                                                                                                              // 評価関数
        void GPUCalculateFitness(Logic::Data seeddata, std::vector<GA::Individual>& population);
        int SelectParent(Logic::Data seedData, std::vector<GA::Individual> population);                                                                                                                 // トーナメント選択で親を決定する関数
        std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>> SmithWaterman(GA::Individual parent1, GA::Individual parent2, int matchScore, int missMatchScore, int gapPenalty);      // 交叉で使用する,遺伝子の共通部分を捜索して,対応する要素を二つ返す関数
        std::pair<std::vector<std::vector<int>>, std::vector<std::vector<int>>> GPUSmithWaterman(Individual parent1, Individual parent2);
        std::pair<GA::Individual, GA::Individual> SVLC_CrossingGene(Logic::Data seedData, GA::Individual parent1, GA::Individual parent2);                                                              // 交叉部分の関数(SVLC方式)
        std::pair<GA::Individual, GA::Individual> CrossingGene(Logic::Data seedData, GA::Individual parent1, GA::Individual parent2);                                                                   // 単純な一点交叉を行う関数
        GA::Individual FindBestIndividual(std::vector<GA::Individual> population);                                                                                                                      // 一番fitnessの値が良い個体を返す関数
        std::vector<GA::Individual> DeleteGeneElement(Logic::Data seedData, std::vector<GA::Individual>& population);                                                                                   // 最大ペア数になった遺伝子が一つでもあったら,個体群の遺伝子サイズすべて小さくする
    public:
        void RunGA(Logic::Data seedData, std::vector<std::vector<int>> seedInfo);
};

class Frame
{
    private:
        Logic logic;
        Comms comms;
        MySort mysort;
        TSandHC tsandhc;
        GA ga;
    public:
        void Run();
};

#endif // INCLUDELIST_HPP