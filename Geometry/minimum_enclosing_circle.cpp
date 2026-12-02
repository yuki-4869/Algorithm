struct EnclosingCircle {
    long double x=0,y=0,radius=0;
    bool contains(const pll& point)const{check(point);return matches<false>(point);}
    bool on_boundary(const pll& point)const{check(point);return matches<true>(point);}
private:
    using Wide=__int128;
    pll origin_;
    Wide denominator_=0,xx_=0,yy_=0;
    static void check(const pll& p){
        constexpr ll bound=1'000'000'000;
        if(p.first < -bound||p.first>bound||p.second < -bound||p.second>bound)std::abort();
    }
    template<bool boundary>
    bool matches(const pll& p)const{
        if(denominator_==0)return false;
        const ll u=p.first-origin_.first,v=p.second-origin_.second;
        const Wide a=denominator_*(u*u+v*v),b=xx_*u+yy_*v;
        if constexpr(boundary)return a==b;
        else return a<=b;
    }
    friend EnclosingCircle minimum_enclosing_circle(vp,std::uint64_t);
};

inline EnclosingCircle minimum_enclosing_circle(vp points,std::uint64_t seed=std::random_device{}()){
    using Wide=__int128;
    for(const auto& point:points)EnclosingCircle::check(point);
    auto squared=[](const pll& a,const pll& b){
        const ll x=a.first-b.first,y=a.second-b.second;
        return x*x+y*y;
    };
    auto diameter=[](const pll& a,const pll& b){
        EnclosingCircle circle;
        circle.origin_=a;circle.denominator_=1;
        circle.xx_=b.first-a.first;circle.yy_=b.second-a.second;
        return circle;
    };
    auto through=[&](const pll& a,const pll& b,const pll& c){
        const Wide bx=b.first-a.first,by=b.second-a.second;
        const Wide cx=c.first-a.first,cy=c.second-a.second;
        const Wide cross=bx*cy-by*cx;
        if(cross==0){
            const Wide ab=squared(a,b),ac=squared(a,c),bc=squared(b,c);
            if(ab>=ac&&ab>=bc)return diameter(a,b);
            return ac>=bc?diameter(a,c):diameter(b,c);
        }
        const Wide s=bx*bx+by*by,t=cx*cx+cy*cy;
        const int sign=cross>0?1:-1;
        EnclosingCircle circle;
        circle.origin_=a;circle.denominator_=sign*cross;
        circle.xx_=sign*(s*cy-t*by);circle.yy_=sign*(bx*t-cx*s);
        return circle;
    };
    std::mt19937_64 rng(seed);
    shuffle(points.begin(),points.end(),rng);
    EnclosingCircle circle;
    for(size_t i=0;i<points.size();++i)if(!circle.matches<false>(points[i])){
        circle=diameter(points[i],points[i]);
        for(size_t j=0;j<i;++j)if(!circle.matches<false>(points[j])){
            circle=diameter(points[i],points[j]);
            for(size_t k=0;k<j;++k)if(!circle.matches<false>(points[k]))circle=through(points[i],points[j],points[k]);
        }
    }
    if(circle.denominator_!=0){
        const long double denominator=2.L*static_cast<long double>(circle.denominator_);
        const long double x=static_cast<long double>(circle.xx_)/denominator;
        const long double y=static_cast<long double>(circle.yy_)/denominator;
        circle.x=circle.origin_.first+x;circle.y=circle.origin_.second+y;
        circle.radius=std::hypot(x,y);
    }
    return circle;
}

/*
細かい注意点
vpは整数座標の点列。点と照会座標の絶対値は10^9以下。重複点や共線な点も扱う。
空の場合は中心(0,0)・半径0。空入力から作った円の判定はどちらもfalse。
内部の包含・円周判定は整数で厳密に行う。公開x,y,radiusはlong doubleの近似値。
乱択で入力順を混ぜる。seedを固定すると同じ処理順を再現できる。
構築時の座標範囲は先に確認する。包含判定の差の二乗和は64ビット、比較は128ビットで行う。

使える関数一覧
minimum_enclosing_circle(points,seed=random_device{}()); // EnclosingCircle: 最小包含円
circle.x, circle.y, circle.radius;   // long double: 中心と半径 O(1)
circle.contains(point);               // bool: 円周を含む内部判定 O(1)
circle.on_boundary(point);            // bool: 円周上か O(1)
構築は期待O(N)時間、最悪O(N^3)。点列のコピーを含む追加領域O(N+1)。

基本の関数
auto circle=minimum_enclosing_circle(vp{{0,0},{0,2},{2,0},{2,2}},4869);
assert(std::abs(circle.radius-std::sqrt(2.L))<1e-12L);
assert(circle.on_boundary({0,2}) && !circle.on_boundary({1,1}));
*/
