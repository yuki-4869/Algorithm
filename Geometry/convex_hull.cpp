vector<pll> convex_hull(vector<pll> points,bool keep_collinear=false){
    bool narrow=true;
    for(auto [x,y]:points){
        if(x<-1000000000000000000LL||x>1000000000000000000LL||y<-1000000000000000000LL||y>1000000000000000000LL)std::abort();
        narrow=narrow&&(x>=-1000000000LL&&x<=1000000000LL&&y>=-1000000000LL&&y<=1000000000LL);
    }
    if(!is_sorted(points.begin(),points.end()))sort(points.begin(),points.end());
    points.erase(unique(points.begin(),points.end()),points.end());
    if(points.size()<=2)return points;
    auto build=[&]<class Coordinate>() -> vector<pll> {
        auto turn=[](const pll&a,const pll&b,const pll&c)->Coordinate{
            return (Coordinate(b.first)-a.first)*(Coordinate(c.second)-a.second)
                 - (Coordinate(b.second)-a.second)*(Coordinate(c.first)-a.first);
        };
        if(keep_collinear&&all_of(points.begin()+1,points.end()-1,[&](const pll& p){
            return turn(points.front(),points.back(),p)==0;
        }))return std::move(points);
        vector<pll> hull;
        auto append=[&](const pll& p,size_t first){
            while(hull.size()-first>=2){
                const auto cross=turn(hull[hull.size()-2],hull.back(),p);
                if(cross>0||(keep_collinear&&cross==0))break;
                hull.pop_back();
            }
            hull.push_back(p);
        };
        for(const auto& p:points)append(p,0);
        const size_t upper_start=hull.size()-1;
        for(auto it=points.rbegin()+1;it!=points.rend();++it)append(*it,upper_start);
        hull.pop_back();
        return hull;
    };
    if(narrow)return build.template operator()<ll>();
    return build.template operator()<LL>();
}

/*
細かい注意点
各点はpll=(x,y)。座標は整数で各成分の絶対値が10^18以下。範囲外はメッセージなしで停止。
ll,LL,pllは基本テンプレートの型エイリアスを使用。追加includeは不要。
入力は値渡しで元の列を変更しない。重複座標は1点にまとめ、元の添字は返さない。
辞書順最小の点から反時計回り。末尾に始点を重ねない。返り値の添字は0-indexed。
keep_collinear=falseは辺の途中の点を除外、trueは境界上の入力点をすべて残す。
全点が一直線ならfalseは両端、trueは辞書順の全点。空入力は空、同一点のみなら1点。
入力が辞書順なら走査は線形。各座標の絶対値が10^9以下なら外積を64ビットで計算する。
浮動小数点・誤差判定・点の動的追加削除には非対応。

使える関数一覧
vector<pll> convex_hull(points,keep_collinear=false); // 凸包の座標列を返す O(N log N)時間・O(N)領域

基本の関数
vector<pll> points={{0,0},{1,0},{2,0},{2,2},{0,2},{1,1},{0,0}};
auto hull=convex_hull(points);      // {{0,0},{2,0},{2,2},{0,2}}
auto boundary=convex_hull(points,true); // {{0,0},{1,0},{2,0},{2,2},{0,2}}
*/
