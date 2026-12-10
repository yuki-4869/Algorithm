vmi geometric_multipoint_evaluation(const FPS& polynomial,mint first,mint ratio,int count){
    if(count<0||polynomial.size()>size_t(INT_MAX))std::abort();
    if(!count)return {};
    if(polynomial.empty())return vmi(count);
    if(polynomial.size()==1||first==mint(0))return vmi(count,polynomial[0]);
    const int n=polynomial.size();
    if(ratio==mint(0)||ratio==mint(1)||count==1){
        mint value=0;
        for(auto it=polynomial.rbegin();it!=polynomial.rend();++it)value=value*first+*it;
        if(ratio==mint(1)||count==1)return vmi(count,value);
        vmi result(count,polynomial[0]);
        result[0]=value;
        return result;
    }
    if(count<=4){
        vmi result(count);
        mint x=first;
        for(auto& value:result){
            for(auto it=polynomial.rbegin();it!=polynomial.rend();++it)value=value*x+*it;
            x*=ratio;
        }
        return result;
    }
    const mint inverse=ratio.inv();
    vmi weighted(n),chirp(size_t(n)+count-1);
    mint scale=1,step=first;
    for(int j=0;j<n;++j){
        weighted[n-1-j]=polynomial[j]*scale;
        scale*=step;
        step*=inverse;
    }
    mint value=1;
    step=1;
    for(auto& x:chirp){
        x=value;
        value*=step;
        step*=ratio;
    }
    const size_t width=std::bit_ceil(chirp.size());
    vmi product;
    mint normalization=1;
    if(n>60&&width<=size_t(1<<23)&&width<weighted.size()+chirp.size()-1){
        weighted.resize(width);
        chirp.resize(width);
        atcoder::internal::butterfly(weighted);
        atcoder::internal::butterfly(chirp);
        for(size_t i=0;i<width;++i)weighted[i]*=chirp[i];
        atcoder::internal::butterfly_inv(weighted);
        normalization=mint(width).inv();
        product=std::move(weighted);
    }else{
        product=fps_detail::convolve(weighted,chirp);
    }
    vmi result(count);
    scale=normalization;
    step=1;
    for(int i=0;i<count;++i){
        result[i]=product[n-1+i]*scale;
        scale*=step;
        step*=inverse;
    }
    return result;
}

optional<FPS> geometric_polynomial_interpolation(const vmi& values,mint first,mint ratio){
    if(values.size()>=size_t(INT_MAX))std::abort();
    const int n=values.size();
    if(n==0)return FPS{};
    if(n==1)return FPS{values[0]};
    if(first==mint(0))return std::nullopt;
    if(ratio==mint(0)){
        if(n!=2)return std::nullopt;
        return FPS{values[1],(values[0]-values[1])/first};
    }
    if(ratio==mint(1)||(ratio==mint(-1)&&n>2))return std::nullopt;
    vmi powers(n+1,1),prefix(n,1),inverse_prefix(n);
    for(int i=1;i<=n;++i){
        powers[i]=powers[i-1]*ratio;
        if(i<n){
            if(powers[i]==mint(1))return std::nullopt;
            prefix[i]=prefix[i-1]*(mint(1)-powers[i]);
        }
    }
    inverse_prefix.back()=prefix.back().inv();
    for(int i=n-1;i>0;--i)inverse_prefix[i-1]=inverse_prefix[i]*(mint(1)-powers[i]);

    FPS reversed_product(n),weights(n);
    reversed_product[0]=mint(1);
    for(int i=1;i<n;++i)
        reversed_product[i]=reversed_product[i-1]*(-first)*powers[i-1]
            *(mint(1)-powers[n-i+1])*prefix[i-1]*inverse_prefix[i];

    mint scale=first.inv().pow(n-1),step=ratio.inv().pow(n-2);
    for(int i=0;i<n;++i){
        weights[i]=values[i]*scale*inverse_prefix[i]*inverse_prefix[n-1-i];
        scale*=-step;
        step*=ratio;
    }
    auto moments=geometric_multipoint_evaluation(weights,1,ratio,n);
    scale=1;
    for(auto& moment:moments){moment*=scale;scale*=first;}
    auto result=fps_detail::convolve(reversed_product,moments);
    result.resize(n);
    std::reverse(result.begin(),result.end());
    return FPS(std::move(result));
}

/*
細かい注意点
fps.cppを先に貼る。法は998244353、係数は次数の昇順。
点列はfirst*ratio^i (i=0,1,...)。ratio=0でもi=0の点はfirst。
評価は点の重複可。補間で点が重複する場合はnullopt。空の補間は空多項式。
NTTを使う場合に必要な長さは、評価ではD+K-1、補間では2K-1が2^23以下。
評価に必要な係数だけに折り返しの影響が出ない巡回畳み込みを使う。ratio=1や1<=K<=4はHorner法を利用できる。

使える関数一覧
geometric_multipoint_evaluation(f,first,ratio,K); // vmi: fをK点で評価 O((D+K)log(D+K))
geometric_polynomial_interpolation(y,first,ratio); // optional<FPS>: |y|項の係数 O(K log K)
D=f.size()、K=評価点数。追加領域は評価O(D+K)、補間O(K)。

基本の関数
FPS f={1,2,1};
auto y=geometric_multipoint_evaluation(f,1,2,3);
assert((y==vmi{4,9,25}));
auto restored=geometric_polynomial_interpolation(y,1,2);
assert(restored&&*restored==f);
*/
