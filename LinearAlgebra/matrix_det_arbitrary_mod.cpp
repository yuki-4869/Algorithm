namespace matrix_det_arbitrary_mod_detail {
    template<class Wide>
    ll determinant(vvl& a,ll modulus){
        const int n=a.size();
        ll answer=1;
        bool negative=false;
        for(int i=0;i<n;++i){
            for(int j=i+1;j<n;++j)while(a[j][i]!=0){
                const ll quotient=a[i][i]/a[j][i];
                if(quotient)for(int k=i;k<n;++k){
                    ll value=(Wide(a[i][k])-Wide(quotient)*a[j][k])%modulus;
                    a[i][k]=(value<0?value+modulus:value);
                }
                std::swap(a[i],a[j]);
                negative=!negative;
            }
            if(a[i][i]==0)return 0;
            answer=Wide(answer)*a[i][i]%modulus;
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
    if(modulus<=3037000499LL)return matrix_det_arbitrary_mod_detail::determinant<ll>(a,modulus);
    return matrix_det_arbitrary_mod_detail::determinant<__int128>(a,modulus);
}

/*
細かい注意点
正方行列の行列式を[0,modulus)で返す。成分は任意のll、modulusは正で合成数も可。
逆元を使わずユークリッドの互除法で消去する。0×0行列の行列式は1 mod modulus。

使える関数一覧
matrix_det_arbitrary_mod(A,modulus); // ll: vvlの行列式 O(N^3 log(modulus+1)+1)
入力は値渡し。作業領域O(N^2+1)。

基本の関数
vvl a={{2,3},{4,-5}};
assert(matrix_det_arbitrary_mod(a,12)==2);
assert(matrix_det_arbitrary_mod({},12)==1);
*/
