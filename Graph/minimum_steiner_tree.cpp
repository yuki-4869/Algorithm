struct SteinerTreeResult {
    long long weight = 0;
    std::vector<int> edge_ids;
};

std::optional<SteinerTreeResult> minimum_steiner_tree(
        int n, const std::vector<std::tuple<int,int,long long>>& edges,
        std::vector<int> terminals) {
    if (n < 0 || edges.size() > static_cast<std::size_t>(INT_MAX)) std::abort();
    std::sort(terminals.begin(),terminals.end());
    terminals.erase(std::unique(terminals.begin(),terminals.end()),terminals.end());
    for (int v : terminals) if (v < 0 || v >= n) std::abort();
    if (terminals.size() > 20) std::abort();
    struct Arc { int to,id; long long weight; };
    std::vector<std::vector<Arc>> adj(n);
    for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
        auto [u,v,w] = edges[i];
        if (u < 0 || v < 0 || u >= n || v >= n || w < 0) std::abort();
        adj[u].push_back({v,i,w});
        adj[v].push_back({u,i,w});
    }
    if (terminals.size() <= 1) return SteinerTreeResult{};

    constexpr long long infinity = LLONG_MAX;
    const int root = terminals.back();
    terminals.pop_back();
    const int masks = 1 << terminals.size();
    std::vector<std::vector<long long>> dist(masks,std::vector<long long>(n,infinity));
    std::vector<std::vector<int>> trace(masks,std::vector<int>(n));
    for (int i = 0; i < static_cast<int>(terminals.size()); ++i) dist[1<<i][terminals[i]] = 0;
    using State = std::pair<long long,int>;
    const std::greater<State> greater;
    std::vector<State> queue;
    queue.reserve(n);
    for (int mask = 1; mask < masks; ++mask) {
        auto& costs = dist[mask];
        auto& prev = trace[mask];
        const int lower_bits = mask ^ std::bit_floor(static_cast<unsigned>(mask));
        for (int a = lower_bits; a != 0; a = (a-1)&lower_bits) {
            const auto& left = dist[a];
            const auto& right = dist[mask^a];
            for (int v = 0; v < n; ++v) {
                const auto sum = static_cast<unsigned long long>(left[v])+right[v];
                if (sum < static_cast<unsigned long long>(costs[v])) {
                    costs[v] = static_cast<long long>(sum);
                    prev[v] = a;
                }
            }
        }
        for (int v = 0; v < n; ++v) if (costs[v] != infinity) queue.emplace_back(costs[v],v);
        std::make_heap(queue.begin(),queue.end(),greater);
        while (!queue.empty()) {
            std::pop_heap(queue.begin(),queue.end(),greater);
            const auto [d,u] = queue.back();
            queue.pop_back();
            if (d != costs[u]) continue;
            if (mask == masks-1 && u == root) break;
            for (const auto [v,id,w] : adj[u]) {
                const auto sum = static_cast<unsigned long long>(d)+w;
                if (sum < static_cast<unsigned long long>(costs[v])) {
                    costs[v] = static_cast<long long>(sum);
                    prev[v] = -1-id;
                    queue.emplace_back(costs[v],v);
                    std::push_heap(queue.begin(),queue.end(),greater);
                }
            }
        }
    }

    const auto best = dist.back()[root];
    if (best == infinity) return std::nullopt;
    std::vector<std::pair<int,int>> pending{{masks-1,root}};
    std::vector<std::vector<bool>> used(masks,std::vector<bool>(n));
    atcoder::dsu components(n);
    SteinerTreeResult result{best,{}};
    while (!pending.empty()) {
        const auto [mask,v] = pending.back();
        pending.pop_back();
        if (used[mask][v]) continue;
        used[mask][v] = true;
        const int from = trace[mask][v];
        if (from > 0) {
            pending.emplace_back(from,v);
            pending.emplace_back(mask^from,v);
        } else if (from < 0) {
            const int id = -1-from;
            const auto [a,b,w] = edges[id];
            if (!components.same(a,b)) {
                components.merge(a,b);
                result.edge_ids.push_back(id);
            }
            pending.emplace_back(mask,a^b^v);
        }
    }
    return result;
}

template<class Entry>
    requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
std::optional<SteinerTreeResult> minimum_steiner_tree(const std::vector<std::vector<Entry>>& adjacency,std::vector<int> terminals){
    if(adjacency.size()>static_cast<std::size_t>(INT_MAX))std::abort();
    const int n=static_cast<int>(adjacency.size());
    std::vector<std::tuple<int,int,long long>> edges;
    for(int u=0;u<n;++u){
        bool unmatched_loop=false;
        for(const auto& entry:adjacency[u]){
            long long v,weight;
            if constexpr(std::same_as<Entry,long long>){v=entry;weight=1;}
            else{v=entry.first;weight=entry.second;}
            if(v<0||v>=n)std::abort();
            if(u<v||(u==v&&(unmatched_loop=!unmatched_loop)))edges.emplace_back(u,static_cast<int>(v),weight);
        }
        if(unmatched_loop)std::abort();
    }
    return minimum_steiner_tree(n,edges,std::move(terminals));
}

/*
細かい注意点
0始まりの無向グラフ。辺は(a,b,非負重み)、順番が辺ID。Kは重複除外後の指定頂点数。
K<=20。計算量・領域はKに対し指数的なので、実際の使える上限はNとMによる。
解の重みがLLONG_MAX以上、または指定頂点を結べない場合はnullopt。K<=1では重み0。
codecfではatcoder/dsuを追加。

隣接リスト版はgraph/Graph。無向辺は両方向に登録する。graphの辺の重みは1、Graphの重みを使用する。
自己ループは同じ行に2項目で1本。

隣接リスト版の辺番号はu<vの項目と各自己ループの先頭を頂点順・行内順に読んだ順番。
指定頂点を1つ固定し、他の指定頂点の部分集合でDPを行う。全体の状態は固定した頂点で求める。

使える関数一覧
minimum_steiner_tree(n,edges,terminals); // optional<SteinerTreeResult>: 最小重みで指定頂点を結ぶ木
                                        // O(3^K N+2^K (N+M) log(N+M+2))、領域O(2^K N+M)
result->weight;                         // long long: 最小重み
result->edge_ids;                       // vector<int>: 採用した入力辺番号

minimum_steiner_tree(g,terminals); // graph/Graphから同じ操作。隣接リストの読み取りはO(N+M)

基本の関数
auto result=minimum_steiner_tree(4,{{0,3,1},{1,3,1},{2,3,1},{0,1,9}}, {0,1,2});
if(!result || result->weight!=3 || result->edge_ids.size()!=3)std::abort();
*/
