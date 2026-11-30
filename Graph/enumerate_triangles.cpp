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

/*
細かい注意点
0始まりの単純無向グラフ。各辺を1回だけ登録する。三角形内の順序は次数・頂点番号の昇順。
列挙全体の順序には依存しないこと。入力の辺を列挙中に変更しない。

使える関数一覧
enumerate_triangles(n,edges,visit); // void: 全三角形でvisit(u,v,w)を1回呼ぶ
                                  // 時間O(N+M sqrt(M+1))+コールバック、領域O(N+M)

基本の関数
int triangles=0;
enumerate_triangles(4,{{0,1},{1,2},{2,0},{2,3}},[&](int,int,int){++triangles;});
if(triangles!=1)std::abort();
*/
