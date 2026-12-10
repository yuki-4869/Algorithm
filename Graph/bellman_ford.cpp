class BellmanFord {
public:
    enum class State { unreachable, finite, negative_infinity };

private:
    static constexpr LL unvisited_ = LL(1)<<126;
    vector<LL> distances_;
    vb negative_;
    vl parent_;

public:
    BellmanFord(const Graph& g,ll source){
        if(g.size()>static_cast<size_t>(INT_MAX))std::abort();
        const ll n=static_cast<ll>(g.size());
        if(source<0||source>=n)std::abort();
        size_t edge_count=0;
        for(ll u=0;u<n;++u){
            if(g[u].size()>static_cast<size_t>(INT_MAX)-edge_count)std::abort();
            edge_count+=g[u].size();
            for(const auto& edge:g[u])if(edge.first<0||edge.first>=n)std::abort();
        }
        distances_.assign(n,unvisited_);
        negative_.assign(n,false);
        parent_.assign(n,-1);
        distances_[source]=0;
        vl active={source},next_active;
        vector<char> queued(n);
        for(ll pass=1;pass<n&&!active.empty();++pass){
            next_active.clear();
            for(ll u:active){
                for(auto [v,weight]:g[u]){
                    const LL next=distances_[u]+weight;
                    if(next>=distances_[v])continue;
                    distances_[v]=next;
                    if(!queued[v]){
                        queued[v]=true;
                        next_active.push_back(v);
                    }
                }
            }
            for(ll v:next_active)queued[v]=false;
            active.swap(next_active);
        }
        vl queue;
        for(ll u:active){
            for(auto [v,weight]:g[u]){
                if(negative_[v]||distances_[u]+weight>=distances_[v])continue;
                negative_[v]=true;
                queue.push_back(v);
            }
        }
        for(size_t i=0;i<queue.size();++i){
            for(const auto& [v,weight]:g[queue[i]]){
                if(negative_[v])continue;
                negative_[v]=true;
                queue.push_back(v);
            }
        }
        if(negative_[source])return;
        queue.clear();
        queue.push_back(source);
        parent_[source]=source;
        for(size_t i=0;i<queue.size();++i){
            const ll u=queue[i];
            for(auto [v,weight]:g[u]){
                if(negative_[v]||parent_[v]!=-1||distances_[u]+weight!=distances_[v])continue;
                parent_[v]=u;
                queue.push_back(v);
            }
        }
    }

    State state(ll vertex) const{
        if(vertex<0||vertex>=static_cast<ll>(distances_.size()))std::abort();
        if(negative_[vertex])return State::negative_infinity;
        return distances_[vertex]==unvisited_?State::unreachable:State::finite;
    }

    optional<LL> distance(ll vertex) const{
        if(state(vertex)!=State::finite)return nullopt;
        return distances_[vertex];
    }

    optional<vl> path(ll vertex) const{
        if(state(vertex)!=State::finite)return nullopt;
        vl route={vertex};
        while(vertex!=parent_[vertex]){
            vertex=parent_[vertex];
            route.push_back(vertex);
        }
        reverse(route.begin(),route.end());
        return route;
    }
};

/*
細かい注意点
0-indexedの重み付き有向グラフGraphを使う。g[u]の{v,w}はuからvへの重みwの辺。
頂点数は1以上、頂点数・辺数はINT_MAX以下。始点・行き先・照会の頂点番号が範囲外ならメッセージなしで停止。
自己ループ・多重辺とllの全重み範囲に対応。最短距離はLL。始点から到達できる負閉路の影響だけを伝播する。
追加includeやACLへの依存はない。経路の隣り合う頂点を結ぶ多重辺は最小重みの辺を選べる。

使える関数一覧
BellmanFord bf(g,source); // Graphから単一始点の結果を構築、時間O(N+NM)、追加領域O(N)
bf.state(v);              // State: unreachable / finite / negative_infinity、O(1)時間・領域
bf.distance(v);           // optional<LL>: 有限距離、未到達・下限なしはnullopt、O(1)時間・領域
bf.path(v);               // optional<vl>: 始点とvを含む最短路の頂点列、未到達・下限なしはnullopt。K頂点でO(K)時間・領域

基本の関数
Graph g(5);
g[0]={{1,4},{2,1}};
g[1]={{3,-8}};
g[2]={{2,-1}};
BellmanFord bf(g,0);
assert(bf.distance(3)==-4);
assert((bf.path(3)==vl{0,1,3}));
assert(bf.state(2)==BellmanFord::State::negative_infinity);
assert(bf.state(4)==BellmanFord::State::unreachable);
*/
