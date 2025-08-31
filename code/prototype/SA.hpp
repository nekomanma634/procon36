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