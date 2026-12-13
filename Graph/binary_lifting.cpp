#ifndef YUKI4869_DOUBLING_FUNCTIONAL_DEFINED
#define YUKI4869_DOUBLING_FUNCTIONAL_DEFINED
struct FunctionalGraph{
    ll n;
    vl to, indeg, cycle_id, cycle_pos, cycle_len, dist, root_cycle, root_pos;
    vb on_cycle;
    vvl rev;
    FunctionalGraph(const vl& _to){ build(_to); }
    void build(const vl& _to){
        to=_to; n=to.size();
        indeg.assign(n,0);
        rev.assign(n,{});
        rep(v,n)++indeg[to[v]];
        rep(v,n)rev[v].reserve(indeg[v]);
        rep(v,n)rev[to[v]].pb(v);
        vl order;
        order.reserve(n);
        rep(v,n)if(indeg[v]==0)order.push_back(v);
        for(size_t i=0;i<order.size();++i){
            const ll u=to[order[i]];
            if(--indeg[u]==0)order.push_back(u);
        }
        on_cycle.assign(n,false);
        cycle_id.assign(n,-1);
        cycle_pos.assign(n,-1);
        root_cycle.assign(n,-1);
        root_pos.assign(n,-1);
        dist.assign(n,-1);
        cycle_len.clear();
        ll cid=0;
        rep(s,n){
            if(indeg[s]==0 || cycle_id[s]!=-1) continue;
            ll v=s, pos=0;
            do{
                on_cycle[v]=true;
                cycle_id[v]=cid;
                cycle_pos[v]=pos;
                root_cycle[v]=v;
                root_pos[v]=pos;
                dist[v]=0;
                v=to[v];
                pos++;
            }while(v!=s);
            cycle_len.pb(pos);
            cid++;
        }
        for(auto it=order.rbegin();it!=order.rend();++it){
            const ll v=*it,u=to[v];
            dist[v]=dist[u]+1;
            cycle_id[v]=cycle_id[u];
            root_cycle[v]=root_cycle[u];
            root_pos[v]=root_pos[u];
        }
    }
    bool is_cycle(ll v) const{
        return on_cycle[v];
    }
    ll get_cycle_id(ll v) const{
        return cycle_id[v];
    }
    ll get_dist(ll v) const{
        return dist[v];
    }
    ll get_root(ll v) const{
        return root_cycle[v];
    }
    ll get_cycle_len(ll v) const{
        return cycle_len[cycle_id[v]];
    }
    ll get_cycle_pos(ll v) const{
        return root_pos[v];
    }
};
struct DoublingFunctionalBase:FunctionalGraph{
protected:
    mutable vector<vector<int>> to;
    void prepare(int levels) const{
        if(to.empty())to.emplace_back(FunctionalGraph::to.begin(),FunctionalGraph::to.end());
        while((int)to.size()<levels){
            const auto& a=to.back();
            vector<int> b(n);
            for(int v=0;v<n;++v)b[v]=a[a[v]];
            to.push_back(std::move(b));
        }
    }
    void init(){
        to.clear();
        prepare(std::bit_width((unsigned)n));
    }
    DoublingFunctionalBase(const vl& f):FunctionalGraph(f){init();}
    void build(const vl& f){
        FunctionalGraph::build(f);
        init();
    }
public:
    ll orbit_size(ll v) const{return dist[v]+get_cycle_len(v);}
    ll get(ll v,int i) const{
        if(i<0||i>=64)return -1;
        return i<(int)to.size()?to[i][v]:jump(v,1ULL<<i);
    }
    ll jump(ll v,unsigned long long k) const{
        if(k>=(unsigned long long)orbit_size(v))k=dist[v]+(k-dist[v])%get_cycle_len(v);
        for(;k;k&=k-1)v=to[std::countr_zero(k)][v];
        return v;
    }
    vl jump_all(unsigned long long k) const{
        vl ans(n);
        for(int v=0;v<n;++v)ans[v]=jump(v,k);
        return ans;
    }
    ll distance(ll u,ll v) const{
        if(cycle_id[u]!=cycle_id[v]||dist[u]<dist[v])return -1;
        if(on_cycle[v]){
            ll len=get_cycle_len(v);
            return dist[u]+(cycle_pos[v]-root_pos[u]+len)%len;
        }
        ll d=dist[u]-dist[v];
        return jump(u,d)==v?d:-1;
    }
    bool reachable(ll u,ll v) const{return distance(u,v)>=0;}
    ll meet(ll u,ll v) const{
        if(u==v)return 0;
        if(cycle_id[u]!=cycle_id[v])return -1;
        if(dist[u]!=dist[v]){
            ll t=max(dist[u],dist[v]);
            return jump(u,t)==jump(v,t)?t:-1;
        }
        if(root_cycle[u]!=root_cycle[v])return -1;
        ll ans=0;
        for(int i=std::bit_width((unsigned)dist[u]);i-->0;){
            if(to[i][u]==to[i][v])continue;
            u=to[i][u]; v=to[i][v];
            ans+=1LL<<i;
        }
        return ans+1;
    }
};
struct DoublingFunctional:DoublingFunctionalBase{
    using FunctionalGraph::to;
    DoublingFunctional(const vl& f):DoublingFunctionalBase(f){}
    using DoublingFunctionalBase::build;
};
#endif
template<class T,class F=function<T(T,T)>>
struct BinaryLifting:DoublingFunctionalBase{
    using DoublingFunctionalBase::to;
    mutable int LOG=0;
    mutable vector<vector<T>> dat;
    T e;
    F op;
protected:
    using U=unsigned long long;
    void extend(U k) const{
        int h=std::bit_width(k);
        if(h<=LOG)return;
        prepare(h);
        while(LOG<h){
            const auto& prev=dat.back();
            vector<T> row;
            row.reserve(n);
            for(int v=0;v<n;++v)row.push_back(op(prev[v],prev[to[LOG-1][v]]));
            dat.push_back(std::move(row));
            ++LOG;
        }
    }
    BinaryLifting(const vl& f,const vector<T>& a,T unit,F combine,U k)
        :DoublingFunctionalBase(f),e(unit),op(combine){
        dat.push_back(a); LOG=1;
        extend(k);
    }
    void reset(const vl& f,const vector<T>& a,U k){
        DoublingFunctionalBase::build(f);
        dat.clear(); dat.push_back(a); LOG=1;
        extend(k);
    }
public:
    BinaryLifting(const vl& f,const vector<T>& a,T unit,F combine)
        :BinaryLifting(f,a,unit,combine,~0ULL){}
    pair<ll,T> query(ll v,U k) const{
        extend(k);
        T ans=e;
        for(;k;k&=k-1){
            int i=std::countr_zero(k);
            ans=op(ans,dat[i][v]);
            v=to[i][v];
        }
        return {v,ans};
    }
    T prod(ll v,U k) const{return query(v,k).second;}
    vector<T> prod_all(U k) const{
        vector<T> ans;
        ans.reserve(n);
        for(int v=0;v<n;++v)ans.push_back(prod(v,k));
        return ans;
    }
    template<class G> U max_right(ll v,U limit,G g) const{
        extend(limit);
        T ans=e;
        U k=0;
        for(int i=std::bit_width(limit);i-->0;){
            U len=1ULL<<i;
            if(len>limit-k)continue;
            T next=op(ans,dat[i][v]);
            if(!g(next))continue;
            ans=std::move(next);
            v=to[i][v]; k+=len;
        }
        return k;
    }
    template<class G> LL min_steps_if(ll v,U limit,G g) const{
        if(g(e))return 0;
        U k=max_right(v,limit,[&](const T& x){return !g(x);});
        return k==limit?LL(-1):LL(k)+1;
    }
};
template<class S,auto Op,auto E>
struct DoublingFunctionalProd:BinaryLifting<S,decltype(Op)>{
    using FunctionalGraph::to;
    DoublingFunctionalProd(const vl& f,const vector<S>& a,unsigned long long k=0)
        :BinaryLifting<S,decltype(Op)>(f,a,E(),Op,k){}
    void build(const vl& f,const vector<S>& a,unsigned long long k=0){
        this->reset(f,a,k);
    }
};

