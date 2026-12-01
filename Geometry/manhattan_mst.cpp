struct ManhattanMSTResult {
    __int128 weight = 0;
    std::vector<std::pair<int,int>> edges;
};

ManhattanMSTResult manhattan_mst(const std::vector<std::pair<long long,long long>>& points) {
    if (points.size() > static_cast<std::size_t>(INT_MAX)) std::abort();
    const int n = static_cast<int>(points.size());
    bool narrow=true;
    constexpr long long bound=LLONG_MAX/4;
    for (auto [x,y] : points) {
        if (x < -bound || x > bound || y < -bound || y > bound) {
            narrow=false;
            break;
        }
    }
    auto build=[&]<class Coordinate>() -> ManhattanMSTResult {
        std::vector<std::pair<Coordinate,Coordinate>> rotated(points.begin(), points.end());
        std::vector<std::tuple<Coordinate,int,int>> candidates;
        candidates.reserve(n);
        std::vector<std::pair<Coordinate,int>> order(n);
        for (int direction=0;direction<4;++direction) {
            for (int u=0;u<n;++u) order[u]={rotated[u].first+rotated[u].second,u};
            std::sort(order.begin(),order.end());
            std::map<Coordinate,int> sweep;
            for (const auto& entry : order) {
                const int u=entry.second;
                const auto [xu,yu]=rotated[u];
                auto it=sweep.lower_bound(-yu);
                while(it!=sweep.end()){
                    const int v=it->second;
                    const auto [xv,yv]=rotated[v];
                    const Coordinate dx=xu-xv,dy=yu-yv;
                    if(dx<dy)break;
                    candidates.emplace_back(dx+dy,u,v);
                    it=sweep.erase(it);
                }
                sweep.insert_or_assign(it,-yu,u);
            }
            for(auto& [x,y]:rotated){
                if(direction&1)x=-x;
                else std::swap(x,y);
            }
        }
        std::sort(candidates.begin(),candidates.end());
        atcoder::dsu components(n);
        ManhattanMSTResult result;
        if(n>0)result.edges.reserve(n-1);
        for(auto [cost,u,v]:candidates){
            const int a=components.leader(u),b=components.leader(v);
            if(a==b)continue;
            components.merge(a,b);
            result.weight+=cost;
            result.edges.emplace_back(u,v);
            if(result.edges.size()==static_cast<std::size_t>(n-1))break;
        }
        return result;
    };
    if(narrow)return build.template operator()<long long>();
    return build.template operator()<__int128>();
}

/*
細かい注意点
頂点番号は入力順の0-indexed。重複座標・負座標にも対応。空入力の重みは0。
座標はlong long。座標変換と辺重みは値域に応じて64ビットまたは128ビットで計算し、総和は__int128で返す。
点数はINT_MAX以下。
codecfではatcoder/dsuを追加で読む。

使える関数一覧
manhattan_mst(points); // ManhattanMSTResult: 最小全域木を構築 O(N log(N+1)) 時間・O(N) 領域
result.weight;         // __int128: 木の総重み O(1)
result.edges;          // vector<pair<int,int>>: 採用した端点の組 O(1) 参照

基本の関数
auto result=manhattan_mst({{0,0},{2,0},{2,1}});
if(result.weight!=3 || result.edges.size()!=2)std::abort();
*/
