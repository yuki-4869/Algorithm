vector<ll> EulerTrail(ll n,vector<pair<ll,ll>> e,bool directed=false){
    if(n<=0)std::abort();
    const size_t m=e.size();
    vector<size_t> offset(static_cast<size_t>(n)+1);
    vector<ll> balance(directed?n:0);
    for(auto [a,b]:e){
        if(a<0||a>=n||b<0||b>=n)std::abort();
        ++offset[a+1];
        if(directed){++balance[a];--balance[b];}
        else ++offset[b+1];
    }
    ll first=-1,start=-1;
    if(directed){
        ll st=0,en=0;
        for(ll v=0;v<n;++v){
            if(first==-1&&offset[v+1]!=0)first=v;
            if(balance[v]==1){start=v;++st;}
            else if(balance[v]==-1)++en;
            else if(balance[v]!=0)return {};
        }
        if(st!=en||st>1)return {};
    }else{
        int odd=0;
        for(ll v=0;v<n;++v){
            if(first==-1&&offset[v+1]!=0)first=v;
            if(offset[v+1]&1){
                if(odd==0)start=v;
                if(++odd>2)return {};
            }
        }
        if(odd==1)return {};
    }
    if(start==-1)start=max(0LL,first);
    partial_sum(offset.begin(),offset.end(),offset.begin());
    vector<size_t> adjacent(offset.back());
    auto next=offset;
    for(size_t i=0;i<m;++i){
        auto [a,b]=e[i];
        adjacent[next[a]++]=directed?static_cast<size_t>(b):i;
        if(!directed)adjacent[next[b]++]=i;
    }
    copy(offset.begin(),offset.end(),next.begin());
    vector<unsigned char> used(directed?0:m);
    vector<ll> answer(m+1);
    size_t stack_size=1,remaining=m+1;
    answer[0]=start;
    while(stack_size!=0){
        const ll v=answer[stack_size-1];
        auto& i=next[v];
        if(!directed)while(i<offset[v+1]&&used[adjacent[i]])++i;
        if(i==offset[v+1]){
            --stack_size;
            answer[--remaining]=v;
        }else{
            const size_t item=adjacent[i++];
            if(directed){
                answer[stack_size++]=static_cast<ll>(item);
            }else{
                used[item]=1;
                auto [a,b]=e[item];
                answer[stack_size++]=a^b^v;
            }
        }
    }
    if(remaining!=0)return {};
    return answer;
}

template<class Entry>
    requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
std::vector<long long> EulerTrail(const std::vector<std::vector<Entry>>& adjacency,bool directed=false){
    if(adjacency.size()>static_cast<std::size_t>(INT_MAX))std::abort();
    const long long n=static_cast<long long>(adjacency.size());
    std::vector<std::pair<long long,long long>> edges;
    for(long long u=0;u<n;++u){
        bool unmatched_loop=false;
        for(const auto& entry:adjacency[u]){
            long long v;
            if constexpr(std::same_as<Entry,long long>)v=entry;
            else v=entry.first;
            if(v<0||v>=n)std::abort();
            if(directed||u<v||(u==v&&(unmatched_loop=!unmatched_loop)))edges.emplace_back(u,v);
        }
        if(unmatched_loop)std::abort();
    }
    return EulerTrail(n,std::move(edges),directed);
}

/*
細かい注意点
0-indexed、N>=1。辺はvector<pair<ll,ll>>。多重辺・自己ループにも対応。
全辺をちょうど1回通る頂点列を返す。存在しない場合は空配列。
有向/無向のオイラー閉路も同じ関数で得られる。

隣接リスト版はgraph/Graph。無向辺は両方向に登録する。Graphの辺重みは使わない。
自己ループは同じ行に2項目で1本。 directed=trueでは各隣接項目を有向辺1本とする。
探索中の頂点と確定した頂点列は、一つの配列を両端から使って格納する。

使える関数一覧
EulerTrail(N,edges);       // vector<ll>: 無向オイラー路 O(N+M)
EulerTrail(N,edges,true);  // vector<ll>: 有向オイラー路 O(N+M)

EulerTrail(g,directed=false); // graph/Graphから同じ操作。隣接リストの読み取りはO(N+M)

基本の関数
vector<pair<ll,ll>> edges={{0,1},{1,2},{2,0}};
auto path = EulerTrail(3,edges);              // 無向オイラー路
auto directed_path = EulerTrail(3,edges,true);// 有向オイラー路
*/
