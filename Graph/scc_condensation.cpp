struct SCCResult {
    ll K;
    vl cmp;

    vector<vl> groups;

    graph dag;
    graph rdag;

    vl indeg;
    vl outdeg;

    vb cyclic;

    bool same(ll u, ll v) const {
        return cmp[u] == cmp[v];
    }

    ll size(ll c) const {
        return groups[c].size();
    }

    vl sources() const {
        vl res;
        rep(c,K){
            if(indeg[c] == 0) res.pb(c);
        }
        return res;
    }

    vl sinks() const {
        vl res;
        rep(c,K){
            if(outdeg[c] == 0) res.pb(c);
        }
        return res;
    }

    bool in_cycle(ll v) const {
        return cyclic[cmp[v]];
    }

    bool has_cycle() const {
        for(bool x : cyclic){
            if(x) return true;
        }
        return false;
    }
};

struct WeightedSCCResult : SCCResult {
    vb nonzero_cycle;

    bool has_nonzero_cycle() const {
        for(bool x : nonzero_cycle){
            if(x) return true;
        }
        return false;
    }
};

namespace scc_condensation_detail {
inline ll destination(ll v) { return v; }
inline ll destination(const std::pair<ll,ll>& edge) { return edge.first; }

template<class Adjacency>
SCCResult decompose(const Adjacency& g){
    const ll n = g.size();
    vector<size_t> offset(g.size()+1);
    rep(v,n){
        for(const auto& edge:g[v])++offset[destination(edge)+1];
    }
    partial_sum(offset.begin(),offset.end(),offset.begin());
    vl reverse_edges(offset.back());
    {
        auto cursor=offset;
        rep(v,n){
            for(const auto& edge:g[v])reverse_edges[cursor[destination(edge)]++]=v;
        }
    }

    vl order;
    order.reserve(n);

    vector<unsigned char> used(n);
    vector<pair<ll,size_t>> dfs_stack;

    rep(s,n){
        if(used[s]) continue;

        dfs_stack.emplace_back(s,0);

        used[s] = true;

        while(!dfs_stack.empty()){
            auto &[v,i] = dfs_stack.back();

            if(i == g[v].size()){
                order.pb(v);
                dfs_stack.pop_back();
                continue;
            }

            const ll to = destination(g[v][i++]);

            if(!used[to]){
                used[to] = true;
                dfs_stack.emplace_back(to,0);
            }
        }
    }

    vl cmp(n,-1);
    vector<vl> groups;
    vl stack;

    ll K = 0;

    for(ll i = n-1; i >= 0; i--){
        ll s = order[i];

        if(cmp[s] != -1) continue;

        groups.emplace_back();
        stack.push_back(s);
        cmp[s] = K;

        while(!stack.empty()){
            ll v = stack.back();
            stack.pop_back();

            groups[K].pb(v);

            for (size_t j=offset[v];j<offset[v+1];++j) {
                const ll to=reverse_edges[j];
                if(cmp[to] == -1){
                    cmp[to] = K;
                    stack.push_back(to);
                }
            }
        }

        K++;
    }

    graph dag(K), rdag(K);

    vl indeg(K,0);
    vl outdeg(K,0);

    vl seen(K,-1);
    vb cyclic(K,false);

    rep(c,K){
        cyclic[c] = groups[c].size() >= 2;
        for(auto v : groups[c]){
            for(const auto& edge : g[v]){
                const ll to = destination(edge), d = cmp[to];
                if(c == d){
                    if(v == to) cyclic[c] = true;
                    continue;
                }
                if(seen[d] == c) continue;

                seen[d] = c;

                dag[c].pb(d);
                rdag[d].pb(c);

                outdeg[c]++;
                indeg[d]++;
            }
        }
    }

    return {K,move(cmp),move(groups),move(dag),move(rdag),move(indeg),move(outdeg),move(cyclic)};
}
}

SCCResult SCCDecomposition(const graph& g){
    return scc_condensation_detail::decompose(g);
}

