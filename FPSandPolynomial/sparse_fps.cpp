namespace sparse_fps_detail {
    template<class Field>
    Field coefficient_sum(const vector<pair<int,Field>>& terms,size_t begin,int i,
                          const vector<Field>& coefficients,Field initial=Field(0)){
        if constexpr(atcoder::internal::is_static_modint<Field>::value){
            constexpr auto mod=std::uint64_t(Field::mod());
            std::uint64_t sum=initial.val();
            for(size_t j=begin;j<terms.size()&&terms[j].first<=i;++j){
                const auto& [degree,value]=terms[j];
                const auto product=std::uint64_t(value.val())*coefficients[i-degree].val();
                if(sum>UINT64_MAX-product)sum%=mod;
                sum+=product;
            }
            return Field::raw(sum%mod);
        }else{
            for(size_t j=begin;j<terms.size()&&terms[j].first<=i;++j){
                const auto& [degree,value]=terms[j];
                initial+=value*coefficients[i-degree];
            }
            return initial;
        }
    }
    template<class Field>
    vector<pair<int,Field>> normalize(vector<pair<int,Field>> a,int n){
        if(n<0)std::abort();
        const auto by_degree=[](const auto& left,const auto& right){return left.first<right.first;};
        if(!std::is_sorted(a.begin(),a.end(),by_degree))std::sort(a.begin(),a.end(),by_degree);
        int used=0;
        for(int i=0;i<int(a.size());){
            const int degree=a[i].first;
            if(degree<0)std::abort();
            if(degree>=n)break;
            Field coefficient{};
            do{coefficient+=a[i++].second;}while(i<int(a.size())&&a[i].first==degree);
            if(coefficient!=Field(0))a[used++]={degree,coefficient};
        }
        a.resize(used);
        return a;
    }
    template<class Field>
    vector<Field> integer_inverses(int n){
        if(n>Field::mod())std::abort();
        vector<Field> inverse(n);
        if(n>1)inverse[1]=Field(1);
        const int prime=Field::mod();
        for(int i=2;i<n;++i)inverse[i]=-Field(prime/i)*inverse[prime%i];
        return inverse;
    }
    template<class Field>
    vector<Field> power_unit(const vector<pair<int,Field>>& a,int n,Field exponent,Field constant){
        if(a.size()==1){
            vector<Field> result(n);
            result[0]=constant;
            return result;
        }
        const auto inverse=integer_inverses<Field>(n);
        const Field scale=a.front().second.inv();
        vector<pair<int,Field>> terms(a.begin()+1,a.end());
        vector<Field> weighted;
        weighted.reserve(terms.size());
        for(auto& [degree,coefficient]:terms){
            const int offset=degree-a.front().first;
            coefficient*=scale;
            degree=offset;
            weighted.push_back(Field(offset)*(exponent+Field(1))*coefficient);
        }
        vector<Field> result(n);
        result[0]=constant;
        for(int i=1;i<n;++i){
            const Field degree=i;
            Field sum{};
            for(size_t j=0;j<terms.size()&&terms[j].first<=i;++j){
                const auto [offset,coefficient]=terms[j];
                sum+=(weighted[j]-degree*coefficient)*result[i-offset];
            }
            result[i]=sum*inverse[i];
        }
        return result;
    }
    template<class Field>
    Field scalar_pow(Field a,uint64_t exponent){
        Field result=1;
        for(;exponent;exponent>>=1,a*=a)if(exponent&1)result*=a;
        return result;
    }
}

template<class Field>
vector<Field> sparse_fps_inv(const vector<pair<int,Field>>& input,int n){
    auto a=sparse_fps_detail::normalize(input,n);
    if(!n)return {};
    if(a.empty()||a.front().first!=0)std::abort();
    const Field inverse=a[0].second.inv();
    for(size_t j=1;j<a.size();++j)a[j].second*=-inverse;
    vector<Field> result(n);
    result[0]=inverse;
    if(a.size()<=2){
        if(a.size()==2){
            const auto [degree,factor]=a[1];
            for(ll i=degree;i<n;i+=degree)result[i]=factor*result[i-degree];
        }
        return result;
    }
    for(int i=1;i<n;++i)result[i]=sparse_fps_detail::coefficient_sum(a,1,i,result);
    return result;
}

template<class Field>
vector<Field> sparse_fps_log(const vector<pair<int,Field>>& input,int n){
    auto a=sparse_fps_detail::normalize(input,n);
    if(!n)return {};
    if(a.empty()||a.front().first!=0||a.front().second!=Field(1))std::abort();
    if(n>Field::mod())std::abort();
    if(a.size()<=2){
        vector<Field> result(n);
        if(a.size()==2){
            const auto [degree,value]=a[1];
            const int terms=(n-1)/degree;
            const auto inverse=sparse_fps_detail::integer_inverses<Field>(terms+1);
            Field power=value;
            for(int j=1;j<=terms;++j){
                result[j*degree]=power*inverse[j];
                power*=-value;
            }
        }
        return result;
    }
    const auto inverse=sparse_fps_detail::integer_inverses<Field>(n);
    vector<Field> derivative(n),result(n);
    for(size_t j=1;j<a.size();++j){
        const auto degree=a[j].first;
        derivative[degree]=Field(degree)*a[j].second;
        a[j].second=Field(0)-a[j].second;
    }
    for(int i=1;i<n;++i){
        derivative[i]=sparse_fps_detail::coefficient_sum(a,1,i,derivative,derivative[i]);
        result[i]=derivative[i]*inverse[i];
    }
    return result;
}

