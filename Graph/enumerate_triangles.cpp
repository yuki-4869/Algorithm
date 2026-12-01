template<class F>
void enumerate_triangles(int n, const std::vector<std::pair<int,int>>& edges, F&& visit) {
    if (n < 0) std::abort();
    std::vector<std::size_t> degree(n);
    for (auto [u,v] : edges) {
        if (u < 0 || v < 0 || u >= n || v >= n || u == v) std::abort();
        ++degree[u];
        ++degree[v];
    }
    auto orient = [&](int& u,int& v) {
        if (std::pair{degree[u],u} > std::pair{degree[v],v}) std::swap(u,v);
    };
    std::vector<std::size_t> offset(static_cast<std::size_t>(n)+1);
    for (auto [u,v] : edges) {
        orient(u,v);
        ++offset[u+1];
    }
    std::partial_sum(offset.begin(),offset.end(),offset.begin());
    std::vector<int> out(edges.size());
    {
        auto cursor = offset;
        for (auto [u,v] : edges) {
            orient(u,v);
            out[cursor[u]++] = v;
        }
    }
    std::vector<int> mark(n,-1);
    for (int u = 0; u < n; ++u) {
        if (offset[u+1]-offset[u] < 2) continue;
        for (std::size_t i = offset[u]; i < offset[u+1]; ++i) mark[out[i]] = u;
        for (std::size_t i = offset[u]; i < offset[u+1]; ++i) {
            const int v = out[i];
            for (std::size_t j = offset[v]; j < offset[v+1]; ++j) {
                const int w = out[j];
                if (mark[w] == u) visit(u,v,w);
            }
        }
    }
}

template<class Entry,class F>
    requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
void enumerate_triangles(const std::vector<std::vector<Entry>>& adjacency,F&& visit){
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
    return enumerate_triangles(n,edges,std::forward<F>(visit));
}

/*
細かい注意点
0始まりの単純無向グラフ。各辺を1回だけ登録する。三角形内の順序は次数・頂点番号の昇順。
列挙全体の順序には依存しないこと。入力の辺を列挙中に変更しない。
向き付け後の出次数が2未満の頂点からは列挙しない。

隣接リスト版はgraph/Graph。無向辺は両方向に登録する。Graphの辺重みは使わない。
自己ループは無視する。

使える関数一覧
enumerate_triangles(n,edges,visit); // void: 全三角形でvisit(u,v,w)を1回呼ぶ
                                  // 時間O(N+M sqrt(M+1))+コールバック、領域O(N+M)

enumerate_triangles(g,visit); // graph/Graphから同じ操作。隣接リストの読み取りはO(N+M)

基本の関数
int triangles=0;
enumerate_triangles(4,{{0,1},{1,2},{2,0},{2,3}},[&](int,int,int){++triangles;});
if(triangles!=1)std::abort();
*/
