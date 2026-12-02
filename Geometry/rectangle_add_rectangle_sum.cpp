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
    struct Update{Coordinate x;std::size_t down,up;T delta;};
    struct Query{Coordinate x;std::size_t down,up,id;bool negative;};
    std::vector<Update> events;
    std::vector<Query> probes;
    std::vector<Coordinate> ys;
    {
        std::vector<std::pair<Coordinate,std::size_t>> endpoints;
        for(const auto& [rect,weight]:additions)if(!rect.empty()){
            const auto [l,d,r,u]=rect;
            const auto id=endpoints.size();
            events.push_back({l,id,id+1,weight});
            events.push_back({r,id,id+1,T(0)-weight});
            endpoints.emplace_back(d,id);
            endpoints.emplace_back(u,id+1);
        }
        std::sort(endpoints.begin(),endpoints.end());
        std::vector<std::size_t> ranks(endpoints.size());
        for(const auto& [y,id]:endpoints){
            if(ys.empty()||ys.back()!=y)ys.push_back(y);
            ranks[id]=ys.size()-1;
        }
        for(auto& event:events){
            event.down=ranks[event.down];
            event.up=ranks[event.up];
        }
    }
    auto y_index=[&](Coordinate y){return std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());};
    for(std::size_t id=0;id<queries.size();++id)if(!queries[id].empty()){
        const auto [l,d,r,u]=queries[id];
        const auto down=y_index(d),up=y_index(u);
        if(down!=0||up!=0){
            probes.push_back({l,down,up,id,true});
            probes.push_back({r,down,up,id,false});
        }
    }
    auto x_order=[](const auto& a,const auto& b){return a.x<b.x;};
    std::sort(events.begin(),events.end(),x_order);
    std::sort(probes.begin(),probes.end(),x_order);

    const std::array<T,4> zero{T(0),T(0),T(0),T(0)};
    std::vector<std::array<T,4>> bit(ys.size()+1,zero);
    std::vector<T> result(queries.size(),T(0));
    auto apply=[&](std::size_t rank,const T& delta,const T& wx,bool subtract){
        const T y=T(ys[rank]);
        const std::array<T,4> term{delta,wx,delta*y,wx*y};
        for(std::size_t i=rank+1;i<bit.size();i+=i&-i){
            if(subtract)for(int j=0;j<4;++j)bit[i][j]-=term[j];
            else for(int j=0;j<4;++j)bit[i][j]+=term[j];
        }
    };
    auto evaluate=[&](std::size_t rank,const T& x,Coordinate y){
        auto prefix=zero;
        for(std::size_t i=rank;i;i-=i&-i)
            for(int j=0;j<4;++j)prefix[j]+=bit[i][j];
        return (prefix[0]*x-prefix[1])*T(y)-prefix[2]*x+prefix[3];
    };
    std::size_t next=0;
    for(const auto& query:probes){
        while(next<events.size()&&events[next].x<query.x){
            const auto& event=events[next++];
            const T wx=event.delta*T(event.x);
            apply(event.down,event.delta,wx,false);
            apply(event.up,event.delta,wx,true);
        }
        const T x=T(query.x);
        const auto& rectangle=queries[query.id];
        const T value=evaluate(query.up,x,rectangle.top)-evaluate(query.down,x,rectangle.bottom);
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
Nは加算数、Qは照会数。時間O((N+Q)log(N+Q))、追加領域O(N+Q)。
x座標ごとに上下の端を1組で扱い、yの圧縮番号は掃き出し前に求める。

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
