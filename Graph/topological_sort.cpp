template<class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
optional<vl> topological_sort(const vector<vector<Entry>>& g,bool lexicographic=false){
    if(g.size()>size_t(INT_MAX))std::abort();
    const int n=g.size();
    auto destination=[](const Entry& edge)->ll{
        if constexpr(std::same_as<Entry,ll>)return edge;
        else return edge.first;
    };
    vector<size_t> indegree(n);
    for(const auto& row:g)for(const auto& edge:row){
        const ll to=destination(edge);
        if(to<0||to>=n)std::abort();
        ++indegree[to];
    }
    auto run=[&](auto ready)->optional<vl>{
        vl order;
        order.reserve(n);
        for(int v=0;v<n;++v)if(indegree[v]==0)ready.push(v);
        while(!ready.empty()){
            int v;
            if constexpr(requires {ready.top();})v=ready.top();
            else v=ready.front();
            ready.pop();order.push_back(v);
            for(const auto& edge:g[v]){
                const int to=destination(edge);
                if(--indegree[to]==0)ready.push(to);
            }
        }
        if(order.size()!=g.size())return nullopt;
        return order;
    };
    if(lexicographic)return run(priority_queue<int,vector<int>,greater<int>>{});
    return run(queue<int>{});
}

/*
細かい注意点
0-indexedの有向グラフ。graph/Graphを直接渡す。Graphでは重みを使わない。
多重辺と自己ループを扱う。閉路があればnullopt。頂点0個のDAGは空のvlを返す。

使える関数一覧
topological_sort(g,lexicographic=false); // optional<vl>: トポロジカル順序、trueなら辞書順最小
通常O(N+M)、辞書順最小O(M+N log(N+2))、追加領域O(N)。

基本の関数
graph g={{2},{2},{}};
assert((topological_sort(g,true)==vl{0,1,2}));
assert(!topological_sort(graph{{1},{0}}));
*/
