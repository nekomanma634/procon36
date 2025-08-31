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