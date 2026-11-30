class FWHT {
    using ll = long long;
    using i128 = __int128_t;

    static bool pow2(int n) { return n > 0 && !(n & (n - 1)); }

    static int ceil_pow2(size_t n) {
        if (n > (1u << 30)) std::abort();
        return static_cast<int>(std::bit_ceil(n));
    }

    static ll inv_mod(ll a, ll mod) {
        ll b = mod;
        i128 x = 1, y = 0;
        while (b) {
            ll q = a / b;
            tie(a, b) = pair{b, a % b};
            tie(x, y) = pair{y, x - (i128)q * y};
        }
        do { if (!(a == 1)) std::abort(); } while (false);
        x %= mod;
        if (x < 0) x += mod;
        return (ll)x;
    }

    static void butterflies_mod(vector<ll>& a, std::uint64_t mod) {
        const int n = a.size();
        for (int len = 1; len < n; len <<= 1)
            for (int i = 0; i < n; i += len << 1)
                for (int j = 0; j < len; ++j) {
                    const std::uint64_t x = a[i + j], y = a[i + len + j];
                    const std::uint64_t sum = x + y;
                    a[i + j] = static_cast<ll>(sum < mod ? sum : sum - mod);
                    a[i + len + j] = static_cast<ll>(x >= y ? x - y : x + mod - y);
                }
    }

    static void normalize_mod(vector<ll>& a, ll mod) {
        for (auto& x : a) {
            if (x < 0 || x >= mod) {
                x %= mod;
                if (x < 0) x += mod;
            }
        }
    }

    static void scale_mod(vector<ll>& a, ll mod) {
        const ll inverse = inv_mod(static_cast<ll>(a.size()), mod);
        for (auto& x : a) x = (i128)x * inverse % mod;
    }

public:
    template<class T>
    static void transform(vector<T>& a, bool inverse = false) {
        if (a.size() > (1u << 30)) std::abort();
        const int n = a.size();
        if (!pow2(n)) std::abort();

        for (int len = 1; len < n; len <<= 1)
            for (int i = 0; i < n; i += len << 1)
                for (int j = 0; j < len; j++) {
                    T x = a[i + j], y = a[i + len + j];
                    a[i + j] = x + y;
                    a[i + len + j] = x - y;
                }

        if (inverse) for (auto& x : a) x /= n;
    }

    template<class T>
    static vector<T> convolution(vector<T> a, vector<T> b) {
        if (a.empty() || b.empty()) return {};

        int n = ceil_pow2(max(a.size(), b.size()));
        a.resize(n); b.resize(n);

        transform(a);
        transform(b);
        for (int i = 0; i < n; i++) a[i] *= b[i];
        transform(a, true);

        return a;
    }

    static void transform_mod(vector<ll>& a, ll mod, bool inverse = false) {
        if (a.size() > (1u << 30)) std::abort();
        const int n = a.size();
        if (mod < 2 || !pow2(n)) std::abort();
        if (inverse && std::gcd((ll)n, mod) != 1) std::abort();
        normalize_mod(a, mod);
        butterflies_mod(a, mod);
        if (inverse) scale_mod(a, mod);
    }

    static vector<ll> convolution_mod(vector<ll> a, vector<ll> b, ll mod) {
        if (a.empty() || b.empty()) return {};

        int n = ceil_pow2(max(a.size(), b.size()));
        if (mod < 2 || std::gcd((ll)n, mod) != 1) std::abort();

        a.resize(n); b.resize(n);
        transform_mod(a, mod);
        transform_mod(b, mod);

        for (int i = 0; i < n; i++) a[i] = (i128)a[i] * b[i] % mod;
        butterflies_mod(a, mod);
        scale_mod(a, mod);

        return a;
    }
};

/*
細かい注意点
C[k]=Σ_{i xor j=k}A[i]B[j]。計算量O(N log N)。
convolutionはmax(|A|,|B|)以上の最小2冪へ0埋め。transform単体は非空の2冪長を渡す。変換長は2^30以下。
通常版はlong long/double/modintなどに対応。途中計算が型の範囲に収まること。
mod版は2<=mod<=LLONG_MAX。逆変換にはgcd(N,mod)=1が必要。
加減算はunsigned 64bitで条件付き補正し、積には__int128を使う。

使える関数一覧
auto C = FWHT::convolution(A,B);                // XOR畳み込み
                                                // ll, double, modint 等
                                                // サイズは自動で2冪に拡張

FWHT::transform(A);                             // FWHT
FWHT::transform(A,true);                        // 逆FWHT
                                                // 直接呼ぶ場合 size は2冪

auto C = FWHT::convolution_mod(A,B,mod);        // mod上でXOR畳み込み
FWHT::transform_mod(A,mod);                     // mod上のFWHT
FWHT::transform_mod(A,mod,true);                // mod上の逆FWHT

基本の関数
auto C = FWHT::convolution<ll>({1,2},{3,4});   // {11,10}
auto D = FWHT::convolution_mod({1,2},{3,4},998244353);
*/
