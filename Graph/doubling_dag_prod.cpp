#ifndef YUKI4869_DOUBLING_DAG_DEFINED
#define YUKI4869_DOUBLING_DAG_DEFINED
struct DoublingDag{
protected:
    int n;
    vector<int> rem,tail;
    vector<vector<int>> up;
    pair<ll,ll> scan(ll v,ll r,bool strict) const{
        auto ok=[&](ll x){return strict?x<r:x<=r;};
        if(!ok(v))return {-1,-1};
        ll k=0;
        for(int i=(int)up.size()-1;i>=0;--i){
            int u=up[i][v];
            if(u<0||!ok(u))continue;
            v=u; k+=1LL<<i;
        }
        return {v,k};
    }
public:
    DoublingDag(const vl& f){build(f);}
    void build(const vl& f){
        n=(int)f.size();
        rem.assign(n,0); tail.resize(n);
        for(int v=n-1;v>=0;--v){
            if(f[v]<0)tail[v]=v;
            else{
                rem[v]=rem[f[v]]+1;
                tail[v]=tail[f[v]];
            }
        }
        up.clear();
        up.emplace_back(f.begin(),f.end());
        for(int i=1;i<std::bit_width((unsigned)n);++i){
            const auto& a=up.back();
            vector<int> b(n,-1);
            for(int v=0;v<n;++v)if(a[v]>=0)b[v]=a[a[v]];
            up.push_back(std::move(b));
        }
    }
    ll last(ll v) const{return tail[v];}
    ll depth(ll v) const{return rem[v];}
    ll get(ll v,int i) const{return 0<=i&&i<(int)up.size()?up[i][v]:-1;}
    ll jump(ll v,unsigned long long k) const{
        if(k>(unsigned long long)rem[v])return -1;
        for(;k;k&=k-1)v=up[std::countr_zero(k)][v];
        return v;
    }
    vl jump_all(unsigned long long k) const{
        vl ans(n);
        for(int v=0;v<n;++v)ans[v]=jump(v,k);
        return ans;
    }
    ll distance(ll l,ll r) const{
        if(l>r||r>=n||tail[l]!=tail[r])return -1;
        ll k=rem[l]-rem[r];
        return k>=0&&jump(l,k)==r?k:-1;
    }
    bool reachable(ll l,ll r) const{return distance(l,r)>=0;}
    ll min_steps(ll l,ll r) const{
        if(l>=r)return 0;
        if(tail[l]<r)return -1;
        return scan(l,r,true).second+1;
    }
    ll max_steps(ll l,ll r) const{return scan(l,r,false).second;}
    ll lower_bound(ll l,ll r) const{return l>=r?l:up[0][scan(l,r,true).first];}
    ll upper_bound(ll l,ll r) const{return l>r?l:up[0][scan(l,r,false).first];}
    ll last_lt(ll l,ll r) const{return scan(l,r,true).first;}
    ll last_le(ll l,ll r) const{return scan(l,r,false).first;}
};
#endif
template<class S,auto op,auto e>
struct DoublingDagProd:DoublingDag{
private:
    vector<vector<S>> dat;
    void init(const vector<S>& a){
        dat.clear(); dat.reserve(up.size());
        dat.push_back(a);
        for(int i=1;i<(int)up.size();++i){
            const auto& x=dat.back();
            auto& y=dat.emplace_back(n,e());
            for(int v=0;v<n;++v)if(up[i][v]>=0)y[v]=op(x[v],x[up[i-1][v]]);
        }
    }
public:
    DoublingDagProd(const vl& f,const vector<S>& a):DoublingDag(f){init(a);}
    void build(const vl& f,const vector<S>& a){
        DoublingDag::build(f);
        init(a);
    }
    pair<ll,S> query(ll v,ll k) const{
        if(k<0||k>rem[v])return {-1,e()};
        S ans=e();
        for(;k;k&=k-1){
            int i=std::countr_zero((unsigned)k);
            ans=op(ans,dat[i][v]);
            v=up[i][v];
        }
        return {v,ans};
    }
    S prod(ll v,ll k) const{return query(v,k).second;}
    S prod_to(ll l,ll r) const{return prod(l,distance(l,r));}
    S prod_lt(ll l,ll r) const{return prod(l,scan(l,r,true).second);}
    S prod_le(ll l,ll r) const{return prod(l,scan(l,r,false).second);}
    template<class G> ll max_right(ll v,G g) const{
        S ans=e();
        ll k=0;
        for(int i=(int)up.size()-1;i>=0;--i){
            if(up[i][v]<0)continue;
            S next=op(ans,dat[i][v]);
            if(!g(next))continue;
            ans=std::move(next);
            v=up[i][v]; k+=1LL<<i;
        }
        return k;
    }
    template<class G> ll min_steps_if(ll v,G g) const{
        if(g(e()))return 0;
        ll k=max_right(v,[&](const S& x){return !g(x);});
        return k==rem[v]?-1:k+1;
    }
};

