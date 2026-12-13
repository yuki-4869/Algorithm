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

/*
細かい注意点
0-indexed。N は int に収まる頂点数。to は vl。更新は build で全体を再構築する。
to[v] は v より大きい頂点または終点を表す -1。境界探索は始点を含み、該当なしは -1。
jump の k は unsigned long long、get は 0 <= i < 64。

使える関数一覧
DoublingDag db(to); // —          構築 O(N log N)
db.build(to)        // void       再構築 O(N log N)
db.jump(v,k)        // ll         v から k 回移動した頂点。終点を越えると -1 O(log N)
db.jump_all(k)      // vl         全始点の jump(v,k) を添字順に返す O(N log N)
db.get(v,i)         // ll         2^i 回後の頂点。移動できなければ -1 O(1)
db.last(v)          // ll         最終到達頂点。終点からなら v O(1)
db.depth(v)         // ll         終点までの移動回数 O(1)
db.distance(l,r)    // ll         l から r にちょうど着く回数。到達不能なら -1 O(log N)
db.reachable(l,r)   // bool       l から r にちょうど着けるか O(log N)
db.min_steps(l,r)   // ll         r 以上に着く最小移動回数 O(log N)
db.max_steps(l,r)   // ll         r 以下に留まる最大移動回数 O(log N)
db.lower_bound(l,r) // ll         最初の r 以上の頂点 O(log N)
db.upper_bound(l,r) // ll         最初の r より大きい頂点 O(log N)
db.last_lt(l,r)     // ll         最後の r 未満の頂点 O(log N)
db.last_le(l,r)     // ll         最後の r 以下の頂点 O(log N)

基本の関数
vl to={2,-1,5,-1,-1,8,-1,-1,-1};
DoublingDag db(to);
assert(db.jump(0,2)==5 && db.jump(0,4)==-1);
assert(db.distance(0,4)==-1 && db.min_steps(0,4)==2);
assert(db.max_steps(0,4)==1 && db.lower_bound(0,4)==5);
assert(db.last(0)==8 && db.depth(0)==3);
*/
