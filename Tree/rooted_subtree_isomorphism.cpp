std::vector<int> rooted_subtree_ids(const std::vector<int>& parent) {
    if (parent.size() > static_cast<std::size_t>(INT_MAX)) std::abort();
    const int n = static_cast<int>(parent.size());
    std::vector<int> offset(static_cast<std::size_t>(n)+1);
    std::vector<int> order;
    order.reserve(n);
    for (int v = 0; v < n; ++v) {
        const int u = parent[v];
        if (u == -1) order.push_back(v);
        else {
            if (u < 0 || u >= n || u == v) std::abort();
            ++offset[u+1];
        }
    }
    std::partial_sum(offset.begin(),offset.end(),offset.begin());
    std::vector<int> children(offset.back());
    {
        auto cursor = offset;
        for (int v = 0; v < n; ++v) {
            if (parent[v] != -1) children[cursor[parent[v]]++] = v;
        }
    }
    for (std::size_t i = 0; i < order.size(); ++i) {
        const int v = order[i];
        for (int j = offset[v]; j < offset[v+1]; ++j) order.push_back(children[j]);
    }
    if (order.size() != parent.size()) std::abort();
    std::vector<int> ids(n), single(n,-1), signature;
    std::map<std::uint64_t,int> pairs;
    std::map<std::vector<int>,int> signatures;
    int next_id = 0, leaf = -1;
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        const int v = *it;
        const int begin = offset[v], end = offset[v+1];
        if (end-begin <= 1) {
            int& id = begin == end ? leaf : single[ids[children[begin]]];
            if (id == -1) id = next_id++;
            ids[v] = id;
        } else if(end-begin==2){
            const auto [a,b]=std::minmax(ids[children[begin]],ids[children[begin+1]]);
            const auto key=(std::uint64_t(a)<<32)|std::uint32_t(b);
            const auto [position,inserted]=pairs.try_emplace(key,next_id);
            ids[v]=position->second;
            if(inserted)++next_id;
        } else {
            signature.clear();
            for (int i = begin; i < end; ++i) signature.push_back(ids[children[i]]);
            std::sort(signature.begin(),signature.end());
            const auto [position,inserted] = signatures.try_emplace(signature,next_id);
            ids[v] = position->second;
            if (inserted) ++next_id;
        }
    }
    return ids;
}

/*
細かい注意点
parent[v]は親の0始まり頂点番号、根は-1。木・森・空入力に対応。親番号に大小関係は不要。
子の順序を区別しない。同じ呼び出し内で、根付き部分木が同型である場合に限りIDが一致する。
葉と子が1つの形は配列で分類し、子が複数あるときはソートしたID列を照合する。
子2個のIDの組を一つの64 bitキーとして扱う。

使える関数一覧
rooted_subtree_ids(parent); // vector<int>: 各頂点の部分木の同型ID。0から連番
                            // 時間O(N log(N+2))、追加領域O(N)。すべての頂点で子が高々1つなら時間O(N)

基本の関数
auto ids=rooted_subtree_ids({-1,0,0,1,2});
if(ids[1]!=ids[2] || ids[3]!=ids[4] || ids[0]==ids[1])std::abort();
*/
