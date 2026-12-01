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
        auto add=[&](std::uint64_t x,std::uint64_t y){
            const auto sum=x+y;
            return sum<mod?sum:sum-mod;
        };
        auto sub=[&](std::uint64_t x,std::uint64_t y){
            return x>=y?x-y:x+mod-y;
        };
        int len=1;
        for(;len<=n/4;len*=4){
            for(int i=0;i<n;i+=4*len){
                auto* block=a.data()+i;
                for(int j=0;j<len;++j){
                    const auto x0=std::uint64_t(block[j]),x1=std::uint64_t(block[j+len]);
                    const auto x2=std::uint64_t(block[j+2*len]),x3=std::uint64_t(block[j+3*len]);
                    const auto lo=add(x0,x1),hi=add(x2,x3);
                    const auto diff_lo=sub(x0,x1),diff_hi=sub(x2,x3);
                    block[j]=add(lo,hi);
                    block[j+len]=add(diff_lo,diff_hi);
                    block[j+2*len]=sub(lo,hi);
                    block[j+3*len]=sub(diff_lo,diff_hi);
                }
            }
        }
        if(len<n){
            for(int i=0;i<len;++i){
                const auto x=std::uint64_t(a[i]),y=std::uint64_t(a[i+len]);
                a[i]=add(x,y);
                a[i+len]=sub(x,y);
            }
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

    static void multiply_mod(vector<ll>& a,const vector<ll>* b,ll factor,ll mod){
        const auto modulus=std::uint64_t(mod);
        if(modulus<=UINT32_MAX){
            const auto inverse=UINT64_MAX/modulus+1;
            for(size_t i=0;i<a.size();++i){
                const auto y=std::uint64_t(b?(*b)[i]:factor);
                const auto product=std::uint64_t(a[i])*y;
                const auto quotient=std::uint64_t((__uint128_t(product)*inverse)>>64);
                const auto multiple=quotient*modulus;
                a[i]=static_cast<ll>(product-multiple+(product<multiple?modulus:0));
            }
        }else{
            for(size_t i=0;i<a.size();++i)a[i]=(i128)a[i]*(b?(*b)[i]:factor)%mod;
        }
    }

    static void scale_mod(vector<ll>& a, ll mod) {
        multiply_mod(a,nullptr,inv_mod(static_cast<ll>(a.size()),mod),mod);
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

        multiply_mod(a,&b,0,mod);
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
加減算はunsigned 64bitで条件付き補正する。積の剰余は法の値域で使い分ける。
mod版は蝶演算を2段ずつまとめる。法が32 bit以内なら、積の剰余に事前計算した逆数を使う。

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
