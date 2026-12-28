template<class T> requires (!same_as<T,bool>)
T matrix_permanent(const vector<vector<T>>& a){
    if(a.size()>=64)std::abort();
    const int n=int(a.size());
    using U=conditional_t<is_same_v<T,LL>,__uint128_t,
            conditional_t<is_integral_v<T>&&sizeof(T)<=8,uint64_t,T>>;
    vector<uint64_t> by_row(n),by_col(n);
    for(int i=0;i<n;++i){
        if(a[i].size()!=a.size())std::abort();
        for(int j=0;j<n;++j)if(a[i][j]!=T(0)){
            by_row[i]|=uint64_t(1)<<j;
            by_col[j]|=uint64_t(1)<<i;
        }
    }
    auto pick=[](uint64_t active,uint64_t other,const vector<uint64_t>& adj){
        for(;active;active&=active-1){
            int i=std::countr_zero(active);
            uint64_t mask=adj[i]&other;
            if(!mask)return pair{i,-1};
            if(std::has_single_bit(mask))return pair{i,std::countr_zero(mask)};
        }
        return pair{-1,-1};
    };
    uint64_t rows=(uint64_t(1)<<n)-1,cols=rows;
    U factor=U(1);
    while(rows){
        auto [i,j]=pick(rows,cols,by_row);
        if(i<0)tie(j,i)=pick(cols,rows,by_col);
        if(i<0&&j<0)break;
        if(i<0||j<0)return T(0);
        factor*=U(a[i][j]);
        if(factor==U(0))return T(0);
        rows^=uint64_t(1)<<i;
        cols^=uint64_t(1)<<j;
    }
    if(!rows)return T(factor);
    vector<int> row_id,col_id;
    for(int i=0;i<n;++i){
        if(rows>>i&1)row_id.push_back(i);
        if(cols>>i&1)col_id.push_back(i);
    }
    const int k=int(row_id.size());
    const uint64_t limit=uint64_t(1)<<k;
    vector<U> sum(k,U(0));
    U ans=U(0);
    for(uint64_t i=1;i<limit;++i){
        int bit=std::countr_zero(i);
        const auto& row=a[row_id[bit]];
        const bool add=((i^(i>>1))>>bit)&1;
        U prod=U(1);
        for(int j=0;j<k;++j){
            if(add)sum[j]+=U(row[col_id[j]]);
            else sum[j]-=U(row[col_id[j]]);
            prod*=sum[j];
        }
        if((i^k)&1)ans-=prod;
        else ans+=prod;
    }
    ans*=factor;
    return T(ans);
}

/*
細かい注意点
0-indexedのN行N列、0<=N<=63。空行列は1。不正な寸法はメッセージなしで停止。
各行・各列から1個ずつ選んだ積を、全順列について符号を付けずに足す。0/1行列なら二部完全マッチングの個数。
Tはmintなどの可換環。除算は不要で合成数の法も可。boolは不可。整数の個数を求めるときは答えが収まる型を使う。
ll・LLなどの整数は符号なしで途中計算し、最後にTへ戻す。答えが範囲外でも検出しない。
非零成分が1個の行・列を順に処理した後の行数をKとする。K=Nの場合もある。実用上はKが20前後までが目安。

使える関数一覧
matrix_permanent(a); // T: 正方行列aのパーマネントを返す。入力は変更しない。O(N^2+K*2^K)時間・O(N)追加領域

基本の関数
vector<vmi> a={{1,1,0},{0,1,1},{1,0,1}};
assert(matrix_permanent(a)==2);
vvl b={{1,2},{3,4}};
assert(matrix_permanent(b)==10);
assert(matrix_permanent(vvl{})==1);
*/
