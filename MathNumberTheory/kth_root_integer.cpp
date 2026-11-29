inline uint64_t kth_root_integer(uint64_t n,uint64_t k){
    if(k==0)std::abort();
    if(k==1||n<=1)return n;
    int bits=std::bit_width(n);
    if(k>=uint64_t(bits))return 1;
    int degree=int(k);
    uint64_t high=uint64_t(1)<<((bits+degree-1)/degree);
    auto fits=[&](uint64_t x){
        if(degree==2)return static_cast<unsigned __int128>(x)*x<=n;
        unsigned __int128 product=1,power=x;
        for(int exp=degree;exp>0;exp>>=1){
            if(exp&1){
                product*=power;
                if(product>n)return false;
            }
            if(exp>1){
                power*=power;
                if(power>n)return false;
            }
        }
        return true;
    };
    if(degree<=5){
        double estimate=degree==2?sqrt(double(n)):pow(double(n),1.0/degree);
        uint64_t guess=clamp(uint64_t(estimate),uint64_t(1),high-1);
        if(fits(guess)){
            if(!fits(guess+1))return guess;
        }else if(fits(guess-1))return guess-1;
    }
    uint64_t low=1;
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
n=0なら0、k=1ならn。近似を使う場合も候補は128ビットの整数演算で検証する。

使える関数一覧
kth_root_integer(n,k); // uint64_t: 整数k乗根 O(log(n+2))

基本の関数
auto x=kth_root_integer(1000,3);
auto y=kth_root_integer(UINT64_MAX,2);
if(x!=10||y!=4294967295ULL)std::abort();
*/
