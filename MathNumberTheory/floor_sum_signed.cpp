inline __int128 floor_sum_signed(ll n,ll m,ll a,ll b){
    if(n<0||n>(1LL<<32)||m<=0)std::abort();
    __int128 count=n,mod=m,slope=a,offset=b,result=0;
    __int128 remainder_slope=(slope%mod+mod)%mod;
    __int128 remainder_offset=(offset%mod+mod)%mod;
    result+=(slope-remainder_slope)/mod*(count*(count-1)/2);
    result+=(offset-remainder_offset)/mod*count;
    slope=remainder_slope;
    offset=remainder_offset;
    while(true){
        result+=slope/mod*(count*(count-1)/2)+offset/mod*count;
        slope%=mod;
        offset%=mod;
        __int128 y=slope*count+offset;
        if(y<mod)return result;
        count=y/mod;
        offset=y%mod;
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
