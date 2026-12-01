template<class T>
struct BinaryLifting{
    ll LOG=64,n; T e;
    vector<vector<ll>> to;
    vector<vector<T>> dat;
    function<T(T,T)> op;

    BinaryLifting(vector<ll> f,vector<T> a,T e,function<T(T,T)> op)
        :n(f.size()),e(e),op(std::move(op)){
        to.reserve(LOG);dat.reserve(LOG);
        to.push_back(std::move(f));dat.push_back(std::move(a));
        for(ll k=1;k<LOG;k++){
            const auto& previous_to=to.back();
            const auto& previous_dat=dat.back();
            auto& row_to=to.emplace_back(n);
            auto& row_dat=dat.emplace_back(n);
            for(ll v=0;v<n;v++){
                const ll half=previous_to[v];
                row_to[v]=previous_to[half];
                row_dat[v]=this->op(previous_dat[v],previous_dat[half]);
            }
        }
    }

    pair<ll,T> query(ll v,unsigned long long k){
        T res=e;
        for(;k;k&=k-1){
            const int i=std::countr_zero(k);
            if(i>=LOG)break;
            res=op(res,dat[i][v]);
            v=to[i][v];
        }
        return {v,res};
    }
    ll jump(ll v,unsigned long long k){
        for(;k;k&=k-1){
            const int i=std::countr_zero(k);
            if(i>=LOG)break;
            v=to[i][v];
        }
        return v;
    }
    T prod(ll v,unsigned long long k){return query(v,k).second;}
};

/*
細かい注意点
0-indexed。to[v]は1回移動先、cost[v]はその移動の集約値。同じ長さの配列を渡す。
全移動先は0..N-1。opは結合則を満たし、eは単位元。非可換な演算にも対応。
kはunsigned long long。構築は64段でO(N)。各照会はkの立っているビットだけを処理する。
jumpは移動先のみ参照し、opを呼ばない。

使える関数一覧
BinaryLifting<T> db(to,cost,e,op); // 構築 O(N)
db.query(v,k);                    // pair<ll,T>: k回後の頂点と集約値 O(1)
db.jump(v,k);                     // ll: k回後の頂点 O(1)
db.prod(v,k);                     // T: k回分の集約値 O(1)

基本の関数
vl to={1,2,0}, cost={2,3,5};
BinaryLifting<ll> db(to,cost,0LL,[](ll a,ll b){return a+b;});
auto [vertex,sum] = db.query(0,4);            // vertex=1, sum=12
auto next = db.jump(0,2);                     // 2
auto value = db.prod(0,2);                    // 5
*/
