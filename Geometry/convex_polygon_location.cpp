class ConvexPolygonLocation {
    vp vertices_;

    static void check_coordinates(const pll& point){
        constexpr ll bound=1000000000000000000LL;
        const auto [x,y]=point;
        if(x<-bound||x>bound||y<-bound||y>bound)std::abort();
    }
    static LL cross(const pll& a,const pll& b,const pll& c){
        return LL(b.first-a.first)*(c.second-a.second)
             - LL(b.second-a.second)*(c.first-a.first);
    }
    static bool between(const pll& a,const pll& b,const pll& point){
        return min(a,b)<=point&&point<=max(a,b);
    }

public:
    enum class Location { Outside, Boundary, Inside };

    explicit ConvexPolygonLocation(vp border){
        for(const auto& point:border)check_coordinates(point);
        border.erase(unique(border.begin(),border.end()),border.end());
        if(border.size()>1&&border.front()==border.back())border.pop_back();
        const size_t n=border.size();
        if(n<=1){
            vertices_=std::move(border);
            return;
        }
        const pll first=border.front();
        pll prev=border.back();
        size_t kept=0;
        for(size_t i=0;i<n;++i){
            const pll current=border[i];
            const pll& next=i+1==n?first:border[i+1];
            if(cross(prev,current,next)!=0)border[kept++]=current;
            prev=current;
        }
        if(kept==0){
            const auto [lo,hi]=minmax_element(border.begin(),border.end());
            vertices_={*lo,*hi};
        }else{
            border.resize(kept);
            if(kept<border.capacity()/2)vertices_.assign(border.begin(),border.end());
            else vertices_=std::move(border);
            if(vertices_.size()<3)std::abort();
            if(cross(vertices_[0],vertices_[1],vertices_[2])<0)reverse(vertices_.begin(),vertices_.end());
        }
    }

    Location locate(const pll& point)const{
        check_coordinates(point);
        const size_t n=vertices_.size();
        if(n==0)return Location::Outside;
        const auto& origin=vertices_[0];
        if(n==1)return point==origin?Location::Boundary:Location::Outside;
        if(n==2){
            return cross(origin,vertices_[1],point)==0&&between(origin,vertices_[1],point)
                ?Location::Boundary:Location::Outside;
        }
        const LL first=cross(origin,vertices_[1],point);
        const LL last=cross(origin,vertices_.back(),point);
        if(first<0||last>0)return Location::Outside;
        if(first==0)return between(origin,vertices_[1],point)?Location::Boundary:Location::Outside;
        if(last==0)return between(origin,vertices_.back(),point)?Location::Boundary:Location::Outside;
        size_t lo=1,hi=n-1;
        while(hi-lo>1){
            const size_t mid=lo+(hi-lo)/2;
            if(cross(origin,vertices_[mid],point)>=0)lo=mid;
            else hi=mid;
        }
        const LL side=cross(vertices_[lo],vertices_[hi],point);
        if(side<0)return Location::Outside;
        if(side==0)return Location::Boundary;
        return Location::Inside;
    }
};

/*
細かい注意点
borderは凸多角形を時計回りまたは反時計回りに一周する境界点列。任意の順の点集合や凹多角形は前提外。
連続重複、最後に繰り返した始点、辺の途中の点を除去する。空・1点・一直線の点列にも対応。
各座標は整数で絶対値10^18以下。範囲外はメッセージなしで停止。外積はLL。追加includeは不要。
空の境界は全点が外部。1点や線分では、その点または線分上だけを境界として返す。

使える関数一覧
ConvexPolygonLocation polygon(border); // vpを受け取り構築 O(N)時間・O(N)領域
polygon.locate(point);                 // Location: Inside（内部）/ Boundary（境界）/ Outside（外部）、O(log(N+2))時間

基本の関数
ConvexPolygonLocation polygon({{0,0},{2,0},{4,0},{4,4},{0,4},{0,0}});
using Location=ConvexPolygonLocation::Location;
assert(polygon.locate({2,2})==Location::Inside);
assert(polygon.locate({2,0})==Location::Boundary);
assert(polygon.locate({5,0})==Location::Outside);
*/