/*
細かい注意点
0-indexed。N は int に収まる頂点数。to は vl。更新は build で全体を再構築する。
各頂点に 0 <= to[v] < N を1つ指定。自己ループ可。distance と meet は 0 回も含む。
jump の k は unsigned long long、get は 0 <= i < 64。
get(v,i) は 2^i <= N のとき O(1)。それを超える場合も jump で計算可能。
a[v] は v から出る辺の値。a.size()==N。op は移動順に結合し、e() は単位元。中間値も S に収める。
max_right は g(e()) が真で真→偽、min_steps_if は偽→真の単調判定。0 回の集約値は e()。
U は unsigned long long。K 省略時は必要な集約段を初回照会時に追加。K 指定時も超過分は自動追加。
B は集約の最大回数のビット長（1～64）。表を1段追加するごとに O(N) が別途必要。
旧 BinaryLifting は単位元を値で指定。64段すべての集約が T に収まること。

使える関数一覧
DoublingFunctionalProd<S,op,e> db(to,a);   // —          構築。集約表は後から拡張 O(N log N)
DoublingFunctionalProd<S,op,e> db(to,a,K); // —          構築 O(N (log N + B))
db.build(to,a)                             // void       再構築。集約表は後から拡張 O(N log N)
db.build(to,a,K)                           // void       再構築 O(N (log N + B))
db.jump(v,k)                               // ll         v から k 回移動した頂点 O(log N)
db.jump_all(k)                             // vl         全始点の k 回後の頂点を添字順に返す O(N log N)
db.get(v,i)                                // ll         2^i 回後の頂点（表の範囲内なら定数時間） O(log N)
db.distance(u,v)                           // ll         u から初めて v に着く回数。到達不能なら -1 O(log N)
db.reachable(u,v)                          // bool       u から v に到達できるか O(log N)
db.meet(u,v)                               // ll         2人が同時に進み初めて一致する時刻。会えなければ -1 O(log N)
db.orbit_size(v)                           // ll         v を含めて到達できる異なる頂点数 O(1)
db.is_cycle(v)                             // bool       v 自身がサイクル上にあるか O(1)
db.get_cycle_id(v)                         // ll         最終的に入るサイクルの番号 O(1)
db.get_cycle_len(v)                        // ll         そのサイクルの頂点数 O(1)
db.get_dist(v)                             // ll         最初にサイクルに入るまでの辺数 O(1)
db.get_root(v)                             // ll         最初に到達するサイクル上の頂点 O(1)
db.get_cycle_pos(v)                        // ll         入口のサイクル内の位置（0 始まり） O(1)
db.prod(v,k)                               // S          k 回の移動の集約値 O(B)
db.query(v,k)                              // pair<ll,S> k 回後の頂点と集約値 O(B)
db.prod_all(k)                             // vector<S>  全始点の prod(v,k) を添字順に返す O(N B)
db.max_right(v,limit,g)                    // U          limit 回以内で g が真となる最大移動回数 O(B)
db.min_steps_if(v,limit,g)                 // LL         limit 回以内で g が真となる最小移動回数。なければ -1 O(B)
FunctionalGraph fg(to);                    // —          サイクル分解のみ。上記のサイクル情報を取得可能 O(N)
fg.build(to)                               // void       サイクル分解の再構築 O(N)
BinaryLifting<T> bl(to,a,unit,combine);    // —          従来の集約形式。64段を構築 O(64N)
db.n, db.to, db.rev, db.indeg, db.on_cycle, db.cycle_id, db.cycle_len, db.cycle_pos, db.dist, db.root_cycle, db.root_pos は参照用。

基本の関数
constexpr auto op=[](ll a,ll b){return a+b;};
constexpr auto e=[](){return 0LL;};
vl to={1,2,0}, a={2,3,5};
DoublingFunctionalProd<ll,op,e> db(to,a,10);
auto [v,sum]=db.query(0,4);
assert(v==1 && sum==12);
assert(db.prod(0,3)==10);
assert(db.max_right(0,10,[](ll x){return x<=12;})==4);
assert(db.min_steps_if(0,10,[](ll x){return x>=13;})==5);
*/