/*
細かい注意点
0-indexed。N は int に収まる頂点数。to は vl。更新は build で全体を再構築する。
to[v] は v より大きい頂点または終点を表す -1。境界探索は始点を含み、該当なしは -1。
jump の k は unsigned long long、get は 0 <= i < 64。
a[v] は v から出る辺の値。a.size()==N。op は移動順に結合し、e() は単位元。中間値も S に収める。
max_right は g(e()) が真で真→偽、min_steps_if は偽→真の単調判定。0 回の集約値は e()。
終点の a は不使用。移動不能な prod 系は e()。到達の可否は reachable などで確認する。

使える関数一覧
DoublingDagProd<S,op,e> db(to,a); // —          構築 O(N log N)
db.build(to,a)                    // void       再構築 O(N log N)
db.jump(v,k)                      // ll         v から k 回移動した頂点。終点を越えると -1 O(log N)
db.jump_all(k)                    // vl         全始点の jump(v,k) を添字順に返す O(N log N)
db.get(v,i)                       // ll         2^i 回後の頂点。移動できなければ -1 O(1)
db.last(v)                        // ll         最終到達頂点。終点からなら v O(1)
db.depth(v)                       // ll         終点までの移動回数 O(1)
db.distance(l,r)                  // ll         l から r にちょうど着く回数。到達不能なら -1 O(log N)
db.reachable(l,r)                 // bool       l から r にちょうど着けるか O(log N)
db.min_steps(l,r)                 // ll         r 以上に着く最小移動回数 O(log N)
db.max_steps(l,r)                 // ll         r 以下に留まる最大移動回数 O(log N)
db.lower_bound(l,r)               // ll         最初の r 以上の頂点 O(log N)
db.upper_bound(l,r)               // ll         最初の r より大きい頂点 O(log N)
db.last_lt(l,r)                   // ll         最後の r 未満の頂点 O(log N)
db.last_le(l,r)                   // ll         最後の r 以下の頂点 O(log N)
db.prod(v,k)                      // S          k 回の移動の集約値 O(log N)
db.query(v,k)                     // pair<ll,S> k 回後の頂点と集約値。移動不能なら {-1,e()} O(log N)
db.prod_to(l,r)                   // S          r にちょうど着くまでの集約値 O(log N)
db.prod_lt(l,r)                   // S          last_lt(l,r) に着くまでの集約値 O(log N)
db.prod_le(l,r)                   // S          last_le(l,r) に着くまでの集約値 O(log N)
db.max_right(v,g)                 // ll         終点までで g が真となる最大移動回数 O(log N)
db.min_steps_if(v,g)              // ll         終点までで g が真となる最小移動回数。なければ -1 O(log N)

基本の関数
constexpr auto op=[](ll a,ll b){return a+b;};
constexpr auto e=[](){return 0LL;};
vl to={2,-1,5,-1,-1,8,-1,-1,-1}, a={3,0,4,0,0,6,0,0,0};
DoublingDagProd<ll,op,e> db(to,a);
ll k=db.max_right(0,[](ll x){return x<=10;});
auto [v,sum]=db.query(0,k);
assert(k==2 && v==5 && sum==7);
assert(db.prod_to(0,8)==13 && db.prod_lt(0,5)==3);
assert(db.prod_le(0,5)==7 && db.min_steps_if(0,[](ll x){return x>=8;})==3);
*/
