namespace tree_distance_frequency_detail {
    template<class Mint>
    vector<Mint> square(const vector<int>& histogram){
        size_t length=2*histogram.size()-1;
        unsigned size=std::bit_ceil(unsigned(length));
        vector<Mint> values(size);
        for(size_t i=0;i<histogram.size();++i)values[i]=Mint::raw(histogram[i]);
        atcoder::internal::butterfly(values);
        for(auto& x:values)x*=x;
        atcoder::internal::butterfly_inv(values);
        Mint inverse=Mint(size).inv();
        values.resize(length);
        for(auto& x:values)x*=inverse;
        return values;
    }
}

std::vector<long long> tree_distance_frequency(const graph& g) {
    if (g.size() > (1u<<23)) std::abort();
    const int n=static_cast<int>(g.size());
    if(n==0)return {};
    if(std::all_of(g.begin(),g.end(),[](const auto& row){return row.size()<=2;})){
        if(n==1){if(!g.front().empty())std::abort();return {0};}
        const auto endpoint=std::find_if(g.begin(),g.end(),[](const auto& row){return row.size()==1;});
        if(endpoint==g.end())std::abort();
        int v=endpoint-g.begin(),parent=-1;
        for(int length=1;length<=n;++length){
            int next=-1,reverse_edges=0;
            for(ll u:g[v]){
                if(u<0||u>=n||u==v)std::abort();
                if(u==parent)++reverse_edges;
                else if(next!=-1)std::abort();
                else next=static_cast<int>(u);
            }
            if(reverse_edges!=(parent!=-1)||(next==-1)!=(length==n))std::abort();
            parent=v;
            v=next;
        }
        std::vector<long long> result(n);
        for(int d=1;d<n;++d)result[d]=n-d;
        return result;
    }
    const CentroidDecomposition decomposition(g);
    std::vector<std::vector<int>> whole(n),branch(n);
    auto increment=[](std::vector<int>& histogram,int d){
        if(int(histogram.size())<=d)histogram.resize(d+1);
        ++histogram[d];
    };
    for(int v=0;v<n;++v){
        const auto& ancestors=decomposition.ancestors(v);
        for(size_t i=0;i<ancestors.size();++i){
            const auto [center,distance]=ancestors[i];
            increment(whole[center],int(distance));
            if(i+1<ancestors.size())increment(branch[ancestors[i+1].first],int(distance));
        }
    }
    vector<long long> result(n);
    auto accumulate_square=[&](const vector<int>& histogram,int sign){
        int size=histogram.size();
        if(size<=48){
            for(int i=0;i<size;++i)if(histogram[i]!=0){
                for(int j=max(i,1);j<size&&i+j<n;++j){
                    result[i+j]+=1LL*sign*histogram[i]*histogram[j]*(i==j?1:2);
                }
            }
            return;
        }

        using P=atcoder::static_modint<754974721>;
        using Q=atcoder::static_modint<469762049>;
        using tree_distance_frequency_detail::square;
        int population=0,peak=0;
        for(int amount:histogram){
            population+=amount;
            peak=max(peak,amount);
        }
        auto first=square<P>(histogram);
        int limit=min(n,int(first.size()));
        if(1LL*population*peak<P::mod()){
            for(int i=1;i<limit;++i)result[i]+=1LL*sign*first[i].val();
            return;
        }
        auto second=square<Q>(histogram);
        Q inverse=Q(P::mod()).inv();
        for(int i=1;i<limit;++i){
            int residue=first[i].val();
            long long exact=residue+1LL*P::mod()*((second[i]-Q(residue))*inverse).val();
            result[i]+=sign*exact;
        }
    };
    for(int v=0;v<n;++v){
        accumulate_square(whole[v],1);
        accumulate_square(branch[v],-1);
    }
    for(auto& count:result)count/=2;
    return result;
}

template<class Entry> requires std::same_as<Entry,pll>
std::vector<long long> tree_distance_frequency(const vector<vector<Entry>>& g){
    if(g.size()>(1u<<23))std::abort();
    return tree_distance_frequency(centroid_decomposition_detail::unweighted_tree(g));
}

/*
細かい注意点
0始まりの無向木。graph/Graphを渡せる。Graphの重みは使わず、距離は辺数で数える。両方向に各辺を1回登録する。N<=2^23、空の木に対応。
centroid_decomposition.cppを先に貼る。codecfではatcoder/convolutionを追加。
長さNの結果で、添字dが距離dの異なる無順序頂点対の数。添字0は0。
パスでは距離d>=1の組数はN-d。パスの検証と全距離の答えの構築はO(N)時間・領域。

使える関数一覧
tree_distance_frequency(g); // vector<long long>: graph/Graphの距離別頂点対数
                            // 時間O(N log^2 N)、追加領域O(N log N)

基本の関数
graph g={{1},{0,2},{1,3},{2}};
auto count=tree_distance_frequency(g);
if(count!=std::vector<long long>{0,3,2,1})std::abort();
graph path(101);
for(int v=1;v<101;++v){path[v-1].push_back(v);path[v].push_back(v-1);}
auto path_count=tree_distance_frequency(path);
if(path_count[65]!=36||path_count[100]!=1)std::abort();
Graph weighted={{{1,7}},{{0,7},{2,-1}},{{1,-1}}};
assert((tree_distance_frequency(weighted)==vl{0,2,1}));
*/
