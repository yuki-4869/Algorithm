ll discrete_log(ll a,ll b,ll m){
    if(m<=0)std::abort();
    a%=m;b%=m;
    if(a<0)a+=m;
    if(b<0)b+=m;
    if(m==1 || b==1)return 0;
    if(a==0)return b==0?1:-1;
    if(a==1)return -1;
    auto mul=[&](ll x,ll y){
        if(m<=UINT32_MAX)return static_cast<ll>(std::uint64_t(x)*y%m);
        return static_cast<ll>(LL(x)*y%m);
    };
    ll offset=0,k=1;
    while(true){
        ll g=std::gcd(a,m);
        if(g==1)break;
        if(b==k)return offset;
        if(b%g!=0)return -1;
        b/=g;m/=g;++offset;
        k=mul(k%m,(a/g)%m);
    }
    if(b==k)return offset;
    a%=m;
    ll width=(ll)sqrtl((long double)m);
    while(LL(width)*width<m)++width;
    while(width>0 && LL(width-1)*(width-1)>=m)--width;
    ll step=1,base=a;
    for(ll e=width;e>0;e>>=1){if(e&1)step=mul(step,base);base=mul(base,base);}
    auto search=[&](auto lookup)->ll{
        ll value=k;
        for(ll i=1;i<=width;++i){
            value=mul(value,step);
            const ll j=lookup(value);
            if(j>=0)return static_cast<ll>(LL(i)*width-j+offset);
        }
        return -1;
    };

    if(static_cast<unsigned long long>(width)<=std::bit_floor(vector<ll>{}.max_size())/2){
        const size_t capacity=std::bit_ceil(static_cast<size_t>(width)*2);
        vector<ll> keys(capacity,-1);
        vector<std::uint32_t> index(capacity);
        auto slot=[&](ll key){
            auto hash=static_cast<std::uint64_t>(key)+0x9e3779b97f4a7c15ULL;
            hash=(hash^(hash>>30))*0xbf58476d1ce4e5b9ULL;
            hash=(hash^(hash>>27))*0x94d049bb133111ebULL;
            size_t i=(hash^(hash>>31))&(capacity-1);
            for(int probe=0;probe<64;++probe){
                if(keys[i]==-1||keys[i]==key)return i;
                i=(i+1)&(capacity-1);
            }
            return capacity;
        };
        ll value=b,j=0;
        for(;j<width;++j){
            const size_t i=slot(value);
            if(i==capacity)break;
            keys[i]=value;
            index[i]=static_cast<std::uint32_t>(j);
            value=mul(value,a);
        }
        if(j==width)return search([&](ll key)->ll{
            const size_t i=slot(key);
            return i!=capacity&&keys[i]==key?static_cast<ll>(index[i]):-1;
        });
    }

    vector<pair<ll,ll>> baby;
    baby.reserve(width);
    for(ll j=0,value=b;j<width;++j,value=mul(value,a))baby.emplace_back(value,-j);
    sort(baby.begin(),baby.end());
    return search([&](ll key)->ll{
        const auto it=lower_bound(baby.begin(),baby.end(),pair{key,LLONG_MIN});
        return it!=baby.end()&&it->first==key?-it->second:-1;
    });
}

/*
細かい注意点
ll,LL=__int128は基本テンプレートの型。追加include・ACL・個別ライブラリへの依存は不要。
1<=m<=LLONG_MAX。a,bはllの範囲全体に対応し、関数内で[0,m)へ正規化する。
a^x≡b (mod m)を満たす最小の非負整数xを返す。解なしなら-1。入力は変更しない。
x=0ではa=0でもa^0=1と定義。m=1では常に0。指数0も探索対象。
非互いに素なa,m・合成数mod・b=0にも対応。m<=0はNDEBUGでもメッセージなしで停止。
Mは元の法、Rは最大公約数を取り除いた後の法、W=ceil(sqrt(R))。
通常O(sqrt(M))時間、最悪O(sqrt(M) log(M+1))時間、追加領域O(sqrt(M))。M=1ではO(1)。
BSGSは連続配列のハッシュ表を使い、挿入で衝突が続くとソート・二分探索に切り替える。
同じ値の最大のjを保持する。
Mが10^18規模では一般に実用的でない。必要なメモリ・実行時間を確保できることが前提。
積・平方根の補正・指数の組立は128bitで計算。浮動小数点の丸めによる誤答はない。
複数クエリの前計算共有、全ての指数の列挙、離散対数の加法性は提供しない。

使える関数一覧
ll discrete_log(ll a,ll b,ll m); // 最小x>=0（a^x≡b mod m）、解なし-1 / 通常O(sqrt(M))、最悪O(sqrt(M) log(M+1))時間

基本の関数
assert(discrete_log(2,8,13)==3);
assert(discrete_log(2,4,8)==2);
assert(discrete_log(2,0,8)==3);
assert(discrete_log(2,3,8)==-1);
assert(discrete_log(4,4,5)==1);
assert(discrete_log(-2,-8,13)==3);
assert(discrete_log(0,1,7)==0);
assert(discrete_log(0,0,7)==1);
assert(discrete_log(0,2,7)==-1);
assert(discrete_log(123,456,1)==0);
*/
