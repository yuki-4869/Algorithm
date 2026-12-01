namespace incremental_msf_detail {
    struct Maximum { ll weight=0;int node=-1; };
    inline Maximum op(Maximum a,Maximum b){
        if(a.node<0)return b;
        if(b.node<0)return a;
        return a.weight<b.weight?b:a;
    }
    inline Maximum identity(){return {};}
}

class IncrementalMinimumSpanningForest {
    using Maximum=incremental_msf_detail::Maximum;
    struct Edge { int u,v;ll id; };
    int n_,components_;
    LinkCutTree<Maximum,incremental_msf_detail::op,incremental_msf_detail::identity> tree_;
    vector<int> leader_;
    vector<Edge> forest_;
    __int128 weight_=0;
    ll next_id_=0;

    static int length(size_t n){
        if(n>(static_cast<size_t>(INT_MAX)+1)/2)std::abort();
        return static_cast<int>(n);
    }
    static ll capacity(int n){
        if(n<0)std::abort();
        length(n);
        return n==0?0:2LL*n-1;
    }
    int leader(int x){
        while(leader_[x]>=0){
            if(leader_[leader_[x]]>=0)leader_[x]=leader_[leader_[x]];
            x=leader_[x];
        }
        return x;
    }
public:
    explicit IncrementalMinimumSpanningForest(int n)
        :n_(n),components_(n),tree_(capacity(n)),leader_(n,-1){if(n>0)forest_.reserve(n-1);}

    template<class Entry>
        requires (std::same_as<Entry,ll>||std::same_as<Entry,pair<ll,ll>>)
    explicit IncrementalMinimumSpanningForest(const vector<vector<Entry>>& g)
        :IncrementalMinimumSpanningForest(length(g.size())){
        for(int u=0;u<n_;++u)for(const auto& entry:g[u]){
            ll v,w;
            if constexpr(std::same_as<Entry,ll>){v=entry;w=1;}
            else{v=entry.first;w=entry.second;}
            if(v<0||v>=n_)std::abort();
            if(u<v)add_edge(u,v,w);
        }
    }
    ll add_edge(int u,int v,ll weight=1){
        if(u<0||u>=n_||v<0||v>=n_||next_id_==LLONG_MAX)std::abort();
        const ll id=next_id_++;
        if(u==v)return id;
        int a=leader(u),b=leader(v),node;
        ll removed=-1;
        if(a!=b){
            if(leader_[a]>leader_[b])swap(a,b);
            leader_[a]+=leader_[b];leader_[b]=a;
            --components_;
            node=n_+static_cast<int>(forest_.size());
            forest_.push_back({u,v,id});
        }else{
            const auto maximum=tree_.prod(u,v);
            if(maximum.weight<=weight)return id;
            node=maximum.node;
            auto& edge=forest_[node-n_];
            tree_.cut(edge.u,node);tree_.cut(node,edge.v);
            weight_-=maximum.weight;
            removed=edge.id;edge={u,v,id};
        }
        tree_.set(node,{weight,node});
        tree_.link(u,node);tree_.link(node,v);
        weight_+=weight;
        return removed;
    }
    __int128 total_weight()const{return weight_;}
    int components()const{return components_;}
    vector<ll> edge_ids()const{
        vector<ll> ids;
        ids.reserve(forest_.size());
        for(const auto& edge:forest_)ids.push_back(edge.id);
        return ids;
    }
};

/*
細かい注意点
link_cut_tree.cppを先に貼る。無向グラフ、頂点・追加辺の番号は0始まり。
辺削除は扱わない。負の重み・多重辺を扱える。ループは森に加えない。同重みは既存辺を優先する。
隣接リストは同じ重みで両方向に登録する。u<vとなる隣接項目を行順に追加する。
graphの各辺の重みは1。Graphは{行き先,重み}。隣接リスト中の自己ループは省く。
add_edgeは新しい辺を使わないとき新しい辺自身の番号を返す。
合計重みは__int128。領域O(N+1)、辺追加は償却O(log(N+2))。

使える関数一覧
IncrementalMinimumSpanningForest msf(N); // N個の孤立頂点で構築 O(N+1)
IncrementalMinimumSpanningForest msf(g); // graph/Graphから構築 償却O(N+M log(N+2))
msf.add_edge(u,v,w=1);                 // ll: 取り除いた辺番号、単に追加したら-1
msf.total_weight();                    // __int128: 現在の最小全域森の重み O(1)
msf.components();                      // int: 連結成分数 O(1)
msf.edge_ids();                        // vector<ll>: 現在の森の辺番号列 O(N+1)

基本の関数
IncrementalMinimumSpanningForest msf(3);
msf.add_edge(0,1,7);msf.add_edge(1,2,4);
assert(msf.add_edge(0,2,2)==0 && msf.total_weight()==6);
*/
