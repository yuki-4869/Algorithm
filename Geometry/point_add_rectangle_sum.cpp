template<class X=ll,class W=ll>
class PointAddRectangleSum {
    vector<pair<X,X>> points_;
    vector<X> xs_;
    vector<size_t> x_index_,offset_,y_index_;
    vector<vector<X>> ys_;
    vector<vector<W>> bit_;

    static bool equal(const X& a,const X& b){return !(a<b)&&!(b<a);}
    W prefix(const X& x,const X& y)const{
        const size_t k=lower_bound(xs_.begin(),xs_.end(),x)-xs_.begin();
        W total{};
        for(size_t i=k;i>0;i&=i-1){
            const auto& ys=ys_[i];
            for(size_t j=lower_bound(ys.begin(),ys.end(),y)-ys.begin();j>0;j&=j-1)total+=bit_[i][j];
        }
        return total;
    }
public:
    explicit PointAddRectangleSum(const vector<pair<X,X>>& points){
        points_.assign(points.begin(),points.end());
        sort(points_.begin(),points_.end());
        points_.erase(unique(points_.begin(),points_.end(),[](const auto& a,const auto& b){
            return equal(a.first,b.first)&&equal(a.second,b.second);
        }),points_.end());
        x_index_.reserve(points_.size());
        for(const auto& point:points_){
            const auto& x=point.first;
            if(xs_.empty()||!equal(xs_.back(),x))xs_.push_back(x);
            x_index_.push_back(xs_.size());
        }
        ys_.resize(xs_.size()+1);bit_.resize(xs_.size()+1);
        offset_.resize(points_.size()+1);
        for(size_t id=0;id<points_.size();++id){
            size_t count=0;
            for(size_t i=x_index_[id];i<ys_.size();i+=i&-i)++count;
            offset_[id+1]=offset_[id]+count;
        }
        y_index_.resize(offset_.back());
        vector<size_t> order(points_.size());
        std::iota(order.begin(),order.end(),size_t(0));
        std::sort(order.begin(),order.end(),[&](size_t a,size_t b){return points_[a].second<points_[b].second;});
        for(size_t id:order){
            const auto& y=points_[id].second;
            size_t index=offset_[id];
            for(size_t i=x_index_[id];i<ys_.size();i+=i&-i){
                auto& coordinates=ys_[i];
                if(coordinates.empty()||!equal(coordinates.back(),y))coordinates.push_back(y);
                y_index_[index++]=coordinates.size();
            }
        }
        for(size_t i=1;i<ys_.size();++i)bit_[i].resize(ys_[i].size()+1);
    }
    void add(const X& x,const X& y,const W& delta){
        const auto at=lower_bound(points_.begin(),points_.end(),pair<X,X>{x,y});
        if(at==points_.end()||!equal(at->first,x)||!equal(at->second,y))std::abort();
        const auto id=at-points_.begin();
        size_t index=offset_[id];
        for(size_t i=x_index_[id];i<ys_.size();i+=i&-i){
            for(size_t j=y_index_[index++];j<bit_[i].size();j+=j&-j)bit_[i][j]+=delta;
        }
    }
    W sum(const X& xl,const X& yl,const X& xr,const X& yr)const{
        if(xr<xl||yr<yl)std::abort();
        return prefix(xr,yr)-prefix(xl,yr)-prefix(xr,yl)+prefix(xl,yl);
    }
};

/*
細かい注意点
将来addする点を構築時に登録する。初期重みは0で、同一点へのaddは加算。
クエリの境界は未登録でも可。長方形は[xl,xr)×[yl,yr)。
Xは順序を持つ座標型、Wは零と加減算を持つ値型。途中の和が型に収まること。
Pは登録点数。yの昇順に登録点を処理し、各Fenwick木での更新位置を記憶する。

使える関数一覧
PointAddRectangleSum<X,W> rs(points); // 登録点から構築 O(P log P)時間、O(P log P)領域
rs.add(x,y,delta);                     // 点の重みを加算 O(log^2 P)
rs.sum(xl,yl,xr,yr);                   // W: 半開長方形の和 O(log^2 P)

基本の関数
PointAddRectangleSum<> rs(vp{{1,3},{4,2}});
rs.add(1,3,8);rs.add(4,2,6);
assert(rs.sum(0,0,4,5)==8);
*/
