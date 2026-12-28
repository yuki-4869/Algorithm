enum class SegmentRelation { Disjoint, Touch, Cross, Overlap };

struct SegmentIntersection {
    struct Point { LL x,y,den; };
    SegmentRelation kind;
    Point first,last;
};

namespace segment_intersection_detail {
    void check(pll a,ll bound=1000000000000000000LL){
        auto [x,y]=a;
        if(x<-bound||x>bound||y<-bound||y>bound)std::abort();
    }
    LL turn(pll a,pll b,pll c){
        return LL(b.first-a.first)*(c.second-a.second)
             - LL(b.second-a.second)*(c.first-a.first);
    }
    int sign(LL x){return (x>0)-(x<0);}
    LL gcd128(LL a,LL b){
        if(a<0)a=-a;
        while(b){
            LL r=a%b;
            a=b;
            b=r;
        }
        return a;
    }
}

bool point_on_segment(pll a,pll b,pll q){
    namespace si=segment_intersection_detail;
    si::check(a);si::check(b);si::check(q);
    return min(a,b)<=q&&q<=max(a,b)&&si::turn(a,b,q)==0;
}

SegmentRelation segment_relation(pll a,pll b,pll c,pll d){
    namespace si=segment_intersection_detail;
    using R=SegmentRelation;
    si::check(a);si::check(b);si::check(c);si::check(d);
    if(b<a)swap(a,b);
    if(d<c)swap(c,d);
    if(b<c||d<a)return R::Disjoint;
    int s=si::sign(si::turn(a,b,c)),t=si::sign(si::turn(a,b,d));
    if(s*t>0)return R::Disjoint;
    int u=si::sign(si::turn(c,d,a)),v=si::sign(si::turn(c,d,b));
    if(u*v>0)return R::Disjoint;
    if(s*t<0&&u*v<0)return R::Cross;
    if(!s&&!t&&!u&&!v&&max(a,c)<min(b,d))return R::Overlap;
    return R::Touch;
}

bool segments_intersect(pll a,pll b,pll c,pll d){
    return segment_relation(a,b,c,d)!=SegmentRelation::Disjoint;
}

SegmentIntersection segment_intersection(pll a,pll b,pll c,pll d){
    namespace si=segment_intersection_detail;
    for(auto q:{a,b,c,d})si::check(q,1000000000000LL);
    auto kind=segment_relation(a,b,c,d);
    if(kind==SegmentRelation::Disjoint)return {kind,{},{}};
    LL u=si::turn(c,d,a),v=si::turn(c,d,b);
    if(u==0&&v==0){
        auto [x,y]=max(min(a,b),min(c,d));
        auto [z,w]=min(max(a,b),max(c,d));
        return {kind,{x,y,1},{z,w,1}};
    }
    if(u<0)u=-u;
    if(v<0)v=-v;
    LL x=v*a.first+u*b.first,y=v*a.second+u*b.second,den=u+v;
    LL g=si::gcd128(x,si::gcd128(y,den));
    SegmentIntersection::Point point{x/g,y/g,den/g};
    return {kind,point,point};
}

/*
細かい注意点
点はpll=(x,y)。両端を含む線分ABとCDを扱う。長さ0、逆順、同一直線上の重なりも可。
整数座標の絶対値は判定のみなら10^18以下、segment_intersectionでは10^12以下。範囲外は無言で停止。
SegmentRelationはDisjoint（共有点なし）、Touch（端点で1点接触）、Cross（両線分の内部で交差）、Overlap（正の長さの重なり）。
交点はLLの{x,y,den}で(x/den,y/den)を表す。共通分母は正で3値をまとめて約分。Mは座標の絶対値の最大。

使える関数一覧
point_on_segment(a,b,q);       // bool: 点qが線分AB上にあるか O(1)
segment_relation(a,b,c,d);     // SegmentRelation: 2線分の位置関係を4分類 O(1)
segments_intersect(a,b,c,d);   // bool: 共有点が1つ以上あるか O(1)
segment_intersection(a,b,c,d); // SegmentIntersection{kind,first,last}: 分類と共通部分 O(log(M+2))
first,lastは辞書順の両端。1点なら同じ点、Disjointなら両方{0,0,0}。全操作の追加領域はO(1)。

基本の関数
pll a={0,0},b={3,3},c={0,3},d={3,0};
assert(segments_intersect(a,b,c,d));
auto r=segment_intersection(a,b,c,d);
assert(r.kind==SegmentRelation::Cross);
auto [x,y,den]=r.first;
assert(x==3&&y==3&&den==2);
assert(point_on_segment(a,b,{1,1}));
assert(segment_relation(a,b,b,c)==SegmentRelation::Touch);
*/
