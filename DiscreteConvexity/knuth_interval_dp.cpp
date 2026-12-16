class KnuthIntervalDP{
    int n_;
    vector<vector<LL>> dp_;
    vector<vector<int>> opt_;

    void check_interval(int l,int r) const{
        if(l<0||l>r||r>n_)std::abort();
    }

public:
    template<class Cost>
    KnuthIntervalDP(int n,Cost&& cost):n_(n){
        if(n<0)std::abort();
        dp_.reserve(n);
        opt_.reserve(n);
        for(int l=0;l<n;++l){
            dp_.emplace_back(n-l);
            opt_.emplace_back(n-l);
            opt_[l][0]=l+1;
        }
        for(int width=1;width<n;++width){
            for(int l=0;l<n-width;++l){
                const int r=l+width+1;
                const int first=opt_[l][width-1];
                const int last=min(r-1,opt_[l+1][width-1]);
                int split=first;
                LL best=dp_[l][first-l-1]+dp_[first][r-first-1];
                for(int k=first+1;k<=last;++k){
                    const LL candidate=dp_[l][k-l-1]+dp_[k][r-k-1];
                    if(candidate<=best){
                        best=candidate;
                        split=k;
                    }
                }
                const ll interval_cost=cost(l,r);
                dp_[l][width]=best+interval_cost;
                opt_[l][width]=split;
            }
        }
    }

    LL min_cost(int l,int r) const{
        check_interval(l,r);
        return l==r?0:dp_[l][r-l-1];
    }

    int split(int l,int r) const{
        check_interval(l,r);
        return r-l<2?-1:opt_[l][r-l-1];
    }
};

/*
細かい注意点
区間は0-indexedの半開区間[l,r)。cost(l,r)はllに収まり、分割位置によらない。
a<=b<=c<=dのときcost(b,c)<=cost(a,d)、cost(a,c)+cost(b,d)<=cost(a,d)+cost(b,c)が必要。
空区間と長さ1の区間のDP値は0。最適な分割位置が複数なら最大の位置を返す。

使える関数一覧
KnuthIntervalDP dp(n,cost); // 全区間の最小コスト・分割位置を計算。costがO(1)ならO(N^2)時間、O(N^2)領域
dp.min_cost(l,r); // LL: [l,r)の最小合併コスト。O(1)
dp.split(l,r); // int: 最後に[l,k)と[k,r)を合併する最適な境界k。長さ2未満なら-1。O(1)

基本の関数
vl a={10,20,30,40},prefix(a.size()+1);
for(int i=0;i<(int)a.size();++i)prefix[i+1]=prefix[i]+a[i];
KnuthIntervalDP dp((int)a.size(),[&](int l,int r){return prefix[r]-prefix[l];});
assert(dp.min_cost(0,4)==190);
assert(dp.split(0,4)==3);
*/
