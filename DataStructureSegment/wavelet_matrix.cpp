template<class T = long long>
struct WaveletMatrix {
    int n;
    int sigma;
    int log;

    vector<T> values;
    vector<vector<int>> bit_sum;
    vector<int> mid;

    WaveletMatrix() : n(0), sigma(0), log(0) {}

    explicit WaveletMatrix(const vector<T>& a) {
        build(a);
    }

    void build(const vector<T>& a) {
        if (a.size() >= static_cast<size_t>(INT_MAX)) std::abort();
        n = static_cast<int>(a.size());
        if (&a == &values) {
            const auto copy = a;
            build(copy);
            return;
        }
        vector<int> cur;
        if constexpr (std::integral<T>) {
            assign_integral_codes(a,cur);
        } else {
            values = a;
            sort(values.begin(), values.end());
            values.erase(unique(values.begin(), values.end()),values.end());
            if(values.size()>1){
                cur.resize(n);
                for(int i=0;i<n;++i)cur[i]=lower_bound(values.begin(),values.end(),a[i])-values.begin();
            }
        }

        sigma = values.size();

        log = 0;
        while ((1LL << log) < max(1, sigma)) {
            log++;
        }
        if (log == 0) {
            bit_sum.clear();
            mid.clear();
            return;
        }

        bit_sum.assign(
            log,
            vector<int>(n + 1, 0)
        );

        mid.assign(log, 0);

        vector<int> next(n);
        for (int level = log - 1; level > 0; level--) {
            int lo = 0, hi = n - 1;
            auto& prefix = bit_sum[level];
            for (int i = 0; i < n; i++) {
                const int code = cur[i];
                const int bit = (code >> level) & 1;
                prefix[i + 1] = prefix[i] + bit;
                next[lo] = next[hi] = code;
                lo += 1 - bit;
                hi -= bit;
            }
            mid[level] = lo;
            reverse(next.begin() + lo, next.end());
            cur.swap(next);
        }
        auto& prefix=bit_sum[0];
        for(int i=0;i<n;++i)prefix[i+1]=prefix[i]+(cur[i]&1);
        mid[0]=n-prefix[n];
    }

private:
    void assign_integral_codes(const vector<T>& a,vector<int>& codes) requires std::integral<T> {
        values.clear();
        if(a.empty())return;
        if constexpr(sizeof(T)<=sizeof(uint64_t)){
            const auto [smallest,largest]=minmax_element(a.begin(),a.end());
            const auto base=static_cast<uint64_t>(*smallest);
            const auto span=static_cast<uint64_t>(*largest)-base;
            if(span==0){values.push_back(*smallest);return;}
            if(span<static_cast<uint64_t>(n)*2){
                vector<int> table(span+1,-1);
                for(T x:a)table[static_cast<uint64_t>(x)-base]=0;
                for(size_t i=0;i<table.size();++i)if(table[i]==0){
                    table[i]=values.size();
                    values.push_back(static_cast<T>(base+i));
                }
                codes.resize(n);
                for(int i=0;i<n;++i)codes[i]=table[static_cast<uint64_t>(a[i])-base];
                return;
            }
        }
        vector<pair<T,int>> indexed;
        indexed.reserve(n);
        for(int i=0;i<n;++i)indexed.emplace_back(a[i],i);
        sort(indexed.begin(),indexed.end());
        values.reserve(n);
        codes.resize(n);
        for(auto [value,index]:indexed){
            if(values.empty()||values.back()!=value)values.push_back(value);
            codes[index]=values.size()-1;
        }
    }

public:

    int ones(int level, int l, int r) const {
        return
            bit_sum[level][r] -
            bit_sum[level][l];
    }

    int zeros(int level, int l, int r) const {
        return (r - l) - ones(level, l, r);
    }

    T access(int k) const {
        do { if (!(0 <= k && k < n)) std::abort(); } while (false);

        int x = 0;

        for (int level = log - 1; level >= 0; level--) {
            int bit =
                bit_sum[level][k + 1] -
                bit_sum[level][k];

            int one_before =
                bit_sum[level][k];

            if (bit == 0) {
                k -= one_before;
            } else {
                x |= (1 << level);
                k =
                    mid[level] +
                    one_before;
            }
        }

        return values[x];
    }

    int count(const T& x, int l, int r) const {
        do { if (!(0 <= l && l <= r && r <= n)) std::abort(); } while (false);

        int id =
            lower_bound(
                values.begin(),
                values.end(),
                x
            ) - values.begin();

        if (
            id == sigma ||
            values[id] != x
        ) {
            return 0;
        }

        for (int level = log - 1; level >= 0; level--) {
            int one_l = bit_sum[level][l];
            int one_r = bit_sum[level][r];

            if ((id >> level) & 1) {
                l = mid[level] + one_l;
                r = mid[level] + one_r;
            } else {
                l -= one_l;
                r -= one_r;
            }
        }

        return r - l;
    }

