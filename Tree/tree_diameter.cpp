namespace tree_diameter_detail {
template<bool track_parent,class GraphType>
void distances(const GraphType& g,ll start,vl& dist,vl& work,vl* parent){
    dist.assign(g.size(),-1);
    if constexpr(track_parent)parent->assign(g.size(),-1);
    dist[start]=0;
    work.clear();
    work.push_back(start);
    for(size_t i=0;i<work.size();++i){
        const ll v=work[i],current_dist=dist[v];
        auto visit=[&](ll to,ll weight){
            if(dist[to]!=-1)return;
            dist[to]=current_dist+weight;
            if constexpr(track_parent)(*parent)[to]=v;
            work.push_back(to);
        };
        if constexpr(std::is_same_v<GraphType,graph>){
            for(ll to:g[v])visit(to,1);
        }else{
            for(auto [to,weight]:g[v])visit(to,weight);
        }
    }
}

inline ll farthest_from(const vl& dist,ll start){
    const auto farthest=std::max_element(dist.begin(),dist.end());
    if(*farthest==dist[start])return start;
    return farthest-dist.begin();
}

template<class Result,class GraphType>
void build(Result& result,const GraphType& g){
    if(g.empty())std::abort();
    result.n=g.size();
    vl work,parent;
    work.reserve(g.size());
    distances<false>(g,0,result.dist_s,work,nullptr);
    result.s=farthest_from(result.dist_s,0);
    distances<true>(g,result.s,result.dist_s,work,&parent);
    result.t=farthest_from(result.dist_s,result.s);
    distances<false>(g,result.t,result.dist_t,work,nullptr);
    result.diameter=result.dist_s[result.t];

    result.path.clear();
    for(ll v=result.t;v!=-1;v=parent[v])result.path.push_back(v);
    std::reverse(result.path.begin(),result.path.end());
    result.diameter_pos.assign(result.n,-1);
    for(size_t i=0;i<result.path.size();++i)result.diameter_pos[result.path[i]]=i;

    result.ecc.resize(result.n);
    result.farthest.resize(result.n);
    result.radius=result.diameter;
    result.centers.clear();
    for(ll v=0;v<result.n;++v){
        const bool from_s=result.dist_s[v]>=result.dist_t[v];
        const ll eccentricity=from_s?result.dist_s[v]:result.dist_t[v];
        result.ecc[v]=eccentricity;
        result.farthest[v]=from_s?result.s:result.t;
        if(eccentricity<result.radius){
            result.radius=eccentricity;
            result.centers.clear();
        }
        if(eccentricity==result.radius)result.centers.push_back(v);
    }
}
}

struct TreeDiameter{
    ll n = 0;
    ll diameter = 0;
    ll s = -1, t = -1;
    ll radius = 0;

    vl path;
    vl dist_s, dist_t;
    vl ecc;
    vl farthest;
    vl centers;
    vl diameter_pos;

    TreeDiameter(){}

    TreeDiameter(const graph& g){
        build(g);
    }

    void build(const graph& g){tree_diameter_detail::build(*this,g);}

    ll get_farthest_dist(ll v) const{
        return ecc[v];
    }

    ll get_farthest_vertex(ll v) const{
        return farthest[v];
    }

    vl get_centers() const{
        return centers;
    }

    bool on_diameter(ll v) const{
        return diameter_pos[v] != -1;
    }
};

struct WeightedTreeDiameter{
    ll n = 0;
    ll diameter = 0;
    ll s = -1, t = -1;
    ll radius = 0;

    vl path;
    vl dist_s, dist_t;
    vl ecc;
    vl farthest;
    vl centers;
    vl diameter_pos;

    WeightedTreeDiameter(){}

    WeightedTreeDiameter(const Graph& g){
        build(g);
    }

    void build(const Graph& g){tree_diameter_detail::build(*this,g);}

    ll get_farthest_dist(ll v) const{
        return ecc[v];
    }

    ll get_farthest_vertex(ll v) const{
        return farthest[v];
    }

    vl get_centers() const{
        return centers;
    }

    bool on_diameter(ll v) const{
        return diameter_pos[v] != -1;
    }
};

/*
細かい注意点
0-indexed、非空の連結な無向木。
無重みはgraph=vector<vector<ll>>、重み付きはGraph=vector<vector<pair<ll,ll>>>。
重み付き辺は{行き先,重み}、重みは非負、距離はlong longに収まること。
radius/centersは頂点を中心とする半径/中心。直径経路は同長のうち1つ。
get_centers()は中心の頂点番号を昇順のvlとしてコピーして返す。未構築なら空。
無重みの中心は1個または2個。重み0の辺がある木では3個以上の場合もある。
構築・再構築O(N)、メモリO(N)。get_centers()は中心の個数Kに対してO(K)。
それ以外の結果フィールド・取得関数はO(1)。

使える関数一覧
TreeDiameter td(g);           // graph = vector<vector<ll>>
WeightedTreeDiameter wtd(g);  // Graph = vector<vector<pair<ll,ll>>>

td.diameter;                  // 直径
td.s, td.t;                   // 直径の両端
td.path;                      // s -> t の直径上の頂点列
td.dist_s[v];                 // s から v までの距離
td.dist_t[v];                 // t から v までの距離
td.ecc[v];                    // v から最遠点までの距離
td.farthest[v];               // v から最遠な頂点の1つ
td.radius;                    // 頂点を中心とした木の半径
td.centers;                   // 中心となる頂点
td.diameter_pos[v];           // 直径上での位置、直径外なら -1
td.on_diameter(v);            // v が今回求めた直径上なら true
td.get_farthest_dist(v);      // v から最遠点までの距離
td.get_farthest_vertex(v);    // v から最遠な頂点の1つ
td.get_centers();             // 中心の頂点番号を昇順のvlで返す O(K)
wtd.get_centers();            // 重み付き木の中心もすべて返す O(K)

td.build(g);                  // 再構築 O(N)
wtd.build(g);                 // 再構築 O(N)

基本の関数
graph g={{1},{0,2},{1}};
TreeDiameter td(g);
auto diameter = td.diameter;                 // 2
auto path = td.path;                         // 直径上の頂点列
auto distance = td.get_farthest_dist(1);      // 1
auto centers = td.get_centers();             // {1}
*/