template<class Field>
vector<Field> sparse_fps_exp(const vector<pair<int,Field>>& input,int n){
    auto a=sparse_fps_detail::normalize(input,n);
    if(!n)return {};
    if(!a.empty()&&a.front().first==0)std::abort();
    if(n>Field::mod())std::abort();
    vector<Field> result(n);
    result[0]=Field(1);
    if(a.size()<=1){
        if(!a.empty()){
            const auto [degree,value]=a.front();
            const int terms=(n-1)/degree;
            const auto inverse=sparse_fps_detail::integer_inverses<Field>(terms+1);
            for(int j=1;j<=terms;++j)result[j*degree]=result[(j-1)*degree]*value*inverse[j];
        }
        return result;
    }
    const auto inverse=sparse_fps_detail::integer_inverses<Field>(n);
    for(auto& [degree,value]:a)value*=Field(degree);
    for(int i=1;i<n;++i)result[i]=sparse_fps_detail::coefficient_sum(a,0,i,result)*inverse[i];
    return result;
}

template<class Field>
vector<Field> sparse_fps_pow(const vector<pair<int,Field>>& input,uint64_t exponent,int n){
    using namespace sparse_fps_detail;
    const auto a=normalize(input,n);
    if(!n)return {};
    if(n>Field::mod())std::abort();
    vector<Field> result(n);
    if(!exponent){result[0]=Field(1);return result;}
    if(a.empty())return result;
    const int valuation=a.front().first;
    if(valuation&&exponent>uint64_t((n-1)/valuation))return result;
    const int shift=valuation*exponent;
    const auto coefficients=power_unit(a,n-shift,Field(exponent),scalar_pow(a.front().second,exponent));
    std::copy(coefficients.begin(),coefficients.end(),result.begin()+shift);
    return result;
}

template<class Field>
optional<vector<Field>> sparse_fps_sqrt(const vector<pair<int,Field>>& input,int n){
    using namespace sparse_fps_detail;
    const auto a=normalize(input,n);
    if(n>Field::mod())std::abort();
    vector<Field> result(n);
    if(a.empty())return result;
    if(Field::mod()==2){
        for(auto [degree,value]:a){
            if(degree%2)return std::nullopt;
            result[degree/2]=value;
        }
        return result;
    }
    const int valuation=a.front().first;
    if(valuation%2)return std::nullopt;
    const auto root=modular_sqrt(a.front().second.val(),Field::mod());
    if(root<0)return std::nullopt;
    const auto coefficients=power_unit(a,n-valuation,Field(2).inv(),Field(root));
    std::copy(coefficients.begin(),coefficients.end(),result.begin()+valuation/2);
    return result;
}

/*
細かい注意点
modular_sqrt.cppを先に貼る。Fieldは素数法のACL modint。{次数,係数}の列を渡す。
次数は0以上。未整列・同じ次数が複数でも可。係数を足し、次数n以上は無視する。
結果は下位n項を表す長さnのvector。n=0では空。log/exp/pow/sqrtのnは法以下。
invの定数項は非零、logは1、expは0。powは非負整数指数、0^0は1。
sqrtは平方がx^n未満で一致する根の1つ。存在しなければnullopt。平方から定まらない高次係数は0。
ACLのstatic_modintではinv・log・expの積を64ビット整数でまとめ、上限に達する前に剰余を取る。

使える関数一覧
sparse_fps_inv(a,n);         // vector<Field>: 逆級数
sparse_fps_log(a,n);         // vector<Field>: 対数
sparse_fps_exp(a,n);         // vector<Field>: 指数
sparse_fps_pow(a,k,n);       // vector<Field>: uint64_tのk乗
sparse_fps_sqrt(a,n);        // optional<vector<Field>>: 平方根
入力K項として整列O(K log(K+2))（整列済みはO(K)）、その後O(n(K+1))時間、領域O(n+K)。
powはさらにO(log(k+2))、sqrtは定数項のmodular_sqrtの時間を加える。

基本の関数
vector<pair<int,mint>> a={{0,1},{1,1}};
assert((sparse_fps_inv(a,4)==vmi{1,-1,1,-1}));
assert((sparse_fps_pow(a,3,4)==vmi{1,3,3,1}));
auto root=sparse_fps_sqrt(vector<pair<int,mint>>{{2,1}},4);
assert(root&&(*root)[1]*(*root)[1]==mint(1));
*/
