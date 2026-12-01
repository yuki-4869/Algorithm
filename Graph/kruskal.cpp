struct KruskalResult{
    LL weight=0;
    ll components=0;
    vl edge_ids;
};

KruskalResult kruskal(ll n,const vector<tu>& edges){
    if(n<0||n>INT_MAX||edges.size()>static_cast<size_t>(LLONG_MAX))std::abort();
    struct Entry{std::uint64_t key;ll id;};
    vector<Entry> order;
    order.reserve(edges.size());
    for(size_t id=0;id<edges.size();++id){
        const auto& [u,v,w]=edges[id];
        if(u<0||u>=n||v<0||v>=n)std::abort();
        if(u!=v)order.push_back({static_cast<std::uint64_t>(w)^(std::uint64_t{1}<<63),static_cast<ll>(id)});
    }
    if(order.size()<4096){
        sort(order.begin(),order.end(),[](const Entry& a,const Entry& b){
            return tie(a.key,a.id)<tie(b.key,b.id);
        });
    }else{
        array<array<size_t,256>,8> counts{};
        std::uint64_t varying=0,first=order.front().key;
        for(const auto& entry:order){
            varying|=entry.key^first;
            for(int byte=0;byte<8;++byte)++counts[byte][(entry.key>>(byte*8))&255];
        }
        vector<Entry> scratch(order.size());
        for(int byte=0;byte<8;++byte){
            const int shift=byte*8;
            if(((varying>>shift)&255)==0)continue;
            auto& position=counts[byte];
            size_t total=0;
            for(auto& count:position){
                const size_t begin=total;
                total+=count;
                count=begin;
            }
            for(const auto& entry:order)scratch[position[(entry.key>>shift)&255]++]=entry;
            order.swap(scratch);
        }
    }
    atcoder::dsu uf(static_cast<int>(n));
    KruskalResult result{0,n,{}};
    if(n>0)result.edge_ids.reserve(min(order.size(),static_cast<size_t>(n-1)));
    for(const auto& entry:order){
        const ll id=entry.id;
        const auto& [u,v,w]=edges[id];
        const int a=uf.leader(static_cast<int>(u)),b=uf.leader(static_cast<int>(v));
        if(a==b)continue;
        uf.merge(a,b);
        result.weight+=w;
        --result.components;
        result.edge_ids.push_back(id);
        if(result.components==1)break;
    }
    return result;
}

template<class Entry>
    requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
KruskalResult kruskal(const std::vector<std::vector<Entry>>& adjacency){
    if(adjacency.size()>static_cast<std::size_t>(INT_MAX))std::abort();
    const long long n=static_cast<long long>(adjacency.size());
    std::vector<std::tuple<long long,long long,long long>> edges;
    for(long long u=0;u<n;++u){
        bool unmatched_loop=false;
        for(const auto& entry:adjacency[u]){
            long long v,weight;
            if constexpr(std::same_as<Entry,long long>){v=entry;weight=1;}
            else{v=entry.first;weight=entry.second;}
            if(v<0||v>=n)std::abort();
            if(u<v||(u==v&&(unmatched_loop=!unmatched_loop)))edges.emplace_back(u,v,weight);
        }
        if(unmatched_loop)std::abort();
    }
    return kruskal(n,edges);
}

/*
細かい注意点
無向辺をtu{u,v,w}で渡す。頂点・辺番号は0-indexed。重みwはllの全範囲。
0<=n<=INT_MAX、edges.size()<=LLONG_MAX、各端点は[0,n)。違反時はメッセージなしで停止。
連結でなければ各連結成分の最小全域木を合わせた森を返す。孤立点も1成分。自己ループを除外し、多重辺は別々に扱う。
同じ重みでは元の入力の辺番号順に試す。入力は変更しない。合計はLLで返す。
大きい辺リストは固定幅64bitキーの安定基数ソートを使う。小さい辺リストは比較ソート。
基本テンプレートのll・LL・vl・tuとatcoder::dsuを使う。ACLを個別に読むテンプレートではatcoder/dsuが必要。

隣接リスト版はgraph/Graph。無向辺は両方向に登録する。graphの辺の重みは1、Graphの重みを使用する。
自己ループは同じ行に2項目で1本。

隣接リスト版の辺番号はu<vの項目と各自己ループの先頭を頂点順・行内順に読んだ順番。

使える関数一覧
KruskalResult kruskal(n,edges); // 最小全域森、基数ソート時O(n+m α(n))時間・O(n+m)追加領域
result.weight;                 // LL: 森の重み合計、参照O(1)
result.components;             // ll: 孤立点を含む連結成分数、参照O(1)
result.edge_ids;               // vl: 採用順の入力辺番号、参照O(1)、全走査O(n-components)

kruskal(g); // graph/Graphから同じ操作。隣接リストの読み取りはO(N+M)

基本の関数
vector<tu> edges={{0,1,4},{0,1,-2},{1,2,3},{0,2,3},{3,3,-9}};
auto forest=kruskal(4,edges);
assert(forest.weight==1 && forest.components==2);
assert((forest.edge_ids==vl{1,2}));
*/
