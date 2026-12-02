inline ll prime_counting(ll n){
    if(n<2)return 0;
    ll root=static_cast<ll>(std::sqrt(static_cast<long double>(n)));
    while(root>n/root)--root;
    while(root+1<=n/(root+1))++root;
    vl small(root+1),large(root+1);
    for(ll i=1;i<=root;++i){small[i]=i-1;large[i]=n/i-1;}
    for(ll p=2;p<=root;++p)if(small[p]!=small[p-1]){
        const ll previous=small[p-1],square=p*p;
        const ll last=min(root,n/square),shared=min(last,root/p);
        for(ll i=1;i<=shared;++i)large[i]-=large[p*i]-previous;
        const ll divided=n/p;
        for(ll i=shared+1;i<=last;++i)large[i]-=small[divided/i]-previous;
        ll i=root;
        for(ll q=root/p,first=q*p;q>=p;--q,first-=p){
            const ll contribution=small[q]-previous;
            for(;i>=first;--i)small[i]-=contribution;
        }
    }
    return large[1];
}

/*
細かい注意点
n以下の素数の個数を求める。n<2では0。素数の列自体が必要な場合は篩を使う。
異なる床商n/iのみを管理し、素数pの倍数を順に除く。
領域はO(sqrt(n+1))。実行時間・メモリ制限に合う上限で使用する。
床商の等しい添字には、同じ減算値をまとめて適用する。

使える関数一覧
prime_counting(n); // ll: n以下の素数の個数 時間O(n^(3/4)+1)、領域O(sqrt(n+1))

基本の関数
assert(prime_counting(100)==25);
*/
