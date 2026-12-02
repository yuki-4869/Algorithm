inline vector<__int128> four_cycle_edge_counts(int n,const vector<pair<int,int>>& edges){
    if(n<0||edges.size()>size_t(INT_MAX))std::abort();
    const int m=edges.size();
    vector<array<int,3>> sorted;
    sorted.reserve(m);
    for(int id=0;id<m;++id){
        auto [u,v]=edges[id];
        if(u<0||u>=n||v<0||v>=n)std::abort();
        if(u==v)continue;
        if(u>v)swap(u,v);
        sorted.push_back({u,v,id});
    }
    sort(sorted.begin(),sorted.end());
    vector<vector<pair<int,int>>> g(n);
    vector<int> count,group(m,-1);
    for(int i=0;i<static_cast<int>(sorted.size());){
        const auto [u,v,first]=sorted[i];
        const int id=count.size();
        int j=i;
        while(j<static_cast<int>(sorted.size())&&sorted[j][0]==u&&sorted[j][1]==v)group[sorted[j++][2]]=id;
        count.push_back(j-i);
        g[u].emplace_back(v,id);g[v].emplace_back(u,id);
        i=j;
    }
    auto smaller=[&](int a,int b){return pair{g[a].size(),a}<pair{g[b].size(),b};};
    vector<uint64_t> paths(n);
    vector<__int128> answer(count.size());
    vector<int> touched;
    for(int u=0;u<n;++u){
        if(g[u].size()<2)continue;
        auto walk=[&](auto act){
            for(const auto [v,uv]:g[u])if(smaller(v,u))
                for(const auto [w,vw]:g[v])if(smaller(w,u))act(w,uv,vw);
        };
        bool shared=false;
        walk([&](int w,int uv,int vw){
            if(paths[w]==0)touched.push_back(w);
            else shared=true;
            paths[w]+=uint64_t(count[uv])*count[vw];
        });
        if(shared)walk([&](int w,int uv,int vw){
            const __int128 other=paths[w]-uint64_t(count[uv])*count[vw];
            answer[uv]+=other*count[vw];
            answer[vw]+=other*count[uv];
        });
        for(int w:touched)paths[w]=0;
        touched.clear();
    }
    vector<__int128> result(m);
    for(int i=0;i<m;++i)if(group[i]>=0)result[i]=answer[group[i]];
    return result;
}

template<class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pair<ll,ll>>)
vector<__int128> four_cycle_edge_counts(const vector<vector<Entry>>& g){
    if(g.size()>size_t(INT_MAX))std::abort();
    const int n=g.size();
    vector<pair<int,int>> edges;
    for(int u=0;u<n;++u)for(const auto& entry:g[u]){
        ll v;
        if constexpr(std::same_as<Entry,ll>)v=entry;
        else v=entry.first;
        if(v<0||v>=n)std::abort();
        if(u<v)edges.emplace_back(u,v);
    }
    return four_cycle_edge_counts(n,edges);
}

template<class... Args>
__int128 count_four_cycles(const Args&... args){
    const auto per_edge=four_cycle_edge_counts(args...);
    __int128 total=0;
    for(auto x:per_edge)total+=x;
    return total/4;
}

/*
細かい注意点
無向グラフ、頂点は0始まり。4頂点がすべて異なる4閉路を辺集合として数える。
多重辺は別々の選択、自己ループは0件。隣接リストの両方向を登録する。
隣接リストの出力順はu<vの項目を頂点uの昇順・行内順に読んだ順番。重みは使わない。
Mは元の辺数、Dは端点対が異なる無向辺数。計算結果には__int128を使う。
2辺の経路数は64ビット、閉路数の積と合計は128ビットで計算する。

使える関数一覧
four_cycle_edge_counts(N,edges); // vector<__int128>: 辺ごとの4閉路数 O(N+M log(M+2)+D sqrt(D))、領域O(N+M)
four_cycle_edge_counts(g);       // graph/Graphで同じ操作
count_four_cycles(N,edges);     // __int128: 4閉路の総数、同じ計算量
count_four_cycles(g);           // graph/Graphで同じ操作

基本の関数
graph g={{1,3},{0,2},{1,3},{2,0}};
assert(count_four_cycles(g)==1 && four_cycle_edge_counts(g)[0]==1);
*/
