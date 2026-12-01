enum class SpanningTreeDirection { undirected, away_from_root, toward_root };

namespace spanning_tree_count_detail {
    template<class Field,class Visit>
    Field count(int n,int root,SpanningTreeDirection direction,Visit visit){
        if(n<0||(n>0&&(root<0||root>=n)))std::abort();
        if(n==0)return Field(1);
        vector<vector<Field>> laplacian(n-1,vector<Field>(n-1,Field(0)));
        const auto index=[&](int u){return u-(u>root);};
        const auto arc=[&](int from,int to,const Field& w){
            if(from==root)return;
            laplacian[index(from)][index(from)]+=w;
            if(to!=root)laplacian[index(from)][index(to)]-=w;
        };
        visit([&](ll u,ll v,const Field& w){
            if(u<0||u>=n||v<0||v>=n)std::abort();
            if(u==v)return;
            if(direction!=SpanningTreeDirection::away_from_root)arc(u,v,w);
            if(direction!=SpanningTreeDirection::toward_root)arc(v,u,w);
        });
        return matrix_determinant(std::move(laplacian));
    }
}

template<class Field=mint>
Field spanning_tree_count(int n,const vp& edges,int root=0,SpanningTreeDirection direction=SpanningTreeDirection::undirected){
    return spanning_tree_count_detail::count<Field>(n,root,direction,[&](auto add){
        for(const auto& [u,v]:edges)add(u,v,Field(1));
    });
}

template<class Field=mint>
Field spanning_tree_count(int n,const vector<tu>& edges,int root=0,SpanningTreeDirection direction=SpanningTreeDirection::undirected){
    return spanning_tree_count_detail::count<Field>(n,root,direction,[&](auto add){
        for(const auto& [u,v,w]:edges)add(u,v,Field(w));
    });
}

template<class Field=mint,class Entry>
    requires (std::same_as<Entry,ll>||std::same_as<Entry,pair<ll,ll>>)
Field spanning_tree_count(const vector<vector<Entry>>& g,int root=0,SpanningTreeDirection direction=SpanningTreeDirection::undirected){
    if(g.size()>size_t(INT_MAX))std::abort();
    const int n=g.size();
    return spanning_tree_count_detail::count<Field>(n,root,direction,[&](auto add){
        for(int u=0;u<n;++u)for(const auto& entry:g[u]){
            ll v,w;
            if constexpr(std::same_as<Entry,ll>){v=entry;w=1;}
            else{v=entry.first;w=entry.second;}
            if(v<0||v>=n)std::abort();
            if(direction!=SpanningTreeDirection::undirected||u<v)add(u,v,Field(w));
        }
    });
}

/*
細かい注意点
matrix_det_inverse.cppを先に貼る。Fieldは素数法のmodintなどの厳密な体。
頂点は0始まり。ループは無視し、多重辺は別々に扱う。空グラフの答えは1。
重み付きでは全域木ごとに辺重みの積を取り、それらの総和を返す。
無向辺は隣接リストでは両方向に登録する。Graphの各要素は{行き先,重み}。
away_from_rootは根から全頂点へ、toward_rootは全頂点から根への有向全域木。
N頂点M辺。行列木定理で根の行と列を除いたラプラシアンの行列式を取る。

使える関数一覧
spanning_tree_count<Field>(N,edges,root=0,direction=undirected); // Field: vpまたはvector<tu> O(N^3+M)
spanning_tree_count<Field>(g,root=0,direction=undirected);      // Field: graph/Graph O(N^3+M)
どちらも追加領域O(N^2+1)。Fieldの既定はmint。

基本の関数
graph g={{1,2},{0,2},{0,1}};
assert(spanning_tree_count(g)==3);
vp directed={{0,1},{0,2},{1,2}};
assert(spanning_tree_count(3,directed,0,SpanningTreeDirection::away_from_root)==2);
*/
