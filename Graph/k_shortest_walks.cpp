namespace k_shortest_walks_detail {
    struct Heap {
        struct Node { __int128 delta; int to,left,right,rank; };
        vector<Node> nodes={{0,0,0,0,0}};
        int meld(int a,int b,bool persistent){
            if(a==0||b==0)return a+b;
            if(nodes[b].delta<nodes[a].delta)std::swap(a,b);
            if(persistent){
                const Node copy=nodes[a];
                a=nodes.size();
                nodes.push_back(copy);
            }
            const int right=meld(nodes[a].right,b,persistent);
            nodes[a].right=right;
            if(nodes[nodes[a].left].rank<nodes[right].rank)std::swap(nodes[a].left,nodes[a].right);
            nodes[a].rank=nodes[nodes[a].right].rank+1;
            return a;
        }
        int add(__int128 delta,int to){
            nodes.push_back({delta,to,0,0,1});
            return int(nodes.size())-1;
        }
    };
}

vector<__int128> k_shortest_walks(int n,const vector<tu>& edges,int source,int target,int k){
    if(n<=0||source<0||source>=n||target<0||target>=n||k<0)std::abort();
    if(k==0)return {};
    using Distance=__int128;
    using Candidate=pair<Distance,int>;
    constexpr Distance unreachable=Distance(1)<<120;
    struct Incoming{int from,index;ll weight;};
    vector<size_t> offsets(size_t(n)+1);
    for(int index=0;index<int(edges.size());++index){
        auto [u,v,w]=edges[index];
        if(u<0||u>=n||v<0||v>=n||w<0)std::abort();
        ++offsets[v+1];
    }
    std::partial_sum(offsets.begin(),offsets.end(),offsets.begin());
    vector<Incoming> incoming(edges.size());
    {
        auto next=offsets;
        for(int index=0;index<int(edges.size());++index){
            const auto [u,v,w]=edges[index];
            incoming[next[v]++]={int(u),index,w};
        }
    }
    vector<Distance> dist(n,unreachable);
    vector<int> parent_edge(n,-1),order;
    priority_queue<Candidate,vector<Candidate>,std::greater<Candidate>> queue;
    dist[target]=0;
    queue.emplace(0,target);
    while(!queue.empty()){
        auto [cost,v]=queue.top();queue.pop();
        if(cost!=dist[v])continue;
        if(k==1&&v==source)return {cost};
        order.push_back(v);
        for(size_t i=offsets[v];i<offsets[v+1];++i){
            const auto [u,index,weight]=incoming[i];
            const auto next=cost+weight;
            if(next>=dist[u])continue;
            dist[u]=next;
            parent_edge[u]=index;
            queue.emplace(next,u);
        }
    }
    if(dist[source]==unreachable)return {};
    vector<Distance> answer={dist[source]};
    k_shortest_walks_detail::Heap heap;
    vector<int> best(n);
    for(int index=0;index<int(edges.size());++index){
        auto [u,v,w]=edges[index];
        if(dist[u]==unreachable||dist[v]==unreachable||parent_edge[u]==index)continue;
        int extra=heap.add(w+dist[v]-dist[u],v);
        best[u]=heap.meld(best[u],extra,false);
    }
    for(int v:order)if(parent_edge[v]>=0){
        int parent=get<1>(edges[parent_edge[v]]);
        best[v]=heap.meld(best[v],best[parent],true);
    }
    const auto push=[&](int index,Distance prefix){
        if(index)queue.emplace(prefix+heap.nodes[index].delta,index);
    };
    push(best[source],0);
    while(int(answer.size())<k&&!queue.empty()){
        auto [extra,index]=queue.top();queue.pop();
        answer.push_back(dist[source]+extra);
        auto [delta,to,left,right,rank]=heap.nodes[index];
        push(left,extra-delta);
        push(right,extra-delta);
        push(best[to],extra);
    }
    return answer;
}

template<class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
vector<__int128> k_shortest_walks(const vector<vector<Entry>>& g,int source,int target,int k){
    vector<tu> edges;
    for(int u=0;u<int(g.size());++u)for(const auto& entry:g[u]){
        if constexpr(std::same_as<Entry,ll>)edges.emplace_back(u,entry,1);
        else edges.emplace_back(u,entry.first,entry.second);
    }
    return k_shortest_walks(g.size(),edges,source,target,k);
}

/*
細かい注意点
有向グラフ、頂点は0始まり、辺重みは非負。graphの各辺は重み1。
同じ長さでも異なるウォークをそれぞれ数える。頂点・辺の再訪も可能。
source==targetでは空ウォークを長さ0として含む。ウォークが足りなければ返す要素数はk未満。
距離は__int128。逆向きDijkstraと永続ヒープで列挙する。
逆向きの各辺を重みとともに連続領域に格納する。

使える関数一覧
k_shortest_walks(N,edges,s,t,k); // vector<__int128>: vector<tu>から長さを昇順に最大k件
k_shortest_walks(g,s,t,k);       // vector<__int128>: graph/Graphから長さを昇順に最大k件
いずれも時間O((N+M)log(M+2)+k log(k+2))、領域O(M+N log(M+2)+k)。

基本の関数
Graph g={{{1,2},{1,5}},{}};
auto lengths=k_shortest_walks(g,0,1,3);
assert((lengths==vector<__int128>{2,5}));
*/
