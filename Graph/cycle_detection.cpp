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

namespace cycle_detection_detail {
    template<class Entry>
    std::vector<std::pair<int,int>> read(const std::vector<std::vector<Entry>>& adjacency,bool directed){
        if(adjacency.size()>static_cast<std::size_t>(INT_MAX))std::abort();
        const int n=static_cast<int>(adjacency.size());
        std::vector<std::pair<int,int>> edges;
        for(int u=0;u<n;++u){
            bool unmatched_loop=false;
            for(const auto& entry:adjacency[u]){
                long long v;
                if constexpr(std::same_as<Entry,long long>)v=entry;
                else v=entry.first;
                if(v<0||v>=n)std::abort();
                if(directed||u<v||(u==v&&(unmatched_loop=!unmatched_loop)))edges.emplace_back(u,static_cast<int>(v));
            }
            if(unmatched_loop)std::abort();
        }
        return edges;
    }
}
template<class Entry>
    requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
std::optional<GraphCycle> directed_cycle(const std::vector<std::vector<Entry>>& adjacency){
    auto edges=cycle_detection_detail::read(adjacency,true);
    return directed_cycle(static_cast<int>(adjacency.size()),edges);
}
template<class Entry>
    requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
std::optional<GraphCycle> undirected_cycle(const std::vector<std::vector<Entry>>& adjacency){
    auto edges=cycle_detection_detail::read(adjacency,false);
    return undirected_cycle(static_cast<int>(adjacency.size()),edges);
}

/*
細かい注意点
頂点と辺IDは0始まり。edgesは入力順、無向辺は1回だけ登録。多重辺・自己ループ・非連結グラフにも対応。
閉路がなければnullopt。閉路があればedge_ids[i]はvertices[i]からvertices[(i+1)%L]へ進む辺。

graph/Graphの隣接リストを使用できる。Graphの重みは使わない。
有向では各隣接項目が1辺。無向辺は両方向に登録し、自己ループ1本は同じ行に2項目。
辺番号は採用する隣接項目を頂点順・行内順に読んだ順。無向ではu<vの項目と各自己ループの先頭を採用する。

使える関数一覧
directed_cycle(n,edges);   // optional<GraphCycle>: 有向閉路を1個復元 O(N+M)
undirected_cycle(n,edges); // optional<GraphCycle>: 無向閉路を1個復元 O(N+M)
result->vertices;         // vector<int>: 閉路順の頂点
result->edge_ids;         // vector<int>: 閉路順の入力辺ID

directed_cycle(g), undirected_cycle(g); // graph/Graphから閉路を復元 O(N+M)

基本の関数
vector<pair<int,int>> edges={{0,1},{1,2},{2,0}};
auto result=directed_cycle(3,edges);
if(!result||result->edge_ids!=vector<int>{0,1,2})std::abort();
*/
