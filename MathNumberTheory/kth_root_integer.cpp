inline uint64_t kth_root_integer(uint64_t n,uint64_t k){
    if(k==0)std::abort();
    if(k==1||n<=1)return n;
    int bits=std::bit_width(n);
    if(k>=uint64_t(bits))return 1;
    int degree=int(k);
    uint64_t low=1,high=uint64_t(1)<<((bits+degree-1)/degree);
    auto fits=[&](uint64_t x){
        unsigned __int128 product=1;
        for(int i=0;i<degree;++i){
            product*=x;
            if(product>n)return false;
        }
        return true;
    };
    while(high-low>1){
        uint64_t mid=low+(high-low)/2;
        if(fits(mid))low=mid;
        else high=mid;
    }
    return low;
}

/*
細かい注意点
n,kはuint64_t、k>=1。x^k<=nを満たす最大の非負整数を求める。
n=0なら0、k=1ならn。整数演算だけで計算する。

使える関数一覧
kth_root_integer(n,k); // uint64_t: 整数k乗根 O(log(n+2))

基本の関数
auto x=kth_root_integer(1000,3);
auto y=kth_root_integer(UINT64_MAX,2);
if(x!=10||y!=4294967295ULL)std::abort();
*/
