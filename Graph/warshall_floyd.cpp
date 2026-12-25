class WarshallFloyd{
public:
    enum class State { unreachable, finite, negative_infinity };

private:
    static constexpr LL inf_=LL(1)<<120;
    int n_;
    vector<vector<LL>> dist_;
    vector<vector<int>> next_;
    bool negative_=false;

    void check(ll v)const{
        if(v<0||v>=n_)std::abort();
    }
    void relax(int u,int v,LL w){
        const auto& right=dist_[v];
        const bool cycle=right[u]<-w;
        if(cycle)negative_=true;
        for(int i=0;i<n_;++i){
            auto& row=dist_[i];
            const LL left=row[u];
            if(left==inf_)continue;
            if(cycle||left==-inf_){
                for(int j=0;j<n_;++j)if(right[j]!=inf_)row[j]=-inf_;
                continue;
            }
            const LL prefix=left+w;
            const int first=i==u?v:next_[i][u];
            for(int j=0;j<n_;++j){
                if(right[j]==inf_)continue;
                const LL candidate=right[j]==-inf_?-inf_:prefix+right[j];
                if(candidate<row[j]){
                    row[j]=candidate;
                    next_[i][j]=first;
                }
            }
        }
    }

public:
    explicit WarshallFloyd(ll n){
        if(n<0||n>INT_MAX)std::abort();
        n_=int(n);
        dist_.assign(n_,vector<LL>(n_,inf_));
        next_.assign(n_,vector<int>(n_,-1));
        for(int i=0;i<n_;++i){
            dist_[i][i]=0;
            next_[i][i]=i;
        }
    }
    explicit WarshallFloyd(const Graph& g):WarshallFloyd(ll(g.size())){
        for(int u=0;u<n_;++u){
            for(auto [v,w]:g[u]){
                check(v);
                if(w<dist_[u][v]){
                    dist_[u][v]=w;
                    next_[u][v]=int(v);
                }
            }
        }
        for(int k=0;k<n_;++k)relax(k,k,0);
    }
    bool add_edge(ll u,ll v,ll w){
        check(u);
        check(v);
        if(dist_[u][v]<=w)return false;
        relax(int(u),int(v),w);
        return true;
    }
    bool has_negative_cycle()const{return negative_;}
    State state(ll s,ll t)const{
        check(s);
        check(t);
        if(dist_[s][t]==inf_)return State::unreachable;
        if(dist_[s][t]==-inf_)return State::negative_infinity;
        return State::finite;
    }
    optional<LL> distance(ll s,ll t)const{
        if(state(s,t)!=State::finite)return nullopt;
        return dist_[s][t];
    }
    optional<vl> path(ll s,ll t)const{
        if(state(s,t)!=State::finite)return nullopt;
        vl route={s};
        while(s!=t){
            s=next_[s][t];
            route.push_back(s);
        }
        return route;
    }
};

/*
細かい注意点
0-indexedの有向グラフ。Graphのg[u]に{v,w}を入れる。0<=N<=INT_MAX。自己ループ・多重辺も使える。
重みはll、距離はLL。無向辺は両向きに追加する。削除・重みの増加には対応しない。
負閉路を経由して到達できる頂点対だけが下限なし。未到達と下限なしはstateで区別する。

使える関数一覧
WarshallFloyd fw(n);     // N頂点、辺なしで構築 O(N^2)時間・領域
WarshallFloyd fw(g);     // Graphから全点対最短路を構築 O(N^3+M)時間・O(N^2)領域
fw.add_edge(u,v,w);      // bool: 重みwの有向辺u->vを追加。距離表が変わればtrue O(N^2)、変化なしならO(1)
fw.has_negative_cycle(); // bool: グラフ内に負閉路があるか O(1)
fw.state(s,t);           // State: unreachable / finite / negative_infinity O(1)
fw.distance(s,t);        // optional<LL>: 有限の最短距離、それ以外はnullopt O(1)
fw.path(s,t);            // optional<vl>: 両端を含む最短路の頂点列 O(K)時間・領域、有限でなければnullopt O(1)

基本の関数
Graph g(4);
g[0]={{1,5},{2,12}};
g[1]={{2,-2}};
WarshallFloyd fw(g);
assert(fw.distance(0,2)==3);
assert((fw.path(0,2)==vl{0,1,2}));
assert(fw.state(0,3)==WarshallFloyd::State::unreachable);
fw.add_edge(2,1,1);
assert(fw.has_negative_cycle());
assert(fw.state(0,2)==WarshallFloyd::State::negative_infinity);
assert(!fw.distance(0,2) && fw.distance(0,0)==0);
*/
