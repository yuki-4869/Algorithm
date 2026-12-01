template<class Field>
vector<Field> characteristic_polynomial(vector<vector<Field>> a){
    if(a.size()>=size_t(INT_MAX))std::abort();
    const int n=a.size();
    for(const auto& row:a)if(row.size()!=a.size())std::abort();
    for(int column=0;column+2<n;++column){
        int pivot=column+1;
        while(pivot<n&&a[pivot][column]==Field(0))++pivot;
        if(pivot==n)continue;
        if(pivot!=column+1){
            std::swap(a[pivot],a[column+1]);
            for(auto& row:a)std::swap(row[pivot],row[column+1]);
        }
        const Field inverse=Field(1)/a[column+1][column];
        for(int i=column+2;i<n;++i){
            if(a[i][column]==Field(0))continue;
            Field factor=a[i][column]*inverse;
            for(int j=column;j<n;++j)a[i][j]-=factor*a[column+1][j];
            for(int j=0;j<n;++j)a[j][column+1]+=factor*a[j][i];
        }
    }
    vector<vector<Field>> leading(n+1);
    leading[0]={Field(1)};
    for(int j=0;j<n;++j){
        auto& next=leading[j+1];
        next.resize(j+2);
        for(int k=0;k<=j;++k){
            next[k+1]+=leading[j][k];
            next[k]-=a[j][j]*leading[j][k];
        }
        Field subdiagonal=1;
        for(int i=j-1;i>=0;--i){
            subdiagonal*=a[i+1][i];
            if(subdiagonal==Field(0))break;
            Field weight=a[i][j]*subdiagonal;
            for(int k=0;k<=i;++k)next[k]-=weight*leading[i][k];
        }
    }
    return std::move(leading[n]);
}

/*
細かい注意点
正方行列の特性多項式det(xI-A)を次数の昇順で返す。
Fieldは素数法modintなどの体。行列の成分で除算する。
入力を変形するため値渡し。0×0行列の答えは{1}。

使える関数一覧
characteristic_polynomial(A); // vector<Field>: 長さN+1の係数列 O(N^3+1)時間・O(N^2+1)領域

基本の関数
vector<vmi> a={{1,2},{3,4}};
auto p=characteristic_polynomial(a);
assert((p==vmi{-2,-5,1}));
*/
