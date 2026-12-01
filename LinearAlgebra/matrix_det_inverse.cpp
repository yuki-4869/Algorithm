namespace matrix_det_inverse_detail {
    template<bool inverse,class T>
    T eliminate_batched(vector<vector<T>>& a){
        constexpr auto mod=std::uint64_t(T::mod());
        constexpr auto product_bound=(mod-1)*(mod-1);
        constexpr auto batch=(UINT64_MAX-(mod-1))/product_bound;
        const size_t n=a.size(),width=inverse?2*n:n;
        std::vector<std::uint64_t> matrix(n*width),row(width);
        for(size_t i=0;i<n;++i){
            for(size_t j=0;j<n;++j)matrix[i*width+j]=a[i][j].val();
            if constexpr(inverse)matrix[i*width+n+i]=1;
        }
        vector<size_t> offset(n);
        for(size_t i=0;i<n;++i)offset[i]=i*width;
        T determinant=1;
        std::uint64_t pending=0;
        for(size_t col=0;col<n;++col){
            if(pending==batch){
                for(size_t i=inverse?0:col;i<n;++i){
                    auto* target=matrix.data()+offset[i];
                    for(size_t j=col;j<width;++j)target[j]%=mod;
                }
                pending=0;
            }
            ++pending;
            size_t pivot=col;
            while(pivot<n&&matrix[offset[pivot]+col]%mod==0)++pivot;
            if(pivot==n)return T(0);
            if(pivot!=col){
                std::swap(offset[pivot],offset[col]);
                determinant=-determinant;
            }
            auto* source=matrix.data()+offset[col];
            const auto value=T::raw(source[col]%mod);
            const auto reciprocal=std::uint64_t(value.inv().val());
            determinant*=value;
            for(size_t j=col+1;j<width;++j){
                row[j]=(source[j]%mod)*reciprocal%mod;
                if constexpr(inverse)source[j]=row[j];
            }
            for(size_t i=inverse?0:col+1;i<n;++i){
                if(i==col)continue;
                auto* target=matrix.data()+offset[i];
                const auto coefficient=target[col]%mod;
                if(coefficient==0)continue;
                const auto factor=mod-coefficient;
                for(size_t j=col+1;j<width;++j)target[j]+=factor*row[j];
            }
        }
        if constexpr(inverse){
            for(size_t i=0;i<n;++i){
                auto* target=a[i].data();
                const auto* source=matrix.data()+offset[i]+n;
                for(size_t j=0;j<n;++j)target[j]=T::raw(source[j]%mod);
            }
        }
        return determinant;
    }

    template<class T>
    bool use_batched(size_t n){
        if constexpr(atcoder::internal::is_static_modint<T>::value){
            return T::mod()>1&&n>=64&&n<=std::vector<std::uint64_t>().max_size()/(2*n);
        }
        return false;
    }

    template<bool inverse,class T>
    T eliminate(vector<vector<T>>& a){
        size_t n=a.size();
        for(auto& row:a)if(row.size()!=n)std::abort();
        if constexpr(inverse){
            for(size_t i=0;i<n;++i){
                a[i].resize(2*n,T(0));
                a[i][n+i]=T(1);
            }
        }
        size_t width=inverse?2*n:n;
        T determinant=T(1);
        for(size_t col=0;col<n;++col){
            size_t pivot=col;
            while(pivot<n&&a[pivot][col]==T(0))++pivot;
            if(pivot==n)return T(0);
            if(pivot!=col){
                swap(a[pivot],a[col]);
                determinant=T(0)-determinant;
            }
            T value=a[col][col],reciprocal=T(1)/value;
            determinant*=value;
            if constexpr(inverse){
                for(size_t j=col;j<width;++j)a[col][j]*=reciprocal;
            }
            for(size_t i=inverse?0:col+1;i<n;++i){
                if(i==col||a[i][col]==T(0))continue;
                T factor=a[i][col];
                if constexpr(!inverse)factor*=reciprocal;
                a[i][col]=T(0);
                for(size_t j=col+1;j<width;++j)a[i][j]-=factor*a[col][j];
            }
        }
        return determinant;
    }
}

template<class T>
T matrix_determinant(vector<vector<T>> a){
    if constexpr(atcoder::internal::is_static_modint<T>::value){
        if constexpr(T::mod()>1){
            if(matrix_det_inverse_detail::use_batched<T>(a.size())){
                for(const auto& r:a)if(r.size()!=a.size())std::abort();
                return matrix_det_inverse_detail::eliminate_batched<false>(a);
            }
        }
    }
    return matrix_det_inverse_detail::eliminate<false>(a);
}

template<class T>
optional<vector<vector<T>>> matrix_inverse(vector<vector<T>> a){
    if constexpr(atcoder::internal::is_static_modint<T>::value){
        if constexpr(T::mod()>1){
            if(matrix_det_inverse_detail::use_batched<T>(a.size())){
                for(const auto& r:a)if(r.size()!=a.size())std::abort();
                if(matrix_det_inverse_detail::eliminate_batched<true>(a)==T(0))return nullopt;
                return a;
            }
        }
    }
    if(matrix_det_inverse_detail::eliminate<true>(a)==T(0))return nullopt;
    for(auto& row:a)row.erase(row.begin(),row.begin()+a.size());
    return a;
}

/*
細かい注意点
Tは逆元を持つ厳密な体（素数modのmodintなど）。整数型の割り算や浮動小数点の誤差判定を前提としない。
正方行列を渡す。空行列の行列式は1、逆行列は空行列。特異行列の逆行列はnullopt。
static_modintの64行以上では剰余をまとめて取る。64 bitの追加作業行列を確保する。

使える関数一覧
matrix_determinant(a); // T: 行列式 O(N^3)
matrix_inverse(a);     // optional<vector<vector<T>>>: 逆行列 O(N^3)

基本の関数
vector<vector<mint>> a={{1,2},{3,7}};
auto det=matrix_determinant(a);
auto inv=matrix_inverse(a);
if(det!=1||!inv||(*inv)[0][0]!=7||(*inv)[0][1]!=mint(-2))std::abort();
*/
