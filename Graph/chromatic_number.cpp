namespace chromatic_number_detail {
int solve(const vector<unsigned>& adjacent){
    const int n=adjacent.size();
    if(n<=1)return n;
    const unsigned limit=1u<<n;
    const unsigned full=limit-1;
    unsigned colors[2]={0,0},uncolored=full;
    bool bipartite=true,has_edge=false;
    while(uncolored&&bipartite){
        unsigned layer=uncolored&-uncolored;
        for(int side=0;layer;side^=1){
            colors[side]|=layer;
            uncolored&=~layer;
            unsigned neighbors=0;
            for(unsigned bits=layer;bits;bits&=bits-1)neighbors|=adjacent[std::countr_zero(bits)];
            has_edge|=neighbors!=0;
            if(neighbors&colors[side]){bipartite=false;break;}
            layer=neighbors&uncolored;
        }
    }
    if(bipartite)return has_edge?2:1;
    for(bool complement:{false,true}){
        unsigned unseen=full;
        int combined=0;
        while(unseen!=0){
            unsigned component=unseen&-unseen,pending=component;
            unseen^=component;
            while(pending!=0){
                const int v=std::countr_zero(pending);
                pending&=pending-1;
                const unsigned next=unseen&(complement?~adjacent[v]:adjacent[v]);
                component|=next;
                pending|=next;
                unseen^=next;
            }
            if(component==full)break;
            array<int,20> vertices;
            int count=0;
            for(unsigned bits=component;bits;bits&=bits-1)vertices[count++]=std::countr_zero(bits);
            vector<unsigned> subgraph(count);
            for(int i=0;i<count;++i)for(int j=0;j<count;++j){
                subgraph[i]|=((adjacent[vertices[i]]>>vertices[j])&1u)<<j;
            }
            const int colors=solve(subgraph);
            combined=complement?combined+colors:max(combined,colors);
        }
        if(combined!=0)return combined;
    }
    vector<int> independent(limit),coefficient(limit+1);
    independent[0]=1;
    coefficient[1]=(n%2==0?1:-1);
    for(unsigned subset=1;subset<limit;++subset){
        int v=std::countr_zero(subset);
        unsigned rest=subset&(subset-1);
        int count=independent[rest]+independent[rest&~adjacent[v]];
        independent[subset]=count;
        coefficient[count]+=(std::popcount(rest)%2==n%2?-1:1);
    }
    vector<pair<int,int>> terms;
    for(unsigned i=1;i<=limit;++i)if(coefficient[i]!=0)terms.emplace_back(i,coefficient[i]);
    const auto power64=[](uint64_t base,int exponent){
        uint64_t result=1;
        for(;exponent;exponent>>=1,base*=base)if(exponent&1)result*=base;
        return result;
    };
    const auto possible=[&](int colors){
        uint64_t sum=0;
        for(auto [value,sign]:terms)sum+=power64(value,colors)*uint64_t(sign);
        if(sum!=0)return true;
        const int bound=std::bit_width(unsigned(independent.back()-1))*colors;
        constexpr array<uint64_t,12> primes={
            2147483647,2147483629,2147483587,2147483579,2147483563,2147483549,
            2147483543,2147483497,2147483489,2147483477,2147483423,2147483399
        };
        for(int bits=64,i=0;bits<bound;bits+=30,++i){
            const uint64_t prime=primes[i];
            ll total=0;
            for(auto [value,sign]:terms){
                uint64_t base=value,power=1;
                for(int k=colors;k;k>>=1,base=base*base%prime)if(k&1)power=power*base%prime;
                total=(total+ll(power)*sign)%ll(prime);
            }
            if(total!=0)return true;
        }
        return false;
    };
    int low=0,high=n;
    while(high-low>1){
        int middle=(low+high)/2;
        if(possible(middle))high=middle;
        else low=middle;
    }
    return high;
}
}

int chromatic_number(int n,const vp& edges){
    if(n<0||n>20)std::abort();
    vector<unsigned> adjacent(n);
    for(auto [u,v]:edges){
        if(u<0||u>=n||v<0||v>=n)std::abort();
        if(u==v)return -1;
        adjacent[u]|=1u<<v;
        adjacent[v]|=1u<<u;
    }
    return chromatic_number_detail::solve(adjacent);
}

template<class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
int chromatic_number(const vector<vector<Entry>>& g){
    if(g.size()>20)std::abort();
    vp edges;
    for(int u=0;u<int(g.size());++u)for(const auto& entry:g[u]){
        ll v;
        if constexpr(std::same_as<Entry,ll>)v=entry;
        else v=entry.first;
        if(v<0||v>=ll(g.size()))std::abort();
        edges.emplace_back(u,v);
    }
    return chromatic_number(g.size(),edges);
}

/*
細かい注意点
0始まりの無向グラフ。0<=N<=20。ループがあれば-1、空グラフなら0。
多重辺は1本と同じ扱い。Graphの重みは使わず、どちら向きの登録も無向辺とみなす。
包除原理で独立集合の被覆数を数える。上界より大きい互いに素な法の積を使うので判定は厳密。
連結成分は答えの最大、補グラフの連結成分は答えの和を用いる。

使える関数一覧
chromatic_number(N,edges); // int: vpの無向辺から最小の色数 O(M+2^N log^2(N+1))
chromatic_number(g);       // int: graph/Graphから最小の色数 O(M+2^N log^2(N+1))
N<=20で使う法の個数は定数。追加領域O(2^N+1)、隣接リスト版は辺列にO(M)。

基本の関数
graph g={{1,2},{0,2},{0,1}};
assert(chromatic_number(g)==3);
*/
