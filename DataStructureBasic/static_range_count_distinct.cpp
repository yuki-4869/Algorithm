template<class T>
std::vector<int> static_range_count_distinct(const std::vector<T>& values,
                                             const std::vector<std::pair<int,int>>& queries) {
    if (values.size() >= static_cast<std::size_t>(INT_MAX) ||
        queries.size() > static_cast<std::size_t>(INT_MAX)) std::abort();
    const int q = static_cast<int>(queries.size());
    int end = 0;
    for (auto [l,r] : queries) {
        if (l < 0 || r < l || static_cast<std::size_t>(r) > values.size()) std::abort();
        if (l != r) end = std::max(end,r);
    }
    std::vector<int> result(q);
    if (end == 0) return result;
    auto sweep = [&](auto index_at, std::size_t key_count) {
        std::vector<int> head(end+1,-1), next(q);
        for (int i = 0; i < q; ++i) {
            const auto [l,r] = queries[i];
            if (l == r) continue;
            next[i] = head[r];
            head[r] = i;
        }
        std::vector<int> last(key_count,-1);
        atcoder::fenwick_tree<int> obsolete(end);
        int duplicates = 0;
        for (int r = 1; r <= end; ++r) {
            const auto index = index_at(r-1);
            if (last[index] != -1) {
                obsolete.add(last[index],1);
                ++duplicates;
            }
            last[index] = r-1;
            for (int i = head[r]; i != -1; i = next[i]) {
                const int l = queries[i].first;
                result[i] = (r-l) - (duplicates-obsolete.sum(0,l));
            }
        }
    };
    if constexpr (std::integral<T> && sizeof(T) <= sizeof(std::uint64_t)) {
        const auto [min_it,max_it] = std::minmax_element(values.begin(),values.begin()+end);
        const auto base = static_cast<std::uint64_t>(*min_it);
        const auto span = static_cast<std::uint64_t>(*max_it)-base;
        if (span < static_cast<std::uint64_t>(end)*2) {
            sweep([&](int i) { return static_cast<std::uint64_t>(values[i])-base; }, span+1);
            return result;
        }
        std::vector<int> ranks(end);
        int key_count = 0;
        {
            std::vector<std::pair<T,int>> ordered;
            ordered.reserve(end);
            for (int i = 0; i < end; ++i) ordered.emplace_back(values[i],i);
            std::sort(ordered.begin(),ordered.end());
            for (int i = 0; i < end; ++i) {
                if (i == 0 || ordered[i-1].first != ordered[i].first) ++key_count;
                ranks[ordered[i].second] = key_count-1;
            }
        }
        if (key_count == end) {
            for (int i = 0; i < q; ++i) result[i] = queries[i].second-queries[i].first;
        } else {
            sweep([&](int i) { return ranks[i]; }, key_count);
        }
    } else {
        std::vector<T> keys(values.begin(),values.begin()+end);
        std::sort(keys.begin(),keys.end());
        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
        sweep([&](int i) {
            return std::lower_bound(keys.begin(),keys.end(),values[i])-keys.begin();
        }, keys.size());
    }
    return result;
}

/*
細かい注意点
各クエリは0始まりの半開区間[l,r)。空区間の答えは0。処理はオフライン。
Tの大小比較と等値比較は整合していること。codecfではatcoder/fenwicktreeを追加。
空区間を除く最大右端まで処理し、直前の同値出現位置だけをFenwick木で記録する。
値の範囲が狭い整数列では値と最小値の差を添字に使う。Nは処理対象の最大右端。
値の幅が広い整数列では値と添字を一度だけソートし、全て異なる場合は区間長を返す。

使える関数一覧
static_range_count_distinct(values,queries); // vector<int>: クエリ順の種類数 O((N+Q)log(N+2)) 時間、O(N+Q) 領域

基本の関数
auto count=static_range_count_distinct(std::vector<int>{1,2,1,3},{{0,3},{1,4},{2,2}});
if(count!=std::vector<int>{2,3,0})std::abort();
*/
