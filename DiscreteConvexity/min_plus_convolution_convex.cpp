inline vector<__int128> min_plus_convolution_convex(const vl& a,const vl& b){
    if(a.empty()||b.empty())return {};
    if(a.size()>size_t(INT_MAX)||b.size()>size_t(INT_MAX)||a.size()+b.size()-1>size_t(INT_MAX))std::abort();
    int n=a.size(),m=b.size();
    for(int i=2;i<n;++i){
        if(__int128(a[i])-a[i-1]<__int128(a[i-1])-a[i-2])std::abort();
    }
    vector<__int128> result(size_t(n)+m-1);
    auto search=[&](auto&& self,int l,int r,int first,int last)->void{
        if(l==r)return;
        int k=l+(r-l)/2;
        int low=max(first,k-n+1),high=min(last,k);
        int best=low;
        __int128 value=__int128(a[k-low])+b[low];
        for(int j=low+1;j<=high;++j){
            __int128 candidate=__int128(a[k-j])+b[j];
            if(candidate<value){best=j;value=candidate;}
        }
        result[k]=value;
        self(self,l,k,first,best);
        self(self,k+1,r,best,last);
    };
    search(search,0,result.size(),0,m-1);
    return result;
}

/*
細かい注意点
a,bはvl。第1引数aは隣接差分が非減少の凸数列。bは任意。
c[k]=min_{i+j=k}(a[i]+b[j])。加算は__int128で行う。どちらか空なら空配列。

使える関数一覧
min_plus_convolution_convex(a,b); // vector<__int128>: 片側凸のmin-plus畳み込み O((N+M)log(N+M+2))

基本の関数
vl a={0,1,4},b={3,-1,2};
auto c=min_plus_convolution_convex(a,b);
if(c!=vector<__int128>{3,-1,0,3,6})std::abort();
*/
