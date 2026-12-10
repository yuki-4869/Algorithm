namespace matrix_det_arbitrary_mod_detail {
    struct Remainder32 {
        uint64_t mod,reciprocal,square;
        explicit Remainder32(ll modulus)
            :mod(modulus),reciprocal((__uint128_t(1)<<64)/mod),square(mod*mod){}
        ll operator()(uint64_t x)const{
            const auto quotient=uint64_t((__uint128_t(x)*reciprocal)>>64);
            const auto remainder=x-quotient*mod;
            return remainder>=mod?remainder-mod:remainder;
        }
    };
    template<class Subtract,class Multiply>
    ll determinant(vvl& a,ll modulus,Subtract subtract,Multiply multiply){
        const int n=a.size();
        ll answer=1;
        bool negative=false;
        for(int i=0;i<n;++i){
            int pivot=i;
            while(pivot<n&&a[pivot][i]==0)++pivot;
            if(pivot==n)return 0;
            if(pivot!=i){
                std::swap(a[i],a[pivot]);
                negative=!negative;
            }
            ll divisor=modulus,remainder=a[i][i],previous=0,inverse=1;
            while(remainder){
                const ll quotient=divisor/remainder;
                const ll next=divisor%remainder;
                const ll coefficient=previous-quotient*inverse;
                divisor=remainder;remainder=next;
                previous=inverse;inverse=coefficient;
            }
            if(divisor==1){
                if(previous<0)previous+=modulus;
                for(int j=i+1;j<n;++j)if(a[j][i]!=0){
                    const ll factor=multiply(a[j][i],previous);
                    for(int k=i+1;k<n;++k)a[j][k]=subtract(a[j][k],factor,a[i][k]);
                }
            }else for(int j=i+1;j<n;++j)while(a[j][i]!=0){
                const ll quotient=a[i][i]/a[j][i];
                if(quotient)for(int k=i;k<n;++k){
                    a[i][k]=subtract(a[i][k],quotient,a[j][k]);
                }
                std::swap(a[i],a[j]);
                negative=!negative;
            }
            if(a[i][i]==0)return 0;
            answer=multiply(answer,a[i][i]);
        }
        return negative&&answer?modulus-answer:answer;
    }
}

ll matrix_det_arbitrary_mod(vvl a,ll modulus){
    if(modulus<=0||a.size()>size_t(INT_MAX))std::abort();
    for(auto& row:a){
        if(row.size()!=a.size())std::abort();
        for(auto& x:row){
            x%=modulus;
            if(x<0)x+=modulus;
        }
    }
    if(modulus==1)return 0;
    using namespace matrix_det_arbitrary_mod_detail;
    if(modulus<=UINT32_MAX){
        const Remainder32 reduce(modulus);
        return determinant(a,modulus,
            [&](ll x,ll q,ll y){return reduce(reduce.square+uint64_t(x)-uint64_t(q)*y);},
            [&](ll x,ll y){return reduce(uint64_t(x)*y);});
    }
    return determinant(a,modulus,[&](ll x,ll q,ll y){
        const ll value=(__int128(x)-__int128(q)*y)%modulus;
        return value<0?value+modulus:value;
    },[&](ll x,ll y){return ll(__int128(x)*y%modulus);});
}

/*
細かい注意点
正方行列の行列式を[0,modulus)で返す。成分は任意のll、modulusは正で合成数も可。
ピボットが法と互いに素なら逆元で消去し、それ以外は互除法で消去する。0×0行列の行列式は1 mod modulus。
法がuint32_tの範囲内なら、事前に求めた逆数で積の剰余を計算する。

使える関数一覧
matrix_det_arbitrary_mod(A,modulus); // ll: vvlの行列式 O(N^3 log(modulus+1)+1)
入力は値渡し。作業領域O(N^2+1)。

基本の関数
vvl a={{2,3},{4,-5}};
assert(matrix_det_arbitrary_mod(a,12)==2);
assert(matrix_det_arbitrary_mod({},12)==1);
*/
