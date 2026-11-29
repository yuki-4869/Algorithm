inline __int128 floor_sum_signed(ll n,ll m,ll a,ll b){
    if(n<0||n>(1LL<<32)||m<=0)std::abort();
    if(n==0)return 0;
    uint64_t count=n,mod=m;
    __int128 result=0;
    auto normalize=[&](ll value,uint64_t multiplicity)->uint64_t{
        if(0<=value&&value<m)return value;
        ll quotient=value/m,remainder=value%m;
        if(remainder<0){--quotient;remainder+=m;}
        result+=__int128(quotient)*multiplicity;
        return remainder;
    };
    uint64_t slope=normalize(a,count*(count-1)/2),offset=normalize(b,count);
    while(true){
        if(slope>=mod){
            result+=__int128(slope/mod)*(count*(count-1)/2);
            slope%=mod;
        }
        if(offset>=mod){
            result+=__int128(offset/mod)*count;
            offset%=mod;
        }
        unsigned __int128 top=static_cast<unsigned __int128>(slope)*count+offset;
        if(top<mod)return result;
        if(top>>64){
            count=top/mod;
            offset=top%mod;
        }else{
            uint64_t y=top;
            count=y/mod;
            offset=y%mod;
        }
        swap(slope,mod);
    }
}

/*
細かい注意点
i=0,...,n-1のfloor((a*i+b)/m)を足す。負の分子も数学的な床関数で扱う。
0<=n<=2^32、m>0。a,b,mはlong long、答えは__int128。n=0なら0。

使える関数一覧
floor_sum_signed(n,m,a,b); // __int128: 床関数の和 O(log(m+1))

基本の関数
auto ans=floor_sum_signed(4,5,-2,3);
if(ans!=-2)std::abort();
*/
