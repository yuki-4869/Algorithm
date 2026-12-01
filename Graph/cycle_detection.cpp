struct GraphCycle {
    vector<int> vertices,edge_ids;
};

namespace cycle_detection_detail {
    template<bool directed>
    optional<GraphCycle> find_cycle(int n,const vector<pair<int,int>>& edges){
        if(n<0||edges.size()>size_t(INT_MAX))std::abort();
        vector<size_t> offset(static_cast<size_t>(n)+1);
        for(int i=0;i<int(edges.size());++i){
            auto [u,v]=edges[i];
            if(u<0||u>=n||v<0||v>=n)std::abort();
            ++offset[u+1];
            if constexpr(!directed)++offset[v+1];
        }
        std::partial_sum(offset.begin(),offset.end(),offset.begin());
        vector<pair<int,int>> adj(offset.back());
        auto next=offset;
        for(int i=0;i<int(edges.size());++i){
            auto [u,v]=edges[i];
            adj[next[u]++]={v,i};
            if constexpr(!directed)adj[next[v]++]={u,i};
        }
        next=offset;
        vector<char> state(n,0);
        vector<int> parent(n,-1),parent_edge(n,-1),stack;
        for(int s=0;s<n;++s){
            if(state[s])continue;
            state[s]=1;stack.push_back(s);
            while(!stack.empty()){
                int u=stack.back();
                if(next[u]==offset[u+1]){
                    state[u]=2;stack.pop_back();continue;
                }
                auto [v,e]=adj[next[u]++];
                if constexpr(!directed){if(e==parent_edge[u])continue;}
                if(state[v]==2)continue;
                if(state[v]==1){
                    GraphCycle result;
                    for(int w=u;w!=v;w=parent[w]){
                        result.vertices.push_back(w);
                        result.edge_ids.push_back(parent_edge[w]);
                    }
                    result.vertices.push_back(v);
                    reverse(result.vertices.begin(),result.vertices.end());
                    reverse(result.edge_ids.begin(),result.edge_ids.end());
                    result.edge_ids.push_back(e);
                    return result;
                }
                parent[v]=u;parent_edge[v]=e;
                state[v]=1;stack.push_back(v);
            }
        }
        return nullopt;
    }
}

inline optional<GraphCycle> directed_cycle(int n,const vector<pair<int,int>>& edges){
    return cycle_detection_detail::find_cycle<true>(n,edges);
}
inline optional<GraphCycle> undirected_cycle(int n,const vector<pair<int,int>>& edges){
    return cycle_detection_detail::find_cycle<false>(n,edges);
}

/*
細かい注意点
頂点と辺IDは0始まり。edgesは入力順、無向辺は1回だけ登録。多重辺・自己ループ・非連結グラフにも対応。
閉路がなければnullopt。閉路があればedge_ids[i]はvertices[i]からvertices[(i+1)%L]へ進む辺。

使える関数一覧
directed_cycle(n,edges);   // optional<GraphCycle>: 有向閉路を1個復元 O(N+M)
undirected_cycle(n,edges); // optional<GraphCycle>: 無向閉路を1個復元 O(N+M)
result->vertices;         // vector<int>: 閉路順の頂点
result->edge_ids;         // vector<int>: 閉路順の入力辺ID

基本の関数
vector<pair<int,int>> edges={{0,1},{1,2},{2,0}};
auto result=directed_cycle(3,edges);
if(!result||result->edge_ids!=vector<int>{0,1,2})std::abort();
*/
