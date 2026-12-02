template<class F>
void enumerate_cliques(int n,const vector<pair<int,int>>& edges,F visit){
    if(n<0||edges.size()>size_t(INT_MAX))std::abort();
    vector<vector<int>> g(n);
    for(const auto [u,v]:edges){
        if(u<0||u>=n||v<0||v>=n||u==v)std::abort();
        g[u].push_back(v);g[v].push_back(u);
    }
    vector<int> degree(n),position(n),vertices(n),start(n);
    for(int u=0;u<n;++u){
        auto& row=g[u];
        sort(row.begin(),row.end());row.erase(unique(row.begin(),row.end()),row.end());
        degree[u]=row.size();
        ++start[degree[u]];
    }
    std::exclusive_scan(start.begin(),start.end(),start.begin(),0);
    auto next_position=start;
    for(int u=0;u<n;++u){
        position[u]=next_position[degree[u]]++;
        vertices[position[u]]=u;
    }
    for(int i=0;i<n;++i){
        const int u=vertices[i];
        for(int v:g[u])if(degree[v]>degree[u]){
            const int first=start[degree[v]]++;
            const int w=vertices[first];
            std::swap(vertices[first],vertices[position[v]]);
            position[w]=position[v];
            position[v]=first;
            --degree[v];
        }
    }
    size_t width=0;
    for(int u=0;u<n;++u){
        auto& row=g[u];
        row.erase(remove_if(row.begin(),row.end(),[&](int v){return position[v]<position[u];}),row.end());
        width=max(width,row.size());
    }
    vector<int> clique;
    clique.reserve(width+1);
    vector<vector<int>> scratch(width+1);
    auto extend=[&](auto&& self,int u,const vector<int>& candidates)->void{
        clique.push_back(u);
        visit(std::span<const int>(clique));
        if(!candidates.empty()){
            auto& next=scratch[clique.size()-1];
            for(int v:candidates){
                next.clear();
                set_intersection(candidates.begin(),candidates.end(),g[v].begin(),g[v].end(),std::back_inserter(next));
                self(self,v,next);
            }
        }
        clique.pop_back();
    };
    for(int u:vertices)extend(extend,u,g[u]);
}

template<class Entry,class F>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pair<ll,ll>>)
void enumerate_cliques(const vector<vector<Entry>>& g,F visit){
    if(g.size()>size_t(INT_MAX))std::abort();
    const int n=g.size();
    vector<pair<int,int>> edges;
    for(int u=0;u<n;++u)for(const auto& entry:g[u]){
        ll v;
        if constexpr(std::same_as<Entry,ll>)v=entry;
        else v=entry.first;
        if(v<0||v>=n||u==v)std::abort();
        if(u<v)edges.emplace_back(u,v);
    }
    enumerate_cliques(n,edges,std::move(visit));
}

/*
細かい注意点
0始まりの無向グラフ。自己ループは不可。平行辺は1本として扱う。
隣接リストは両方向に登録し、Graphの重みは使わない。
空でないクリークを1回ずつ列挙する。列挙順は未規定。コールバックのspanを保持しない。
N頂点M辺、退化度D、出力数C。コールバックを除く時間はO(N+M log M+C+DC)。
領域O(N+M+D^2)。密グラフではクリークの個数自体が指数的に増える。
次数バケットで退化順を求め、候補列の作業領域を再帰の深さごとに再利用する。

使える関数一覧
enumerate_cliques(N,edges,visit); // vector<pair<int,int>>の辺からクリークごとにvisit(span<const int>)
enumerate_cliques(g,visit);       // graph/Graphから同じ操作

基本の関数
graph g={{1,2},{0,2},{0,1}};
int count=0;
enumerate_cliques(g,[&](std::span<const int>){++count;});
assert(count==7);
*/
