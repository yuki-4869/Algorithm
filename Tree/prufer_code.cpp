vl prufer_encode(int n,const vp& edges){
    if(n<1||edges.size()!=size_t(n-1))std::abort();
    vector<vector<int>> adj(n);
    for(const auto& [u,v]:edges){
        if(u<0||u>=n||v<0||v>=n||u==v)std::abort();
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n,-2),degree(n),order={n-1};
    parent[n-1]=-1;
    for(size_t i=0;i<order.size();++i){
        const int v=order[i];
        degree[v]=adj[v].size();
        for(int to:adj[v]){
            if(to==parent[v])continue;
            if(parent[to]!=-2)std::abort();
            parent[to]=v;
            order.push_back(to);
        }
    }
    if(order.size()!=size_t(n))std::abort();
    vl code;
    code.reserve(max(n-2,0));
    int cursor=0;
    for(int leaf=-1;int(code.size())<n-2;){
        if(leaf==-1){
            while(degree[cursor]!=1)++cursor;
            leaf=cursor;
        }
        const int v=parent[leaf];
        code.push_back(v);
        degree[leaf]=0;
        leaf=(--degree[v]==1&&v<cursor)?v:-1;
    }
    return code;
}

template<class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
vl prufer_encode(const vector<vector<Entry>>& g){
    if(g.size()>size_t(INT_MAX))std::abort();
    const int n=g.size();
    vp edges;
    if(n>0)edges.reserve(n-1);
    for(int v=0;v<n;++v)for(const auto& edge:g[v]){
        ll to;
        if constexpr(std::same_as<Entry,ll>)to=edge;
        else to=edge.first;
        if(to<0||to>=n||to==v)std::abort();
        if(v<to)edges.emplace_back(v,to);
    }
    return prufer_encode(n,edges);
}

graph prufer_decode(int n,const vl& code){
    if(n<1||code.size()!=size_t(max(n-2,0)))std::abort();
    graph result(n);
    if(n==1)return result;
    vector<int> degree(n,1);
    for(ll v:code){
        if(v<0||v>=n)std::abort();
        ++degree[v];
    }
    auto add=[&](int u,int v){result[u].push_back(v);result[v].push_back(u);};
    int cursor=0,leaf=-1;
    for(int v:code){
        if(leaf==-1){
            while(degree[cursor]!=1)++cursor;
            leaf=cursor;
        }
        add(leaf,v);
        degree[leaf]=0;
        leaf=(--degree[v]==1&&v<cursor)?v:-1;
    }
    if(leaf==-1){
        while(degree[cursor]!=1)++cursor;
        leaf=cursor;
    }
    add(leaf,n-1);
    return result;
}

/*
細かい注意点
頂点0..N-1のラベル付き無向木。N>=1。最小番号の葉を繰り返し外す標準のPrüfer列を使う。
列の長さはmax(0,N-2)。N=1とN=2を区別するため、復号にはNも渡す。
辺列では各無向辺を1回、graph/Graphでは両方向を1回ずつ登録する。Graphの重みは使わない。

使える関数一覧
prufer_encode(N,edges); // vl: vpの辺列から符号化 O(N)時間・領域
prufer_encode(g);       // vl: graph/Graphから符号化 O(N)時間・領域
prufer_decode(N,code);  // graph: 復号した無向木 O(N)時間・領域

基本の関数
graph g={{1},{0,2,3},{1},{1}};
assert((prufer_encode(g)==vl{1,1}));
assert(prufer_encode(prufer_decode(4,{1,1}))==prufer_encode(g));
*/