WeightedSCCResult SCCDecomposition(const Graph& g){
    WeightedSCCResult res;
    static_cast<SCCResult&>(res) = scc_condensation_detail::decompose(g);
    res.nonzero_cycle.assign(res.K,false);

    vector<__int128> potential(g.size());
    vector<unsigned char> seen(g.size());
    vl queue;

    rep(c,res.K){
        if(!res.cyclic[c])continue;
        ll root = res.groups[c][0];
        queue.clear();
        queue.push_back(root);
        seen[root] = true;

        for(size_t i=0;i<queue.size();++i){
            const ll v = queue[i];

            for(auto [to,w] : g[v]){
                if(res.cmp[to] != c) continue;
                __int128 next = potential[v] + (__int128)w;

                if(!seen[to]){
                    seen[to] = true;
                    potential[to] = next;
                    queue.push_back(to);
                }
                else if(potential[to] != next){
                    res.nonzero_cycle[c] = true;
                }
            }
        }
    }

    return res;
}

/*
細かい注意点
0-indexed、有向グラフ。無重みはgraph=vector<vector<ll>>。
重み付きはGraph=vector<vector<pair<ll,ll>>>で、辺は{行き先,重み}。重みはllの全範囲。
空グラフ・自己ループ・多重辺に対応。入力は変更しない。構築O(N+M)、メモリO(N+M)。
SCC番号は縮約DAGのトポロジカル順。異なる成分間の辺u->vではcmp[u]<cmp[v]。
縮約DAGの順方向DPは成分番号の昇順、逆方向は降順に処理できる。
cmpは頂点から成分番号、groupsは成分番号から頂点一覧。
重み付き版はWeightedSCCResultを返し、SCCResultの全フィールド・関数も使える。
nonzero_cycle[c]はSCC c に辺重みの総和が0でない有向閉路が存在するか。
正閉路・負閉路の区別はしない。SCC内部の辺だけを使い、__int128のポテンシャルで判定。
dag/rdagは重みを持たない縮約DAG。成分間の多重辺は従来どおり除去する。

使える関数一覧
auto scc = SCCDecomposition(g);  // graphならSCCResult、GraphならWeightedSCCResult O(N+M)

scc.K;                           // 強連結成分の個数
scc.cmp[v];                      // 頂点vが属するSCC番号
scc.same(u,v);                   // u,vが同じSCCか

scc.groups[c];                   // SCC c に属する頂点一覧
scc.size(c);                     // SCC c の頂点数

scc.dag;                         // SCCを縮約したDAG
scc.rdag;                        // 縮約DAGの逆グラフ
scc.indeg[c];                    // SCC c の入次数
scc.outdeg[c];                   // SCC c の出次数

scc.sources();                   // 入次数0のSCC一覧
scc.sinks();                     // 出次数0のSCC一覧

scc.cyclic[c];                   // SCC c が閉路を含むか
scc.in_cycle(v);                 // 頂点vが有向閉路上にあるか
scc.has_cycle();                 // グラフ全体に有向閉路があるか

重み付き版で追加される情報・関数
scc.nonzero_cycle[c];            // SCC c に非0閉路があるか O(1)
scc.has_nonzero_cycle();         // 全体に非0閉路があるか O(K)

基本の関数
graph g={{1},{0,2},{}};
auto scc = SCCDecomposition(g);
auto connected = scc.same(0,1);               // true
auto component = scc.cmp[2];                  // 1
auto sources = scc.sources();                 // 入次数0のSCC一覧
Graph weighted(3);
weighted[0]={{1,2}}; weighted[1]={{0,-1},{2,5}};
auto wscc = SCCDecomposition(weighted);
auto nonzero = wscc.nonzero_cycle[wscc.cmp[0]]; // true: 0 -> 1 -> 0 の重みの和は1
auto any_nonzero = wscc.has_nonzero_cycle();   // true
*/
