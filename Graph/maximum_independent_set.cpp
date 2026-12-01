std::vector<int> maximum_independent_set(int n, const std::vector<std::pair<int,int>>& edges) {
    if (n < 0 || n > 40) std::abort();
    std::vector<std::uint64_t> neighbors(n);
    std::uint64_t allowed = (std::uint64_t{1} << n)-1;
    for (auto [u,v] : edges) {
        if (u < 0 || u >= n || v < 0 || v >= n) std::abort();
        if (u == v) allowed &= ~(std::uint64_t{1} << u);
        else {
            neighbors[u] |= std::uint64_t{1} << v;
            neighbors[v] |= std::uint64_t{1} << u;
        }
    }
    const int left_size = n/2;
    const int right_size = n-left_size;
    const unsigned left_mask = (1u << left_size)-1;
    const unsigned count_unit = 1u << right_size;
    const unsigned right_mask = count_unit-1;
    std::vector<unsigned> best_right(count_unit);
    for (unsigned mask = 1; mask < best_right.size(); ++mask) {
        const int i = std::countr_zero(mask)+left_size;
        const unsigned rest = mask & (mask-1);
        const unsigned skip = best_right[rest];
        best_right[mask] = skip;
        if ((allowed >> i & 1) == 0) continue;
        const unsigned take = (mask ^ rest) |
                              (best_right[rest & ~static_cast<unsigned>(neighbors[i] >> left_size)] + count_unit);
        if ((take >> right_size) > (skip >> right_size)) best_right[mask] = take;
    }

    std::uint64_t optimum = 0;
    int best_size = 0;
    auto search = [&](auto&& self, unsigned candidates, unsigned right, unsigned chosen, int count) -> void {
        const unsigned right_best = best_right[right];
        const int total = count + static_cast<int>(right_best >> right_size);
        if (total + std::popcount(candidates) <= best_size) return;
        if (candidates == 0) {
            best_size = total;
            optimum = (std::uint64_t{right_best & right_mask} << left_size) | chosen;
            return;
        }
        const int v = std::countr_zero(candidates);
        const unsigned rest = candidates & (candidates-1);
        self(self,rest & ~static_cast<unsigned>(neighbors[v]),
             right & ~static_cast<unsigned>(neighbors[v] >> left_size),chosen | (1u << v),count+1);
        self(self,rest,right,chosen,count);
    };
    search(search,static_cast<unsigned>(allowed) & left_mask,
           static_cast<unsigned>(allowed >> left_size),0,0);

    std::vector<int> result;
    for (; optimum != 0; optimum &= optimum-1) result.push_back(std::countr_zero(optimum));
    return result;
}

template<class Entry>
    requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
std::vector<int> maximum_independent_set(const std::vector<std::vector<Entry>>& adjacency){
    if(adjacency.size()>static_cast<std::size_t>(INT_MAX))std::abort();
    const int n=static_cast<int>(adjacency.size());
    std::vector<std::pair<int,int>> edges;
    for(int u=0;u<n;++u){
        bool unmatched_loop=false;
        for(const auto& entry:adjacency[u]){
            long long v;
            if constexpr(std::same_as<Entry,long long>)v=entry;
            else v=entry.first;
            if(v<0||v>=n)std::abort();
            if(u<v||(u==v&&(unmatched_loop=!unmatched_loop)))edges.emplace_back(u,static_cast<int>(v));
        }
        if(unmatched_loop)std::abort();
    }
    return maximum_independent_set(n,edges);
}

/*
細かい注意点
無向グラフ。頂点番号は0-indexed、0<=N<=40。自己ループのある頂点は選ばない。重複辺は可。
最大集合を1つ返す。頂点は昇順。

隣接リスト版はgraph/Graph。無向辺は両方向に登録する。Graphの辺重みは使わない。
自己ループは同じ行に2項目で1本。

使える関数一覧
maximum_independent_set(n,edges); // vector<int>: 最大独立集合 O(M+2^ceil(N/2)) 時間・O(N+2^ceil(N/2)) 領域

maximum_independent_set(g); // graph/Graphから同じ操作。隣接リストの読み取りはO(N+M)

基本の関数
auto selected=maximum_independent_set(4,{{0,1},{1,2},{2,3}});
if(selected.size()!=2)std::abort();
*/
