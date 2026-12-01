template<class T>
class RectangleAddPointGet {
    vector<pll> points;
    vector<ll> xs;
    vector<int> x_index;
    vector<size_t> rank_offset;
    vector<int> y_length;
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
        x_index.reserve(points.size());
        for(auto [x,y]:points){
            if(xs.empty()||xs.back()!=x)xs.push_back(x);
            x_index.push_back(xs.size());
        }
        rank_offset.resize(points.size()+1);
        for(size_t i=0;i<points.size();++i){
            rank_offset[i+1]=rank_offset[i]+std::popcount(static_cast<unsigned>(x_index[i]));
        }
        y_length.resize(rank_offset.back());
        vector<int> order(points.size()),buffer(points.size());
        iota(order.begin(),order.end(),0);
        constexpr uint64_t sign_bit=uint64_t(1)<<63;
        vector<uint64_t> y_keys;
        y_keys.reserve(points.size());
        for(const auto& point:points)y_keys.push_back(uint64_t(point.second)^sign_bit);
        uint64_t differing=0;
        for(uint64_t key:y_keys)differing|=key^y_keys.front();
        for(int shift=0;differing!=0;shift+=8,differing>>=8){
            if((differing&255)==0)continue;
            array<int,256> count{};
            auto digit=[&](int i){return (y_keys[i]>>shift)&255;};
            for(int i:order)++count[digit(i)];
            int prefix=0;
            for(int& c:count){int end=prefix+c;c=prefix;prefix=end;}
            for(int i:order)buffer[count[digit(i)]++]=i;
            order.swap(buffer);
        }
        ys.resize(xs.size()+1);
        for(int id:order){
            ll y=points[id].second;
            auto position=rank_offset[id];
            for(int i=x_index[id];i>0;i-=i&-i){
                auto& coordinates=ys[i];
                if(coordinates.empty()||coordinates.back()!=y)coordinates.push_back(y);
                y_length[position++]=static_cast<int>(coordinates.size());
            }
        }
        tree.reserve(ys.size());
        for(const auto& coordinates:ys){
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
        pll point{x,y};
        auto it=lower_bound(points.begin(),points.end(),point);
        if(it==points.end()||*it!=point)std::abort();
        T result=T(0);
        const auto id=it-points.begin();
        auto position=rank_offset[id];
        for(int i=x_index[id];i>0;i-=i&-i)result+=tree[i].sum(0,y_length[position++]);
        return result;
    }
};

/*
細かい注意点
照会する点(x,y)は構築時にまとめて登録する。点の重複は可。長方形は任意の順序で追加できる。
長方形は[left,right)×[bottom,top)。幅・高さ0の寄与は0。座標はlong long。
重み型TはACLのFenwick木で使える符号付き整数型やmodintなど。
整数では重みの符号反転と計算途中の和が型に収まるようにする。codecfでは<atcoder/fenwicktree>が必要。
getのために、登録点ごとのFenwick木内の接頭辞の長さを前計算する。

使える関数一覧
RectangleAddPointGet<T> data(points); // vector<pll>の照会点を登録 O(P log(P+2))
data.add(l,d,r,u,w);                 // void: 半開長方形に重みwを加算 O(log^2(P+2))
data.get(x,y);                       // T: 登録した点の累積重み O(log^2(P+2))

基本の関数
RectangleAddPointGet<ll> data({{1,1},{2,2},{3,0}});
data.add(0,0,3,3,5);
if(data.get(1,1)!=5)std::abort();
data.add(1,1,2,2,-2);
if(data.get(1,1)!=3||data.get(2,2)!=5||data.get(3,0)!=0)std::abort();
*/
