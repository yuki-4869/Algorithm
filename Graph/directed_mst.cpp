struct DirectedMSTResult {
    __int128 cost;
    vector<int> parent,edge_id;
};

namespace directed_mst_detail {
    struct Heap {
        struct Node { __int128 cost,lazy; int left,right,rank; };
        vector<Node> nodes;
        explicit Heap(const vector<tu>& edges):nodes(edges.size()+1){
            for(int i=0;i<int(edges.size());++i)nodes[i+1]={get<2>(edges[i]),0,0,0,1};
        }
        void add(int i,__int128 cost){
            if(i){nodes[i].cost+=cost;nodes[i].lazy+=cost;}
        }
        void push(int i){
            const auto lazy=nodes[i].lazy;
            if(lazy==0)return;
            add(nodes[i].left,lazy);
            add(nodes[i].right,lazy);
            nodes[i].lazy=0;
        }
        int meld(int a,int b){
            if(a==0||b==0)return a+b;
            if(nodes[b].cost<nodes[a].cost)std::swap(a,b);
            push(a);
            nodes[a].right=meld(nodes[a].right,b);
            if(nodes[nodes[a].left].rank<nodes[nodes[a].right].rank)std::swap(nodes[a].left,nodes[a].right);
            nodes[a].rank=nodes[nodes[a].right].rank+1;
            return a;
        }
        int pop(int i){push(i);return meld(nodes[i].left,nodes[i].right);}
    };
}

optional<DirectedMSTResult> directed_mst(int n,const vector<tu>& edges,int root){
    if(n<=0||n>INT_MAX/2||root<0||root>=n)std::abort();
    directed_mst_detail::Heap heap(edges);
    vector<int> best(2*n),representative(2*n),chosen(2*n,-1),seen(2*n,-2),position(2*n);
    vector<vector<int>> children(2*n);
    std::iota(representative.begin(),representative.end(),0);
    for(int i=0;i<int(edges.size());++i){
        auto [u,v,w]=edges[i];
        if(u<0||u>=n||v<0||v>=n)std::abort();
        if(u!=v&&v!=root)best[v]=heap.meld(best[v],i+1);
    }
    const auto leader=[&](int v){
        while(v!=representative[v]){
            representative[v]=representative[representative[v]];
            v=representative[v];
        }
        return v;
    };
    int group_count=n;
    seen[root]=-1;
    vector<int> path;
    for(int start=0;start<n;++start){
        int v=leader(start);
        path.clear();
        while(seen[v]==-2){
            seen[v]=start;
            position[v]=path.size();
            path.push_back(v);
            int from=-1;
            while(best[v]){
                int edge=best[v]-1;
                __int128 reduced=heap.nodes[best[v]].cost;
                best[v]=heap.pop(best[v]);
                from=leader(get<0>(edges[edge]));
                if(from==v){from=-1;continue;}
                chosen[v]=edge;
                heap.add(best[v],-reduced);
                break;
            }
            if(from==-1)return std::nullopt;
            if(seen[from]!=start){v=from;continue;}
            const int first=position[from];
            const int group=group_count++;
            for(int i=first;i<int(path.size());++i){
                const int child=path[i];
                representative[child]=group;
                children[group].push_back(child);
                best[group]=heap.meld(best[group],best[child]);
            }
            path.resize(first);
            v=group;
        }
    }
    vector<int> begin(group_count),end(group_count),stack;
    int timer=0;
    for(int v=0;v<group_count;++v)if(representative[v]==v){
        stack.push_back(v);
        while(!stack.empty()){
            int u=stack.back();stack.pop_back();
            if(u<0){end[~u]=timer;continue;}
            begin[u]=timer;
            if(u<n){end[u]=++timer;continue;}
            stack.push_back(~u);
            for(int child:children[u])stack.push_back(child);
        }
    }
    for(int v=group_count-1;v>=n;--v){
        const int edge=chosen[v];
        const int to=get<1>(edges[edge]);
        for(int child:children[v])if(begin[child]<=begin[to]&&begin[to]<end[child]){
            chosen[child]=edge;
            break;
        }
    }
    DirectedMSTResult result={0,vector<int>(n),vector<int>(chosen.begin(),chosen.begin()+n)};
    result.parent[root]=root;
    for(int v=0;v<n;++v)if(v!=root){
        const auto [u,to,weight]=edges[chosen[v]];
        result.parent[v]=u;
        result.cost+=weight;
    }
    return result;
}

template<class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
optional<DirectedMSTResult> directed_mst(const vector<vector<Entry>>& g,int root){
    vector<tu> edges;
    for(int u=0;u<int(g.size());++u)for(const auto& entry:g[u]){
        if constexpr(std::same_as<Entry,ll>)edges.emplace_back(u,entry,1);
        else edges.emplace_back(u,entry.first,entry.second);
    }
    return directed_mst(g.size(),edges,root);
}

/*
細かい注意点
有向グラフ、頂点は0始まり。負の辺、平行辺、自己ループも入力可。graphの重みは1。
根から全頂点に到達する最小費用の有向全域木。存在しなければnullopt。
costは__int128。parent[root]=root、edge_id[root]=-1。
辺列版のedge_idは入力順。隣接リスト版は頂点0から各リストを順に走査した番号。
縮約に使うヒープは保留中の重み補正が0なら子への伝播を省く。

使える関数一覧
directed_mst(N,edges,root); // optional<DirectedMSTResult>: vector<tu>の有向全域木
directed_mst(g,root);       // optional<DirectedMSTResult>: graph/Graphの有向全域木
result.cost;               // __int128: 辺重みの総和
result.parent;             // vector<int>: 各頂点の親
result.edge_id;            // vector<int>: 各頂点への採用辺番号
いずれも時間O((N+M)log(M+2))、追加領域O(N+M)。

基本の関数
Graph g={{{1,4},{2,7}},{{2,-1}},{{1,-2}}};
auto tree=directed_mst(g,0);
assert(tree&&tree->cost==3&&tree->parent[2]==1);
*/
