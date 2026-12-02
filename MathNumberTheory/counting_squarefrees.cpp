namespace counting_squarefrees_detail {
    uint64_t integer_sqrt(uint64_t value){
        uint64_t root=std::sqrt(static_cast<long double>(value));
        while(__uint128_t(root+1)*(root+1)<=value)++root;
        while(__uint128_t(root)*root>value)--root;
        return root;
    }
}

uint64_t count_squarefrees(uint64_t n){
    if(!n)return 0;
    using counting_squarefrees_detail::integer_sqrt;
    const int split=max(1,int(std::pow(static_cast<long double>(n),0.2L)));
    const int limit=integer_sqrt(n/split);
    vector<int> prefix(limit+1);
    __int128 answer=0;
    {
        constexpr signed char unknown=2;
        vector<signed char> mobius(limit+1,unknown);
        vector<int> primes;
        mobius[1]=1;
        for(int d=2;d<=limit;++d){
            if(mobius[d]==unknown){
                primes.push_back(d);
                mobius[d]=-1;
            }
            for(int p:primes){
                ll x=1LL*d*p;
                if(x>limit)break;
                if(d%p==0){mobius[x]=0;break;}
                mobius[x]=-mobius[d];
            }
        }
        for(int d=1;d<=limit;++d){
            prefix[d]=prefix[d-1]+mobius[d];
            if(mobius[d])answer+=__int128(mobius[d])*(n/(uint64_t(d)*d));
        }
    }
    vector<ll> large_mertens(split);
    for(int i=split-1;i>=1;--i){
        const uint64_t x=integer_sqrt(n/i);
        ll mertens=1;
        const uint64_t root=integer_sqrt(x);
        for(uint64_t left=2;left<=root;++left){
            const uint64_t quotient=x/left;
            const ll value=(quotient<=uint64_t(limit)?prefix[quotient]:large_mertens[i*left*left]);
            mertens-=value;
        }
        uint64_t right=x;
        for(uint64_t quotient=1;right>root;++quotient){
            const uint64_t before=max(root,x/(quotient+1));
            mertens-=ll(right-before)*prefix[quotient];
            right=before;
        }
        large_mertens[i]=mertens;
        answer+=mertens-prefix[limit];
    }
    return uint64_t(answer);
}

/*
細かい注意点
1以上N以下で素数の平方で割り切れない整数を数える。1を含め、N=0では0。
Nはuint64_t。平方根の境界と途中の総和は128ビット整数で処理する。
小さいdのメビウス関数と、大きい区間のメルテンス関数を使って集計する。
メビウス関数のふるいと、メルテンス関数の床商の計算で重複処理を省く。

使える関数一覧
count_squarefrees(N); // uint64_t: [1,N]内の平方因子を持たない整数の数
時間・領域O(N^(2/5)+1)。Nが大きい場合は特にメモリ上限を確認する。

基本の関数
assert(count_squarefrees(10)==7);
assert(count_squarefrees(0)==0);
*/
