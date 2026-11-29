template<class T>
class RectangleAddPointGet {
    vector<pll> points;
    vector<ll> xs;
    vector<vector<ll>> ys;
    vector<atcoder::fenwick_tree<T>> tree;

    void update(size_t i,ll bottom,ll top,T delta){
        for(++i;i<=xs.size();i+=i&-i){
            auto& coordinates=ys[i];
            int l=lower_bound(coordinates.begin(),coordinates.end(),bottom)-coordinates.begin();
            int r=lower_bound(coordinates.begin(),coordinates.end(),top)-coordinates.begin();
            if(l==r)continue;
            tree[i].add(l,delta);
            if(r<int(coordinates.size()))tree[i].add(r,T(0)-delta);
        }
    }
public:
    explicit RectangleAddPointGet(vector<pll> query_points):points(std::move(query_points)){
        if(points.size()>size_t(INT_MAX))std::abort();
        sort(points.begin(),points.end());
        points.erase(unique(points.begin(),points.end()),points.end());
        for(auto [x,y]:points)if(xs.empty()||xs.back()!=x)xs.push_back(x);
        ys.resize(xs.size()+1);
        for(auto [x,y]:points){
            size_t i=lower_bound(xs.begin(),xs.end(),x)-xs.begin()+1;
            for(;i>0;i-=i&-i)ys[i].push_back(y);
        }
        tree.reserve(ys.size());
        for(auto& coordinates:ys){
            sort(coordinates.begin(),coordinates.end());
            coordinates.erase(unique(coordinates.begin(),coordinates.end()),coordinates.end());
            tree.emplace_back(coordinates.size());
        }
    }
    void add(ll left,ll bottom,ll right,ll top,T weight){
        if(left>right||bottom>top)std::abort();
        if(left==right||bottom==top)return;
        size_t l=lower_bound(xs.begin(),xs.end(),left)-xs.begin();
        size_t r=lower_bound(xs.begin(),xs.end(),right)-xs.begin();
        if(l==r)return;
        update(l,bottom,top,weight);
        update(r,bottom,top,T(0)-weight);
    }
    T get(ll x,ll y){
        if(!binary_search(points.begin(),points.end(),pll{x,y}))std::abort();
        T result=T(0);
        size_t i=lower_bound(xs.begin(),xs.end(),x)-xs.begin()+1;
        for(;i>0;i-=i&-i){
            auto& coordinates=ys[i];
            int length=upper_bound(coordinates.begin(),coordinates.end(),y)-coordinates.begin();
            result+=tree[i].sum(0,length);
        }
        return result;
    }
};

/*
細かい注意点
照会する点(x,y)は構築時にまとめて登録する。点の重複は可。長方形は任意の順序で追加できる。
長方形は[left,right)×[bottom,top)。幅・高さ0の寄与は0。座標はlong long。
重み型TはACLのFenwick木で使える符号付き整数型やmodintなど。
整数では重みの符号反転と計算途中の和が型に収まるようにする。codecfでは<atcoder/fenwicktree>が必要。

使える関数一覧
RectangleAddPointGet<T> data(points); // vector<pll>の照会点を登録 O(P log^2(P+2))
data.add(l,d,r,u,w);                 // void: 半開長方形に重みwを加算 O(log^2(P+2))
data.get(x,y);                       // T: 登録した点の累積重み O(log^2(P+2))

基本の関数
RectangleAddPointGet<ll> data({{1,1},{2,2},{3,0}});
data.add(0,0,3,3,5);
if(data.get(1,1)!=5)std::abort();
data.add(1,1,2,2,-2);
if(data.get(1,1)!=3||data.get(2,2)!=5||data.get(3,0)!=0)std::abort();
*/