    int range_freq_code(
        int l,
        int r,
        int upper
    ) const {
        if (upper <= 0) return 0;
        if (upper >= sigma) return r - l;

        int ret = 0;

        for (int level = log - 1; level >= 0; level--) {
            int one_l = bit_sum[level][l];
            int one_r = bit_sum[level][r];

            int zero_l = l - one_l;
            int zero_r = r - one_r;

            if ((upper >> level) & 1) {
                ret += zero_r - zero_l;

                l = mid[level] + one_l;
                r = mid[level] + one_r;
            } else {
                l = zero_l;
                r = zero_r;
            }
        }

        return ret;
    }

    int range_freq(
        int l,
        int r,
        const T& upper
    ) const {
        do { if (!(0 <= l && l <= r && r <= n)) std::abort(); } while (false);

        int id =
            lower_bound(
                values.begin(),
                values.end(),
                upper
            ) - values.begin();

        return range_freq_code(l, r, id);
    }

    int range_freq(
        int l,
        int r,
        const T& lower,
        const T& upper
    ) const {
        do { if (!(0 <= l && l <= r && r <= n)) std::abort(); } while (false);

        return
            range_freq(l, r, upper) -
            range_freq(l, r, lower);
    }

    T kth_smallest(
        int l,
        int r,
        int k
    ) const {
        do { if (!(0 <= l && l <= r && r <= n)) std::abort(); } while (false);
        do { if (!(0 <= k && k < r - l)) std::abort(); } while (false);

        int x = 0;

        for (int level = log - 1; level >= 0; level--) {
            int one_l = bit_sum[level][l];
            int one_r = bit_sum[level][r];

            int zero_l = l - one_l;
            int zero_r = r - one_r;

            int zero_count = zero_r - zero_l;

            if (k < zero_count) {
                l = zero_l;
                r = zero_r;
            } else {
                k -= zero_count;

                x |= (1 << level);

                l = mid[level] + one_l;
                r = mid[level] + one_r;
            }
        }

        return values[x];
    }

    T kth_largest(
        int l,
        int r,
        int k
    ) const {
        do { if (!(0 <= l && l <= r && r <= n)) std::abort(); } while (false);
        do { if (!(0 <= k && k < r - l)) std::abort(); } while (false);

        return kth_smallest(
            l,
            r,
            (r - l - 1) - k
        );
    }

    optional<T> prev_value(
        int l,
        int r,
        const T& upper
    ) const {
        do { if (!(0 <= l && l <= r && r <= n)) std::abort(); } while (false);

        int cnt = range_freq(l, r, upper);

        if (cnt == 0) {
            return nullopt;
        }

        return kth_smallest(
            l,
            r,
            cnt - 1
        );
    }

    optional<T> next_value(
        int l,
        int r,
        const T& lower
    ) const {
        do { if (!(0 <= l && l <= r && r <= n)) std::abort(); } while (false);

        int cnt = range_freq(l, r, lower);

        if (cnt == r - l) {
            return nullopt;
        }

        return kth_smallest(
            l,
            r,
            cnt
        );
    }

    int size() const {
        return n;
    }
};

/*
細かい注意点
静的配列用、0-indexed、区間は[l,r)。構築後の点更新は不可。
構築の入力長はINT_MAX未満。各段の安定分割の作業配列を使い回す。
内部で座標圧縮するため、負数・long longも使用できる。
kth_smallest/kth_largestは0<=k<r-l。prev/nextが存在しなければnullopt。
64ビット以下の整数で値の幅が2N未満なら直接参照で圧縮し、構築はO(NB)。Bは順位のビット数（最低1）。

使える関数一覧
WaveletMatrix<ll> wm(A);                       // 配列 A から構築 O(N log N)

wm.access(i);                                  // A[i] を取得 O(log N)

wm.count(x,l,r);                               // A[l,r) に値 x が何個あるか O(log N)

wm.range_freq(l,r,upper);                      // A[l,r) で x < upper の要素数 O(log N)
wm.range_freq(l,r,lower,upper);                // A[l,r) で lower <= x < upper の要素数 O(log N)

wm.kth_smallest(l,r,k);                        // A[l,r) の 0-indexed k 番目に小さい値 O(log N)
wm.kth_largest(l,r,k);                         // A[l,r) の 0-indexed k 番目に大きい値 O(log N)

wm.prev_value(l,r,upper);                      // A[l,r) で upper 未満の最大値
                                                // 存在しなければ nullopt O(log N)

wm.next_value(l,r,lower);                      // A[l,r) で lower 以上の最小値
                                                // 存在しなければ nullopt O(log N)

wm.size();                                     // 配列長 O(1)

基本の関数
WaveletMatrix<ll> wm(vl{3,1,4,1,5});
auto value = wm.kth_smallest(0,5,2);          // 3
auto count = wm.count(1,0,5);                 // 2
auto less = wm.range_freq(0,5,3);             // 2
*/
