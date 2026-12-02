struct BiconnectedResult {
    vector<vector<int>> blocks;
    vector<vector<int>> block_edges;
    vector<int> edge_component;
    vector<bool> is_cut_vertex;

    graph block_cut_tree()const{
        const size_t n=is_cut_vertex.size();
        graph tree(n+blocks.size());
        for(size_t k=0;k<blocks.size();++k){
            auto& adjacent=tree[n+k];
            adjacent.assign(blocks[k].begin(),blocks[k].end());
            for(int u:blocks[k])tree[u].push_back(n+k);
        }
        return tree;
    }
};

inline BiconnectedResult biconnected_components(int n,const vector<pair<int,int>>& edges){
    if(n<0||edges.size()>static_cast<size_t>(INT_MAX-n))std::abort();
    BiconnectedResult out;
    out.edge_component.resize(edges.size());
    out.is_cut_vertex.resize(n);
    vector<size_t> offset(size_t(n)+1);
    for(int id=0;id<static_cast<int>(edges.size());++id){
        const auto [u,v]=edges[id];
        if(u<0||u>=n||v<0||v>=n||u==v)std::abort();
        ++offset[u+1];++offset[v+1];
    }
    std::partial_sum(offset.begin(),offset.end(),offset.begin());
    vector<pair<int,int>> adjacent(offset.back());
    auto next=offset;
    for(int id=0;id<static_cast<int>(edges.size());++id){
        const auto [u,v]=edges[id];
        adjacent[next[u]++]={v,id};
        adjacent[next[v]++]={u,id};
    }
    next=offset;
    vector<int> order(n,-1),low(n),parent(n,-1),parent_edge(n,-1),children(n),seen_block(n,-1);
    vector<int> vertices,pending;
    int timer=0;
    auto append_block=[&](int last){
        const int component=out.blocks.size();
        auto& block=out.blocks.emplace_back();
        auto& member_edges=out.block_edges.emplace_back();
        int id;
        do{
            id=pending.back();pending.pop_back();
            member_edges.push_back(id);out.edge_component[id]=component;
            const auto [u,v]=edges[id];
            if(seen_block[u]!=component){seen_block[u]=component;block.push_back(u);}
            if(seen_block[v]!=component){seen_block[v]=component;block.push_back(v);}
        }while(id!=last);
    };
    for(int root=0;root<n;++root)if(order[root]<0){
        order[root]=low[root]=timer++;
        if(offset[root]==offset[root+1]){
            out.blocks.push_back({root});out.block_edges.emplace_back();continue;
        }
        vertices.push_back(root);
        while(!vertices.empty()){
            const int u=vertices.back();
            if(next[u]<offset[u+1]){
                const auto [v,id]=adjacent[next[u]++];
                if(id==parent_edge[u])continue;
                if(order[v]<0){
                    parent[v]=u;parent_edge[v]=id;++children[u];
                    order[v]=low[v]=timer++;
                    pending.push_back(id);vertices.push_back(v);
                }else if(order[v]<order[u]){
                    low[u]=min(low[u],order[v]);pending.push_back(id);
                }
            }else{
                vertices.pop_back();
                const int p=parent[u];
                if(p<0)continue;
                low[p]=min(low[p],low[u]);
                if(low[u]>=order[p]){
                    if(p!=root)out.is_cut_vertex[p]=true;
                    append_block(parent_edge[u]);
                }
            }
        }
        out.is_cut_vertex[root]=children[root]>1;
    }
    return out;
}

template<class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pair<ll,ll>>)
BiconnectedResult biconnected_components(const vector<vector<Entry>>& g){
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
    return biconnected_components(n,edges);
}

/*
細かい注意点
無向グラフ、頂点・辺は0始まり。自己ループは不可。多重辺と孤立頂点を扱える。
隣接リストでは各無向辺を両方向に登録する。Graphの重みは使わない。
隣接リスト版の辺番号は小さい端点側の行を頂点順・行内順に読んだ順番。
橋は2頂点の成分、孤立頂点は1頂点の成分になる。関節点は複数の成分に現れる。
Block-Cut Treeでは元の頂点が0..N-1、成分ノードがN..N+K-1。
DFSで使う無向辺を頂点ごとに連続領域に置く。

使える関数一覧
biconnected_components(N,edges);  // BiconnectedResult: vector<pair<int,int>>の辺から分解 O(N+M)
biconnected_components(g);        // graph/Graphの隣接リストから分解 O(N+M)
result.blocks, result.block_edges; // 各成分の頂点・辺番号
result.edge_component, result.is_cut_vertex; // 各辺の成分番号と各頂点の関節点判定
result.block_cut_tree();           // graph: 成分と元の頂点の接続を表す森 O(N+M)

基本の関数
graph g={{1,2},{0,2},{0,1,3},{2}};
auto result=biconnected_components(g);
assert(result.blocks.size()==2 && result.is_cut_vertex[2]);
*/
