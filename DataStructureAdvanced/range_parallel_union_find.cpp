class RangeParallelUnionFind {
    int n_;
    vector<vector<int>> data_;
    static int find(vector<int>& data,int x){
        int root=x;
        while(data[root]>=0)root=data[root];
        while(x!=root){const int parent=data[x];data[x]=root;x=parent;}
        return root;
    }
    template<class F>
    void connect(int a,int b,int level,F& on_merge){
        auto& data=data_[level];
        int x=find(data,a),y=find(data,b);
        if(x==y)return;
        if(data[x]>data[y])swap(x,y);
        data[x]+=data[y];data[y]=x;
        if(level==0){on_merge(x,y);return;}
        const int half=1<<(level-1);
        connect(a,b,level-1,on_merge);
        connect(a+half,b+half,level-1,on_merge);
    }
    void check(int v)const{if(v<0||v>=n_)std::abort();}
public:
    explicit RangeParallelUnionFind(int n):n_(n){
        if(n<0)std::abort();
        data_.emplace_back(n,-1);
        for(int k=1;k<std::bit_width(static_cast<unsigned>(n));++k)data_.emplace_back(n-(1<<k)+1,-1);
    }
    int leader(int v){check(v);return find(data_.front(),v);}
    bool same(int u,int v){return leader(u)==leader(v);}
    int size(int v){return -data_.front()[leader(v)];}
    template<class F>
    void merge(int a,int b,int len,F on_merge){
        if(a<0||b<0||len<0||a>n_-len||b>n_-len)std::abort();
        if(len==0||a==b)return;
        const int level=std::bit_width(static_cast<unsigned>(len))-1;
        const int offset=len-(1<<level);
        connect(a,b,level,on_merge);
        if(offset>0)connect(a+offset,b+offset,level,on_merge);
    }
    void merge(int a,int b,int len){merge(a,b,len,[](int,int){});}
};

/*
細かい注意点
0始まり。同じ長さの2区間の対応位置を併合する。重なりと空区間も可。
コールバックには代表頂点と吸収された代表頂点を渡す。すでに同成分の場合は呼ばない。
コールバック時点で併合済み。同じ構造への再入は避ける。
各レベル k で長さ2^kの全区間を管理し、既知の併合を再帰で展開しない。
Q回のmergeの総時間はO((N log(N+2)+Q) α(N+1))とコールバックの時間の和。

使える関数一覧
RangeParallelUnionFind uf(N);     // N頂点で構築 O(N log(N+2)+1)時間・領域
uf.merge(a,b,len);                // [a,a+len)と[b,b+len)を位置ごとに併合
uf.merge(a,b,len,on_merge);       // 実際の頂点の併合ごとにon_merge(代表,吸収された代表)
uf.leader(v), uf.same(u,v);       // int: 代表、bool: 連結判定 償却O(α(N+1))
uf.size(v);                       // int: 連結成分の頂点数 償却O(α(N+1))

基本の関数
RangeParallelUnionFind uf(6);
int updates=0;
uf.merge(0,3,3,[&](int,int){++updates;});
assert(uf.same(1,4) && uf.size(2)==2 && updates==3);
*/
