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
        adjacent[next[a]++]=i;
        if(!directed)adjacent[next[b]++]=i;
    }
    copy(offset.begin(),offset.end(),next.begin());
    vector<unsigned char> used(directed?0:m);
    vector<ll> stack,answer;
    stack.reserve(m+1);
    answer.reserve(m+1);
    stack.push_back(start);
    while(!stack.empty()){
        const ll v=stack.back();
        auto& i=next[v];
        if(!directed)while(i<offset[v+1]&&used[adjacent[i]])++i;
        if(i==offset[v+1]){
            answer.push_back(v);
            stack.pop_back();
        }else{
            const size_t edge=adjacent[i++];
            if(!directed)used[edge]=1;
            auto [a,b]=e[edge];
            stack.push_back(a^b^v);
        }
    }
    if(answer.size()!=m+1)return {};
    reverse(answer.begin(),answer.end());
    return answer;
}

/*
細かい注意点
0-indexed、N>=1。辺はvector<pair<ll,ll>>。多重辺・自己ループにも対応。
全辺をちょうど1回通る頂点列を返す。存在しない場合は空配列。
有向/無向のオイラー閉路も同じ関数で得られる。

使える関数一覧
EulerTrail(N,edges);       // vector<ll>: 無向オイラー路 O(N+M)
EulerTrail(N,edges,true);  // vector<ll>: 有向オイラー路 O(N+M)

基本の関数
vector<pair<ll,ll>> edges={{0,1},{1,2},{2,0}};
auto path = EulerTrail(3,edges);              // 無向オイラー路
auto directed_path = EulerTrail(3,edges,true);// 有向オイラー路
*/
