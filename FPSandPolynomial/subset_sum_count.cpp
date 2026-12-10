inline vector<FPS::value_type> subset_sum_count(const vl& values,int limit){
    using C=FPS::value_type;
    fps_detail::require(limit>=0&&limit<C::mod());
    vector<C> count(static_cast<size_t>(limit)+1);
    ll zeros=0;
    int degree=0,only=0;
    for(ll x:values){
        if(x<0)std::abort();
        if(x==0)++zeros;
        else if(x<=limit){
            if(only==0)only=static_cast<int>(x);
            else if(only!=x)only=-1;
            count[x]+=C(1);
            degree+=static_cast<int>(min<ll>(x,limit-degree));
        }
    }
    const C factor=C(2).pow(zeros);
    if(only>=0){
        const C frequency=only?count[only]:C(0);
        if(only)count[only]=C(0);
        count[0]=factor;
        if(only){
            const int terms=degree/only;
            const auto& inverse=fps_detail::inverses(terms);
            for(int j=1;j<=terms;++j)count[j*only]=count[(j-1)*only]*(frequency-C(j-1))*inverse[j];
        }
        return count;
    }
    const auto& inverse=fps_detail::inverses(degree);
    FPS logarithm(static_cast<size_t>(degree)+1);
    for(int x=1;x<=degree;++x)if(count[x]!=C(0)){
        const int terms=degree/x;
        for(int j=1;j<=terms;++j){
            const C term=count[x]*inverse[j];
            if(j&1)logarithm[x*j]+=term;
            else logarithm[x*j]-=term;
        }
    }
    FPS result=logarithm.exp(static_cast<ll>(degree)+1);
    if(zeros)for(auto& coefficient:result)coefficient*=factor;
    result.resize(static_cast<size_t>(limit)+1);
    return result;
}

/*
細かい注意点
fps.cppまたはfps_mod1000000007.cppを先に貼る。値は非負で、同じ値でも添字が異なれば別要素。
返り値のs番目は和sの部分集合数。空集合を含む。0の要素は選ぶ・選ばないの両方を数える。
0<=limit<mod。使用するFPSのNTT長制限内で使う。codecfでは<atcoder/convolution>を有効にする。
対象の正の値が1種類なら二項係数を並べる。それ以外は母関数Π(1+X^a)の対数からexpで戻す。
正でlimit以下の値の合計を上限に打ち切って指数を計算し、残る係数は0で返す。

使える関数一覧
subset_sum_count(a,limit); // vector<FPS::value_type>: 全ての和0..limitの個数
Nは入力長、Lはlimit、DはLと対象の正の値の合計の小さい方。
時間O(N+L+D log D+M(D))、領域O(L)。D<=1の指数計算はO(1)。

基本の関数
auto counts=subset_sum_count(vl{0,1,1,3},4);
assert(counts[0]==2 && counts[1]==4 && counts[4]==4);
*/
