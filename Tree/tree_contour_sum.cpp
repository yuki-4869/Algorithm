template<class T=ll>
class TreeContourSum {
    struct Entry { ll distance;int center,all_index=0,below_index=0; };
    struct Bucket {
        vl coords;
        vector<T> bit;
        void prepare(){
            sort(coords.begin(),coords.end());coords.erase(unique(coords.begin(),coords.end()),coords.end());
            bit.resize(coords.size()+1);
        }
        int index(ll distance)const{return lower_bound(coords.begin(),coords.end(),distance)-coords.begin()+1;}
        void add(size_t j,const T& delta){
            for(;j<bit.size();j+=j&-j)bit[j]+=delta;
        }
        T prefix(ll distance)const{
            T answer{};
            size_t j=lower_bound(coords.begin(),coords.end(),distance)-coords.begin();
            for(;j>0;j&=j-1)answer+=bit[j];
            return answer;
        }
    };
    vector<vector<Entry>> ancestors_;
    vector<Bucket> all_,below_;

    void check(int v)const{if(v<0||static_cast<size_t>(v)>=ancestors_.size())std::abort();}
    void prepare(const vector<T>& values){
        const size_t n=ancestors_.size();
        if(!values.empty()&&values.size()!=n)std::abort();
        all_.resize(n);below_.resize(n);
        for(const auto& path:ancestors_)for(size_t i=0;i<path.size();++i){
            const auto& e=path[i];
            all_[e.center].coords.push_back(e.distance);
            if(i+1<path.size())below_[path[i+1].center].coords.push_back(e.distance);
        }
        for(auto& bucket:all_)bucket.prepare();
        for(auto& bucket:below_)bucket.prepare();
        for(size_t v=0;v<n;++v){
            auto& path=ancestors_[v];
            for(size_t i=0;i<path.size();++i){
                auto& e=path[i];
                auto& all=all_[e.center];
                e.all_index=all.index(e.distance);
                if(!values.empty())all.add(e.all_index,values[v]);
                if(i+1==path.size())continue;
                auto& below=below_[path[i+1].center];
                e.below_index=below.index(e.distance);
                if(!values.empty())below.add(e.below_index,values[v]);
            }
        }
    }
public:
    explicit TreeContourSum(const graph& g,const vector<T>& values={}){
        const CentroidDecomposition decomposition(g);
        ancestors_.resize(g.size());
        for(int v=0;v<static_cast<int>(g.size());++v){
            const auto& path=decomposition.ancestors(v);
            ancestors_[v].reserve(path.size());
            for(auto [center,distance]:path)ancestors_[v].push_back({distance,static_cast<int>(center)});
        }
        prepare(values);
    }
    explicit TreeContourSum(const Graph& g,const vector<T>& values={}){
        if(g.size()>size_t(INT_MAX))std::abort();
        const int n=g.size();
        graph topology(n);
        for(int v=0;v<n;++v){
            topology[v].reserve(g[v].size());
            for(auto [to,w]:g[v]){
                if(w<0)std::abort();
                topology[v].push_back(to);
            }
        }
        const CentroidDecomposition decomposition(topology);
        ancestors_.resize(n);
        vector<int> centers(n);
        iota(centers.begin(),centers.end(),0);
        sort(centers.begin(),centers.end(),[&](int a,int b){return decomposition.depth(a)<decomposition.depth(b);});
        vector<bool> removed(n);
        vector<tuple<int,int,ll>> work;
        for(int center:centers){
            work.emplace_back(center,-1,0);
            while(!work.empty()){
                const auto [v,parent,d]=work.back();work.pop_back();
                ancestors_[v].push_back({d,center});
                for(const auto [to,w]:g[v])if(to!=parent&&!removed[to]){
                    if(w>LLONG_MAX-d)std::abort();
                    work.emplace_back(to,v,d+w);
                }
            }
            removed[center]=true;
        }
        prepare(values);
    }
    int size()const{return static_cast<int>(ancestors_.size());}
    void add(int v,const T& delta){
        check(v);
        const auto& path=ancestors_[v];
        for(size_t i=0;i<path.size();++i){
            const auto& e=path[i];
            all_[e.center].add(e.all_index,delta);
            if(i+1<path.size())below_[path[i+1].center].add(e.below_index,delta);
        }
    }
    T sum(int v,ll l,ll r)const{
        check(v);
        if(l>r)std::abort();
        T answer{};
        if(l==r)return answer;
        const auto& path=ancestors_[v];
        for(size_t i=0;i<path.size();++i){
            const auto& e=path[i];
            const int center=e.center;
            const ll distance=e.distance;
            if(r<=distance)continue;
            const ll low=l<=distance?0:l-distance,high=r-distance;
            answer+=all_[center].prefix(high)-all_[center].prefix(low);
            if(i+1<path.size()){
                const auto& subset=below_[path[i+1].center];
                answer-=subset.prefix(high)-subset.prefix(low);
            }
        }
        return answer;
    }
};

/*
細かい注意点
centroid_decomposition.cppを先に貼る。固定の連結な無向木。両方向に同じ辺を登録する。
graphは辺の長さ1、Graphは非負の辺重み。距離はlong longに収まること。
頂点は0始まり。sumは距離が[l,r)の頂点を集計し、頂点自身の距離は0。負の境界も指定できる。
valuesを省略または空にすると全頂点0。指定時は頂点数と同じ長さ。
Tは零と加減算を持ち、途中の集計が型に収まること。領域O(N log(N+2)+1)。
重心ごとのFenwick木の更新位置を構築時に保存し、addでの二分探索を省く。

使える関数一覧
TreeContourSum<T> cs(g,values={}); // graph/Graphから構築 O(N log^2(N+2)+1)
cs.size();                         // int: 頂点数 O(1)
cs.add(v,delta);                   // 頂点値を加算 O(log^2(N+2))
cs.sum(v,l,r);                     // T: 指定距離範囲の頂点和 O(log^2(N+2))

基本の関数
graph g={{1},{0,2},{1}};
TreeContourSum<> cs(g,{3,5,7});
assert(cs.sum(0,1,3)==12);
cs.add(2,4);
assert(cs.sum(1,1,2)==14);
*/
