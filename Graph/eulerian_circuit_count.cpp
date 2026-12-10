template<class Field=mint>
Field eulerian_circuit_count(int n,const vp& edges){
    if(n<0)std::abort();
    if(edges.empty())return Field(1);
    vector<int> in_degree(n),out_degree(n),id(n,-1);
    for(auto [u,v]:edges){
        if(u<0||u>=n||v<0||v>=n)std::abort();
        ++out_degree[u];
        ++in_degree[v];
    }
    Field factor=1;
    int count=0;
    for(int v=0;v<n;++v){
        if(in_degree[v]!=out_degree[v])return Field(0);
        if(out_degree[v]==0)continue;
        id[v]=count++;
        for(int i=2;i<out_degree[v];++i)factor*=Field(i);
    }
    if(static_cast<size_t>(count)==edges.size()){
        vector<int> successor(count);
        for(auto [u,v]:edges)successor[id[u]]=id[v];
        int length=0,v=0;
        do{v=successor[v];++length;}while(v!=0);
        return Field(length==count);
    }
    vp active;
    active.reserve(edges.size());
    for(auto [u,v]:edges)active.emplace_back(id[u],id[v]);
    return factor*spanning_tree_count<Field>(count,active,id[edges.front().first],
        SpanningTreeDirection::toward_root);
}

template<class Field=mint,class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
Field eulerian_circuit_count(const vector<vector<Entry>>& g){
    vp edges;
    for(int u=0;u<int(g.size());++u)for(const auto& entry:g[u]){
        if constexpr(std::same_as<Entry,ll>)edges.emplace_back(u,entry);
        else edges.emplace_back(u,entry.first);
    }
    return eulerian_circuit_count<Field>(g.size(),edges);
}

/*
細かい注意点
matrix_det_inverse.cpp、spanning_tree_count.cppをこの順に先に貼る。Fieldは素数法modintなどの体。
頂点は0始まり。有向多重辺と自己ループは辺ごとに区別し、Graphの重みは使わない。
巡回シフトを同一視する。辺が0本のときは空の閉路1通り。
孤立頂点を除いたV頂点に行列木定理とBEST定理を用いる。

使える関数一覧
eulerian_circuit_count<Field>(N,edges); // Field: vpで与えた有向グラフのオイラー閉路数
eulerian_circuit_count<Field>(g);       // Field: graph/Graphで与えた有向グラフのオイラー閉路数
Fieldの既定はmint。両方とも時間O(N+M+V^3)、追加領域O(N+M+V^2)。

基本の関数
graph g={{1,1},{0,0},{}};
assert(eulerian_circuit_count(g)==2);
*/
