inline vector<FPS::value_type> subset_sum_count(const vl& values,int limit){
    using C=FPS::value_type;
    fps_detail::require(limit>=0&&limit<C::mod());
    vector<C> count(static_cast<size_t>(limit)+1);
    ll zeros=0;
    for(ll x:values){
        if(x<0)std::abort();
        if(x==0)++zeros;
        else if(x<=limit)count[x]+=C(1);
    }
    const auto& tables=fps_detail::factorials(limit);
    FPS inverse(static_cast<size_t>(limit)+1), logarithm(static_cast<size_t>(limit)+1);
    for(int k=1;k<=limit;++k)inverse[k]=tables.fac[k-1]*tables.ifac[k];
    for(int x=1;x<=limit;++x)if(count[x]!=C(0)){
        const int terms=limit/x;
        for(int j=1;j<=terms;++j){
            const C term=count[x]*inverse[j];
            if(j&1)logarithm[x*j]+=term;
            else logarithm[x*j]-=term;
        }
    }
    FPS result=logarithm.exp(static_cast<ll>(limit)+1);
    const C factor=C(2).pow(zeros);
    for(auto& coefficient:result)coefficient*=factor;
    return result;
}

/*
細かい注意点
fps.cppまたはfps_mod1000000007.cppを先に貼る。値は非負で、同じ値でも添字が異なれば別要素。
返り値のs番目は和sの部分集合数。空集合を含む。0の要素は選ぶ・選ばないの両方を数える。
0<=limit<mod。使用するFPSのNTT長制限内で使う。codecfでは<atcoder/convolution>を有効にする。
母関数Π(1+X^a)の対数を作り、FPSのexpで元に戻す。

使える関数一覧
subset_sum_count(a,limit); // vector<FPS::value_type>: 全ての和0..limitの個数
Nは入力長、Lはlimit。時間O(N+L log(L+2)+M(L+1))、領域O(L+1)。

基本の関数
auto counts=subset_sum_count(vl{0,1,1,3},4);
assert(counts[0]==2 && counts[1]==4 && counts[4]==4);
*/
