struct GridRectangle{
    long long left,bottom,right,top;

    bool empty()const{
        if(left>right||bottom>top)std::abort();
        return left==right||bottom==top;
    }
};

template<class T>
std::vector<T> rectangle_add_rectangle_sum(
    const std::vector<std::pair<GridRectangle,T>>& additions,
    const std::vector<GridRectangle>& queries){
    using Coordinate=long long;
    struct Update{Coordinate x,y;T delta;};
    struct Query{Coordinate x,y;std::size_t id;bool negative;};
    std::vector<Update> events;
    std::vector<Query> probes;
    std::vector<Coordinate> ys;
    for(const auto& [rect,weight]:additions)if(!rect.empty()){
        const auto [l,d,r,u]=rect;
        const T negative=T(0)-weight;
        events.push_back({l,d,weight});
        events.push_back({l,u,negative});
        events.push_back({r,d,negative});
        events.push_back({r,u,weight});
        ys.push_back(d);ys.push_back(u);
    }
    for(std::size_t id=0;id<queries.size();++id)if(!queries[id].empty()){
        const auto [l,d,r,u]=queries[id];
        probes.push_back({l,d,id,false});
        probes.push_back({l,u,id,true});
        probes.push_back({r,d,id,true});
        probes.push_back({r,u,id,false});
    }
    auto x_order=[](const auto& a,const auto& b){return a.x<b.x;};
    std::sort(events.begin(),events.end(),x_order);
    std::sort(probes.begin(),probes.end(),x_order);
    std::sort(ys.begin(),ys.end());
    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());

    const std::array<T,4> zero{T(0),T(0),T(0),T(0)};
    std::vector<std::array<T,4>> bit(ys.size()+1,zero);
    std::vector<T> result(queries.size(),T(0));
    auto y_index=[&](Coordinate y){return std::lower_bound(ys.begin(),ys.end(),y)-ys.begin();};
    std::size_t next=0;
    for(const auto& query:probes){
        while(next<events.size()&&events[next].x<query.x){
            const auto& event=events[next++];
            const T wx=event.delta*T(event.x),wy=event.delta*T(event.y);
            const std::array<T,4> term{event.delta,wx,wy,wx*T(event.y)};
            for(std::size_t i=y_index(event.y)+1;i<bit.size();i+=i&-i)
                for(int j=0;j<4;++j)bit[i][j]+=term[j];
        }
        auto prefix=zero;
        for(std::size_t i=y_index(query.y);i;i-=i&-i)
            for(int j=0;j<4;++j)prefix[j]+=bit[i][j];
        const T x=T(query.x),y=T(query.y);
        const T value=(prefix[0]*x-prefix[1])*y-prefix[2]*x+prefix[3];
        if(query.negative)result[query.id]-=value;
        else result[query.id]+=value;
    }
    return result;
}

/*
細かい注意点
GridRectangle{left,bottom,right,top}は[left,right)×[bottom,top)の整数座標を表す。負の座標も使用できる。
全ての加算を行った後の各矩形和を返す。重なる加算は足し合わせる。幅または高さ0の加算・照会は空。
Tはllから構築でき、加減乗算を持つ型。各中間値もTの範囲に収める。剰余ならmodintを使用できる。
Nは加算数、Qは照会数。時間O((N+Q)log(N+Q+2))、追加領域O(N+Q+1)。

使える関数一覧
GridRectangle{l,d,r,u};                         // 座標の四つ組
rect.empty();                                    // bool: 幅または高さが0か O(1)
rectangle_add_rectangle_sum(additions,queries);  // vector<T>: 入力と同じ順の矩形和

基本の関数
vector<pair<GridRectangle,mint>> additions={{{0,0,4,3},2},{{1,1,3,4},5}};
vector<GridRectangle> queries={{0,0,4,4},{3,1,4,3}};
auto sums=rectangle_add_rectangle_sum(additions,queries);
if(sums!=vmi{54,4})std::abort();
*/
