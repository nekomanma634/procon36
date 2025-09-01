class Algorithm : public  Logic // Logicをpublic継承
{
    public:
        virtual void MyTeamAlgorithm(void) = 0; // 仮想関数の作成
        void RunAlgorithm(void);

        virtual ~Algorithm() {}
};