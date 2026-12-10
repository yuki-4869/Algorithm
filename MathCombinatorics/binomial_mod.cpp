class BinomialMod {
    struct PrimePower {
        struct Divider {
            uint64_t divisor,reciprocal;
            explicit Divider(int d):divisor(d),reciprocal((__uint128_t(1)<<64)/divisor){}
            pair<uint64_t,uint64_t> divmod(uint64_t n)const{
                auto quotient=uint64_t((__uint128_t(n)*reciprocal)>>64);
                auto remainder=n-quotient*divisor;
                if(remainder>=divisor){++quotient;remainder-=divisor;}
                return {quotient,remainder};
            }
            uint64_t mod(uint64_t n)const{return divmod(n).second;}
        };
        int prime,mod;
        ll crt;
        Divider prime_division,mod_division;
        vector<int> unit,inverse_unit,powers;
        PrimePower(int p,int q,int modulus):prime(p),mod(q),prime_division(p),mod_division(q),
            unit(static_cast<size_t>(q)+1,1),inverse_unit(unit.size(),1){
            const ll other=modulus/q;
            crt=other*(*ext_euclid::inverse(other,q));
            for(int i=1;i<q;++i)unit[i]=i%p==0?unit[i-1]:static_cast<ll>(unit[i-1])*i%mod;
            unit[q]=unit[q-1];
            inverse_unit[q]=unit[q];
            for(int i=q;i>0;--i)inverse_unit[i-1]=i%p==0?inverse_unit[i]:static_cast<ll>(inverse_unit[i])*i%mod;
            for(ll i=1;i<q;i*=p)powers.push_back(i);
        }
        pair<ll,ll> factorial(ll n,bool inverse)const{
            const auto& table=inverse?inverse_unit:unit;
            uint64_t value=1;
            ll valuation=0;
            while(n>0){
                const auto [quotient,remainder]=mod_division.divmod(n);
                value=mod_division.mod(value*table[remainder]);
                if((quotient&1)&&unit[mod]!=1)value=mod-value;
                n=(prime==mod?quotient:prime_division.divmod(n).first);
                valuation+=n;
            }
            return {value,valuation};
        }
        ll binomial(ll n,ll k)const{
            if(prime==mod){
                uint64_t result=1;
                while(k){
                    const auto [next_n,nd]=prime_division.divmod(n);
                    const auto [next_k,kd]=prime_division.divmod(k);
                    if(kd>nd)return 0;
                    result=mod_division.mod(result*unit[nd]);
                    result=mod_division.mod(result*inverse_unit[kd]);
                    result=mod_division.mod(result*inverse_unit[nd-kd]);
                    n=next_n;k=next_k;
                }
                return result;
            }
            auto [a,va]=factorial(n,false);
            const auto [b,vb]=factorial(k,true);
            const auto [c,vc]=factorial(n-k,true);
            const ll exponent=va-vb-vc;
            if(exponent>=static_cast<ll>(powers.size()))return 0;
            return mod_division.mod(mod_division.mod(mod_division.mod(a*b)*c)*powers[exponent]);
        }
    };
    int modulus_;
    vector<PrimePower> factors_;
public:
    explicit BinomialMod(int modulus):modulus_(modulus){
        if(modulus<=0)std::abort();
        int remaining=modulus;
        for(int p=2;p<=remaining/p;p+=(p==2?1:2))if(remaining%p==0){
            int q=1;
            do{remaining/=p;q*=p;}while(remaining%p==0);
            factors_.emplace_back(p,q,modulus_);
        }
        if(remaining>1)factors_.emplace_back(remaining,remaining,modulus_);
    }
    int mod()const{return modulus_;}
    int comb(ll n,ll k)const{
        if(n<0)std::abort();
        if(k<0||k>n)return 0;
        k=min(k,n-k);
        if(k==0)return 1%modulus_;
        if(k==1)return n%modulus_;
        ll answer=0;
        for(const auto& part:factors_)answer=(answer+part.binomial(n,k)*part.crt)%modulus_;
        return static_cast<int>(answer);
    }
};

/*
細かい注意点
extended_euclid.cppを先に貼る。法Mは正のint。合成数・M=1にも対応。
nは非負のlong long。k<0またはk>nでは0。modintの現在の法は変更しない。
指数1の素因数にはLucasの定理を、他の素数冪には素因数を除いた階乗を使い、中国剰余定理で合成する。
前計算にO(M)領域を使うため、Mが小さく照会回数が多い場合に向く。
素因数と素数冪ごとの逆数を前計算し、comb内の商と剰余を求める。

使える関数一覧
BinomialMod bc(M); // 法固定で前計算 O(M)時間・領域
bc.mod();          // int: 法 O(1)
bc.comb(n,k);      // int: 二項係数 mod M O(1+Σ_{p|M} log_p(n+2))

基本の関数
BinomialMod bc(12);
assert(bc.comb(10,3)==0 && bc.comb(8,3)==8);
*/
