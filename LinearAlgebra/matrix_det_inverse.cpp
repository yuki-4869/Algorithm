namespace matrix_det_inverse_detail {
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
    return matrix_det_inverse_detail::eliminate<false>(a);
}

template<class T>
optional<vector<vector<T>>> matrix_inverse(vector<vector<T>> a){
    if(matrix_det_inverse_detail::eliminate<true>(a)==T(0))return nullopt;
    for(auto& row:a)row.erase(row.begin(),row.begin()+a.size());
    return a;
}

/*
細かい注意点
Tは逆元を持つ厳密な体（素数modのmodintなど）。整数型の割り算や浮動小数点の誤差判定を前提としない。
正方行列を渡す。空行列の行列式は1、逆行列は空行列。特異行列の逆行列はnullopt。

使える関数一覧
matrix_determinant(a); // T: 行列式 O(N^3)
matrix_inverse(a);     // optional<vector<vector<T>>>: 逆行列 O(N^3)

基本の関数
vector<vector<mint>> a={{1,2},{3,7}};
auto det=matrix_determinant(a);
auto inv=matrix_inverse(a);
if(det!=1||!inv||(*inv)[0][0]!=7||(*inv)[0][1]!=mint(-2))std::abort();
*/
