struct ManhattanMSTResult {
    __int128 weight = 0;
    std::vector<std::pair<int,int>> edges;
};

namespace manhattan_mst_detail {
    class ActiveRanks {
        size_t count;
        std::vector<std::vector<std::uint64_t>> levels;
    public:
        explicit ActiveRanks(size_t n):count(n){
            while(n>0){
                n=(n+63)/64;
                levels.emplace_back(n);
                if(n==1)break;
            }
        }

        void set(size_t i,bool present){
            for(auto& words:levels){
                const size_t word=i/64;
                const auto mask=std::uint64_t(1)<<(i%64);
                const auto before=words[word];
                words[word]=present?before|mask:before&~mask;
                if((before!=0)==(words[word]!=0))break;
                i=word;
            }
        }

        size_t lower_bound(size_t i)const{
            for(size_t level=0;level<levels.size();++level){
                const size_t word=i/64;
                if(word>=levels[level].size())return count;
                const auto bits=levels[level][word]&(~std::uint64_t(0)<<(i%64));
                if(bits==0){i=word+1;continue;}
                size_t index=64*word+std::countr_zero(bits);
                for(size_t j=level;j>0;--j)index=64*index+std::countr_zero(levels[j-1][index]);
                return index;
            }
            return count;
        }
    };
}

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
        auto compress=[&](bool first){
            for(int i=0;i<n;++i)order[i]={-(first?rotated[i].first:rotated[i].second),i};
            std::sort(order.begin(),order.end());
            std::vector<int> ranks(n);
            int count=0;
            for(int i=0;i<n;++i){
                if(i==0||order[i].first!=order[i-1].first)++count;
                ranks[order[i].second]=count-1;
            }
            return std::pair{std::move(ranks),count};
        };
        const auto [rank_x,count_x]=compress(true);
        const auto [rank_y,count_y]=compress(false);
        std::vector<int> at(std::max(count_x,count_y));
        for (int direction=0;direction<4;++direction) {
            for (int u=0;u<n;++u) order[u]={rotated[u].first+rotated[u].second,u};
            std::sort(order.begin(),order.end());
            const bool x_order=direction==1||direction==2;
            const size_t count=x_order?count_x:count_y;
            manhattan_mst_detail::ActiveRanks sweep(count);
            for (const auto& entry : order) {
                const int u=entry.second;
                const auto [xu,yu]=rotated[u];
                const size_t rank=x_order?rank_x[u]:(direction==0?rank_y[u]:count_y-1-rank_y[u]);
                auto position=sweep.lower_bound(rank);
                while(position!=count){
                    const int v=at[position];
                    const auto [xv,yv]=rotated[v];
                    const Coordinate dx=xu-xv,dy=yu-yv;
                    if(dx<dy)break;
                    candidates.emplace_back(dx+dy,u,v);
                    sweep.set(position,false);
                    position=sweep.lower_bound(position+1);
                }
                at[rank]=u;
                sweep.set(rank,true);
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
有効な圧縮座標を階層ビット集合で管理する。

使える関数一覧
manhattan_mst(points); // ManhattanMSTResult: 最小全域木を構築 O(N log(N+1)) 時間・O(N) 領域
result.weight;         // __int128: 木の総重み O(1)
result.edges;          // vector<pair<int,int>>: 採用した端点の組 O(1) 参照

基本の関数
auto result=manhattan_mst({{0,0},{2,0},{2,1}});
if(result.weight!=3 || result.edges.size()!=2)std::abort();
*/
