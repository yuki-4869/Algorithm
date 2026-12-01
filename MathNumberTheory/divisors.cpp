vector<ll> get_divisors(ll n) {
    if(n==0)return {};
    using U=std::uint64_t;
    U remaining=n<0?U(0)-U(n):U(n);
    vector<U> positive{1};
    auto extract=[&](U prime){
        if(remaining%prime!=0)return;
        const size_t count=positive.size();
        U power=1;
        do{
            remaining/=prime;
            power*=prime;
            for(size_t i=0;i<count;++i)positive.push_back(positive[i]*power);
        }while(remaining%prime==0);
    };
    extract(2);extract(3);
    for(U prime=5,step=2;prime*prime<=remaining;prime+=step,step=6-step)extract(prime);
    if(remaining>1)extract(remaining);
    sort(positive.begin(),positive.end());
    if(n>0)return vector<ll>(positive.begin(),positive.end());
    vector<ll> result;
    result.reserve(2*positive.size()+2);
    for(auto it=positive.rbegin();it!=positive.rend();++it){
        const U x=*it;
        result.push_back(x>U(LLONG_MAX)?LLONG_MIN:-static_cast<ll>(x));
    }
    for(U x:positive)if(x<=U(LLONG_MAX))result.push_back(static_cast<ll>(x));
    if(positive.size()%2){
        const ll root=static_cast<ll>(positive[positive.size()/2]);
        for(ll value:{-root,root}){
            const auto index=lower_bound(result.begin(),result.end(),value)-result.begin();
            result.insert(result.begin()+index,value);
        }
    }
    return result;
}

/*
細かい注意点
正のnの正の約数を昇順で返す用途で使用する。n=0は約数列挙の対象外。
内部では素因数分解を行い、各素因数のべきの組合せから約数を作る。
負数の約数列挙には使用しない。

使える関数一覧
get_divisors(n); // vector<ll>: 正の約数を昇順で列挙 O(sqrt(n)+D log D)、Dは約数個数

基本の関数
auto divisors = get_divisors(12);             // {1,2,3,4,6,12}
*/
