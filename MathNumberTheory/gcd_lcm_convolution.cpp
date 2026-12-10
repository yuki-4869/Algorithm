template<class T>
vector<T> gcd_convolution(vector<T> a,vector<T> b){
    if(a.empty()||a.size()!=b.size())std::abort();
    multiple_zeta(a);multiple_zeta(b);
    a[0]=T{};
    for(size_t i=1;i<a.size();++i)a[i]*=b[i];
    multiple_mobius(a);
    return a;
}

template<class T>
vector<T> lcm_convolution(vector<T> a,vector<T> b){
    if(a.empty()||a.size()!=b.size())std::abort();
    divisor_zeta(a);divisor_zeta(b);
    a[0]=T{};
    for(size_t i=1;i<a.size();++i)a[i]*=b[i];
    divisor_mobius(a);
    return a;
}

/*
細かい注意点
divisor_multiple_transforms.cppを先に貼る。長さN+1の2列で添字1..Nを使用。
添字0は入力で無視し、出力では0。N=0も可。LCMがNを超える組は返り値に含めない。
Tは零で初期化でき、+=、-=、*=が使える型。整数型では変換中の値も型に収まること。

使える関数一覧
gcd_convolution(a,b); // vector<T>: 添字gごとにgcd(i,j)=gとなるa[i]*b[j]の総和
lcm_convolution(a,b); // vector<T>: 添字lごとにlcm(i,j)=lとなるa[i]*b[j]の総和
どちらも時間O(1+N log log(N+3))、追加領域O(N+1)。

基本の関数
vl a={0,0,2,0,0,0,0},b={0,0,0,3,0,0,0};
assert(gcd_convolution(a,b)[1]==6);
assert(lcm_convolution(a,b)[6]==6);
*/
