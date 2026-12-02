using FPSMint=FPS::value_type;
using FPSVector=vector<FPSMint>;

FPSMint bostan_mori(FPS numerator,FPS denominator,ll n){
    fps_detail::require(n>=0);
    if(n<(ll)numerator.size()-1)numerator.resize(n+1);
    if(n<(ll)denominator.size()-1)denominator.resize(n+1);
    numerator.shrink();denominator.shrink();
    fps_detail::require(!denominator.empty()&&denominator[0]!=FPSMint(0));
    if(!n||denominator.size()==1)
        return n<(ll)numerator.size()?numerator[n]/denominator[0]:FPSMint(0);
    FPSMint answer=0;
    if(numerator.size()>=denominator.size()){
        auto [quotient,remainder]=numerator.divmod(denominator);
        if(n<(ll)quotient.size())answer+=quotient[n];
        numerator=move(remainder);
    }
    FPSVector p,q,even;
    while(n&&!numerator.empty()){
        if constexpr(std::is_same_v<FPSMint,atcoder::modint998244353>){
            if(min(numerator.size(),denominator.size())>60){
                const auto q_size=denominator.size();
                fps_detail::require(q_size<=(1u<<22));
                const auto size=std::bit_ceil(2*q_size-1);
                const auto p_size=numerator.size()+q_size-1;
                p.assign(numerator.begin(),numerator.end());
                q.assign(denominator.begin(),denominator.end());
                p.resize(size);
                q.resize(size);
                even.resize(size/2);
                atcoder::internal::butterfly(p);
                atcoder::internal::butterfly(q);
                for(size_t i=0;i<size;i+=2){
                    even[i/2]=q[i]*q[i+1];
                    p[i]*=q[i+1];
                    p[i+1]*=q[i];
                }
                atcoder::internal::butterfly_inv(p);
                atcoder::internal::butterfly_inv(even);
                const auto inverse=FPSMint(size).inv();
                const auto even_inverse=inverse+inverse;
                const size_t parity=n&1;
                numerator.resize((p_size+1-parity)/2);
                for(size_t i=0;i<numerator.size();++i)numerator[i]=p[2*i+parity]*inverse;
                for(size_t i=0;i<q_size;++i)denominator[i]=even[i]*even_inverse;
                numerator.shrink();
                denominator.shrink();
                n>>=1;
                continue;
            }
        }
        FPS opposite=denominator;
        for(ll i=1;i<(ll)opposite.size();i+=2)opposite[i]=-opposite[i];
        FPS first=numerator*opposite,second=denominator*opposite;
        FPS next_numerator,next_denominator;
        next_numerator.reserve((first.size()+1)/2);
        next_denominator.reserve((second.size()+1)/2);
        for(ll i=n&1;i<(ll)first.size();i+=2)next_numerator.push_back(first[i]);
        for(ll i=0;i<(ll)second.size();i+=2)next_denominator.push_back(second[i]);
        numerator=move(next_numerator);denominator=move(next_denominator);
        numerator.shrink();denominator.shrink();n>>=1;
    }
    return answer+(numerator.empty()?FPSMint(0):numerator[0]/denominator[0]);
}

FPSMint linear_recurrence(const FPSVector& initial,const FPSVector& coefficients,ll n){
    fps_detail::require(n>=0&&initial.size()==coefficients.size());
    if(initial.empty())return 0;
    if(n<(ll)initial.size())return initial[n];
    ll count=initial.size();
    FPS denominator(count+1);
    denominator[0]=1;
    for(ll i=0;i<count;i++)denominator[i+1]=-coefficients[i];
    FPS numerator=(FPS(initial)*denominator).pre(count);
    return bostan_mori(move(numerator),move(denominator),n);
}

FPSVector berlekamp_massey(const FPSVector& sequence){
    FPSVector current={1},previous={1};
    ll order=0,gap=1;
    FPSMint last_inverse=1;
    const auto modulus=static_cast<uint64_t>(FPSMint::mod());
    const ll batch=std::bit_floor(UINT64_MAX/(modulus*(modulus-1)));
    for(ll n=0;n<(ll)sequence.size();n++){
        uint64_t sum=sequence[n].val();
        ll i=1;
        for(;order-i+1>=batch;i+=batch){
            for(ll j=0;j<batch;++j)sum+=uint64_t(current[i+j].val())*sequence[n-i-j].val();
            sum%=modulus;
        }
        for(;i<=order;++i)sum+=uint64_t(current[i].val())*sequence[n-i].val();
        const FPSMint discrepancy=FPSMint::raw(static_cast<int>(sum%modulus));
        if(discrepancy==FPSMint(0)){gap++;continue;}
        const bool grows=2*order<=n;
        FPSVector saved;
        if(grows)saved=current;
        FPSMint scale=discrepancy*last_inverse;
        if(current.size()<previous.size()+gap)current.resize(previous.size()+gap);
        for(ll i=0;i<(ll)previous.size();i++)current[i+gap]-=scale*previous[i];
        if(grows){order=n+1-order;previous=move(saved);last_inverse=discrepancy.inv();gap=1;}
        else gap++;
    }
    current.resize(order+1);
    FPSVector result(order);
    for(ll i=0;i<order;i++)result[i]=-current[i+1];
    return result;
}

/*
細かい注意点
fps.cppまたはfps_mod1000000007.cppを先に貼る。FPSMint/FPSVectorは選択したFPSの係数型・配列型。
bostan_moriはQ[0]!=0、n>=0。[x^n]P(x)/Q(x)を返す。必要な接頭辞だけ使用する。
linear_recurrenceのa,cは同じ長さk。a[t]=c[0]a[t-1]+...+c[k-1]a[t-k] (t>=k)。
aは第0..k-1項。a,cが両方空なら全0列として0を返す。
berlekamp_masseyは既知の有限列に一致する最短漸化式の係数を返す。未知の続きへの成立は保証しない。
空列・全0列の推定結果は空。各畳み込みのNTT長は選んだFPSの制限内であること。
無効な引数はNDEBUG時も標準エラーを出さず停止する。
Berlekamp–Masseyでは不一致量の積和を64ビット整数でまとめてから剰余を取る。

使える関数一覧
FPSMint   bostan_mori(P,Q,n)       有理式の第n係数 / O(M(K)log n)、初回多項式除算は別途
FPSMint   linear_recurrence(a,c,n) k階漸化式の第n項 / O(M(k)log n)
FPSVector berlekamp_massey(s)      有限列に合う最短漸化式 / O(N^2)
Kは処理するP,Qの項数の最大、M(K)はFPS乗算の計算量。

基本の関数
FPS P={1},Q={1,-1,-1};
FPSMint coefficient=bostan_mori(P,Q,100);
FPSVector a={0,1},c={1,1};
FPSMint fib100=linear_recurrence(a,c,100);
FPSVector sequence={0,1,1,2,3,5,8,13,21,34};
auto recurrence=berlekamp_massey(sequence);
FPSVector first(sequence.begin(),sequence.begin()+recurrence.size());
FPSMint fib1000=linear_recurrence(first,recurrence,1000);
*/
