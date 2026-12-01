std::vector<std::vector<int>> complement_components(int n, const std::vector<std::pair<int,int>>& edges) {
    if (n < 0) std::abort();
    std::vector<std::size_t> offset(static_cast<std::size_t>(n)+1);
    for (auto [u,v] : edges) {
        if (u < 0 || v < 0 || u >= n || v >= n) std::abort();
        if (u != v) {
            ++offset[u+1];
            ++offset[v+1];
        }
    }
    std::partial_sum(offset.begin(),offset.end(),offset.begin());
    std::vector<int> adj(offset.back());
    {
        auto cursor = offset;
        for (auto [u,v] : edges) if (u != v) {
            adj[cursor[u]++] = v;
            adj[cursor[v]++] = u;
        }
    }
    std::vector<int> next(n), blocked(n,-1);
    std::iota(next.begin(),next.end(),1);
    int head = 0;
    std::vector<std::vector<int>> result;
    while (head != n) {
        result.push_back({head});
        head = next[head];
        auto& component = result.back();
        for (std::size_t i = 0; i < component.size() && head != n; ++i) {
            const int u = component[i];
            for (std::size_t j = offset[u]; j < offset[u+1]; ++j) blocked[adj[j]] = u;
            int* link = &head;
            while (*link != n) {
                const int v = *link;
                if (blocked[v] == u) link = &next[v];
                else {
                    *link = next[v];
                    component.push_back(v);
                }
            }
        }
    }
    return result;
}

template<class Entry>
    requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
std::vector<std::vector<int>> complement_components(const std::vector<std::vector<Entry>>& adjacency){
    if(adjacency.size()>static_cast<std::size_t>(INT_MAX))std::abort();
    const int n=static_cast<int>(adjacency.size());
    std::vector<std::pair<int,int>> edges;
    for(int u=0;u<n;++u){
        for(const auto& entry:adjacency[u]){
            long long v;
            if constexpr(std::same_as<Entry,long long>)v=entry;
            else v=entry.first;
            if(v<0||v>=n)std::abort();
            if(u<v)edges.emplace_back(u,static_cast<int>(v));
        }
    }
    return complement_components(n,edges);
}

/*
細かい注意点
頂点は0始まり。入力は元の無向グラフの辺。自己ループは無視し、多重辺も許す。
補グラフを明示的に構築せず、未確定頂点を連結リストで管理する。
未確定頂点がなくなった時点で探索を終える。

隣接リスト版はgraph/Graph。無向辺は両方向に登録する。Graphの辺重みは使わない。
自己ループは無視する。

使える関数一覧
complement_components(n,edges); // vector<vector<int>>: 補グラフの各連結成分 O(N+M) 時間・領域

complement_components(g); // graph/Graphから同じ操作。隣接リストの読み取りはO(N+M)

基本の関数
auto components=complement_components(3,{{0,1},{0,2}});
if(components!=std::vector<std::vector<int>>{{0},{1,2}})std::abort();
*/
