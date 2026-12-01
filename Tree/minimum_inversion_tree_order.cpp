struct MinimumInversionTreeOrderResult {
    __int128 cost;
    vector<int> order;
};

MinimumInversionTreeOrderResult minimum_inversion_tree_order(const vl& parent,const vl& c,const vl& d){
    if(parent.size()!=c.size()||c.size()!=d.size()||c.size()>size_t(INT_MAX/2))std::abort();
    const int n=parent.size();
    if(n==0)return {0,{}};
    struct Block { ll c,d; int id,version; };
    const auto lower=[](const Block& a,const Block& b){
        const ll da=(a.c==0&&a.d==0?1:a.d),db=(b.c==0&&b.d==0?1:b.d);
        const __int128 lhs=__int128(a.c)*db,rhs=__int128(b.c)*da;
        if(lhs!=rhs)return lhs<rhs;
        return a.id>b.id;
    };
    priority_queue<Block,vector<Block>,decltype(lower)> queue(lower);
    vector<int> representative(n),tail(n),next(n,-1),version(n),size(n,1),head(n);
    std::iota(representative.begin(),representative.end(),0);
    tail=head=representative;
    vl sum_c=c,sum_d=d;
    __int128 total_c=0,total_d=0;
    int root=-1;
    for(int v=0;v<n;++v){
        if(c[v]<0||d[v]<0)std::abort();
        total_c+=c[v];
        total_d+=d[v];
        if(parent[v]==-1){
            if(root>=0)std::abort();
            root=v;
        }else{
            if(parent[v]<0||parent[v]>=n||parent[v]==v)std::abort();
            queue.push({c[v],d[v],v,0});
        }
    }
    if(root<0||total_c>LLONG_MAX||total_d>LLONG_MAX)std::abort();
    const auto leader=[&](int v){
        while(representative[v]!=v){
            representative[v]=representative[representative[v]];
            v=representative[v];
        }
        return v;
    };
    __int128 cost=0;
    while(!queue.empty()){
        const auto [unused_c,unused_d,v,epoch]=queue.top();queue.pop();
        if(epoch!=version[v]||representative[v]!=v)continue;
        int above=leader(parent[head[v]]);
        if(above==v)std::abort();
        cost+=__int128(sum_d[above])*sum_c[v];
        next[tail[above]]=head[v];
        const int new_head=head[above],new_tail=tail[v];
        int merged=above,removed=v;
        if(size[merged]<size[removed])std::swap(merged,removed);
        sum_c[merged]+=sum_c[removed];
        sum_d[merged]+=sum_d[removed];
        size[merged]+=size[removed];
        representative[removed]=merged;
        head[merged]=new_head;
        tail[merged]=new_tail;
        ++version[merged];
        if(new_head!=root)queue.push({sum_c[merged],sum_d[merged],merged,version[merged]});
    }
    vector<int> order;
    order.reserve(n);
    for(int v=root;v!=-1;v=next[v])order.push_back(v);
    if(int(order.size())!=n)std::abort();
    return {cost,std::move(order)};
}

template<class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
MinimumInversionTreeOrderResult minimum_inversion_tree_order(const vector<vector<Entry>>& g,
    const vl& c,const vl& d,int root=0){
    if(g.empty())return minimum_inversion_tree_order(vl{},c,d);
    if(g.size()>size_t(INT_MAX/2)||root<0||root>=ll(g.size()))std::abort();
    const int n=g.size();
    vl parent(n,-2);
    vector<int> queue={root};
    parent[root]=-1;
    for(int i=0;i<int(queue.size());++i){
        const int u=queue[i];
        for(const auto& entry:g[u]){
            ll v;
            if constexpr(std::same_as<Entry,ll>)v=entry;
            else v=entry.first;
            if(v<0||v>=n)std::abort();
            if(v==parent[u])continue;
            if(parent[v]!=-2)std::abort();
            parent[v]=u;queue.push_back(v);
        }
    }
    if(int(queue.size())!=n)std::abort();
    return minimum_inversion_tree_order(parent,c,d);
}

/*
細かい注意点
0始まりの根付き木。親配列は根だけ-1。graph/Graph版は無向木で、辺は両方向に登録する。
c,dは非負で、それぞれの総和がLLONG_MAX以下。Graphの辺重みは使わない。
祖先が子孫より先に来る全順序のうち、先行頂点u・後続頂点vごとのd[u]*c[v]の総和を最小化する。
空入力は費用0・空順序。最小順序が複数ならいずれか1つを返す。

使える関数一覧
minimum_inversion_tree_order(parent,c,d); // MinimumInversionTreeOrderResult: 親配列版
minimum_inversion_tree_order(g,c,d,root=0); // MinimumInversionTreeOrderResult: graph/Graph版
result.cost;                                // __int128: 最小費用
result.order;                               // vector<int>: 最小費用を達成する頂点順
いずれも時間O(N log(N+2))、追加領域O(N)。

基本の関数
auto result=minimum_inversion_tree_order(vl{-1,0,0},vl{0,0,1},vl{0,1,0});
assert(result.cost==0&&(result.order==vector<int>{0,2,1}));
*/
