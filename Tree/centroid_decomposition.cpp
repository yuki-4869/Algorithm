namespace centroid_decomposition_detail {
    graph unweighted_tree(const vector<vector<pll>>& g){
        graph result(g.size());
        for(size_t v=0;v<g.size();++v){
            result[v].reserve(g[v].size());
            for(const auto& edge:g[v])result[v].push_back(edge.first);
        }
        return result;
    }
}

class CentroidDecomposition{
    struct Info{int in,out,parent;};
    vector<Info> info_;
    vector<vector<pll>> ancestors_;
    vl order_,children_,mass_;
    vector<int> offset_;
    void check(ll v)const{if(v<0||v>=size())std::abort();}
    static ll plus_checked(ll a,ll b){
        ll s;
        if(__builtin_add_overflow(a,b,&s))std::abort();
        return s;
    }
    template<bool Weighted,class G>
    void init(const G&g,const vl&w){
        if(g.size()>size_t(INT_MAX)||(!w.empty()&&w.size()!=g.size()))std::abort();
        const int n=int(g.size());
        const bool by_mass=!w.empty();
        if(by_mass){
            ll total=0;
            for(ll x:w){
                if(x<0)std::abort();
                total=plus_checked(total,x);
            }
        }
        vector<int> par(n,-2),stack;
        vl up(Weighted?n:0);
        vl ord;
        ord.reserve(n);
        if(n){par[0]=-1;stack.push_back(0);}
        while(!stack.empty()){
            int v=stack.back();stack.pop_back();
            ord.push_back(v);
            bool back=false;
            for(const auto&e:g[v]){
                ll to,cost=1;
                if constexpr(std::same_as<G,graph>)to=e;
                else{to=e.first;cost=e.second;}
                if(to<0||to>=n)std::abort();
                int u=int(to);
                if(u==par[v]){
                    if(back)std::abort();
                    if constexpr(Weighted)if(cost!=up[v])std::abort();
                    back=true;
                }else{
                    if(par[u]!=-2)std::abort();
                    par[u]=v;
                    if constexpr(Weighted)up[u]=cost;
                    stack.push_back(u);
                }
            }
            if(back!=(v!=0))std::abort();
        }
        if(int(ord.size())!=n)std::abort();
        vector<vector<pll>> paths(n);
        vector<Info> info(n);
        vl mass(by_mass?n:0);
        vector<int> offset(size_t(n)+1);
        using D=conditional_t<Weighted,ll,int>;
        struct Step{int prev;D dist;};
        struct Task{int l,r,h;};
        vector<vector<Step>> hist;
        vector<Task> todo;
        vector<int> centers,pos=std::move(stack),sz(n);
        pos.resize(n);
        vector<D> d(n);
        vl sum(by_mass?n:0);
        if(n)todo.push_back({0,n,0});
        while(!todo.empty()){
            auto [l,r,h]=todo.back();todo.pop_back();
            int mid=l;
            if(r-l>1){
                for(int i=l;i<r;i++)sz[ord[i]]=1;
                if(by_mass){
                    for(int i=l;i<r;i++)sum[ord[i]]=w[ord[i]];
                    for(int i=r-1;i>l;i--){
                        int v=int(ord[i]);
                        sum[par[v]]+=sum[v];
                        sz[par[v]]+=sz[v];
                    }
                    ll total=sum[ord[l]];
                    mid=r-1;
                    if(total)while(sum[ord[mid]]<=total/2)--mid;
                    else while(sz[ord[mid]]<=(r-l)/2)--mid;
                }else{
                    for(int i=r-1;i>l;i--){
                        int v=int(ord[i]);
                        if(sz[v]>(r-l)/2){mid=i;break;}
                        sz[par[v]]+=sz[v];
                    }
                }
            }
            const int c=int(ord[mid]),p=h?centers[h-1]:-1;
            info[c]={l,r,p};
            if(p!=-1)++offset[p];
            if(by_mass)mass[c]=r-l==1?w[c]:sum[ord[l]];
            auto&path=paths[c];
            path.resize(h+1);
            path[h]={c,0};
            for(int j=h-1,k=pos[c];j>=0;--j){
                const auto&s=hist[j][k];
                path[j]={centers[j],s.dist};
                k=s.prev;
            }
            if(r-l==1)continue;
            if(int(hist.size())==h){hist.emplace_back();centers.push_back(c);}
            centers[h]=c;
            auto&layer=hist[h];
            layer.resize(r-l);
            auto step=[&](int v,D x)->D{
                if constexpr(Weighted)return plus_checked(x,up[v]);
                else return x+1;
            };
            int len=sz[c];
            d[c]=0;
            for(int v=c;v!=ord[l];v=par[v]){
                d[par[v]]=step(v,d[v]);
                sz[par[v]]=0;
            }
            for(int i=l;i<r;i++){
                int v=int(ord[i]);
                if(v==c)continue;
                if(i>=mid||sz[v])d[v]=step(v,d[par[v]]);
                layer[i-l]={pos[v],d[v]};
                pos[v]=i-l;
            }
            if(l!=mid)rotate(ord.begin()+l,ord.begin()+mid,ord.begin()+mid+len);
            if(l+len<r)todo.push_back({l+len,r,h+1});
            for(int i=l+1;i<l+len;){
                int j=i+sz[ord[i]];
                todo.push_back({i,j,h+1});
                i=j;
            }
        }
        for(int i=1;i<n;i++)offset[i]+=offset[i-1];
        offset[n]=n?n-1:0;
        vl kids(offset[n]);
        for(int i=n-1;i>0;--i){
            int p=info[ord[i]].parent;
            kids[--offset[p]]=ord[i];
        }
        info_=std::move(info);ancestors_=std::move(paths);order_=std::move(ord);
        children_=std::move(kids);offset_=std::move(offset);mass_=std::move(mass);
    }
public:
    CentroidDecomposition()=default;
    explicit CentroidDecomposition(const graph&g,const vl&w={}){build(g,w);}
    template<class Entry> requires std::same_as<Entry,pll>
    explicit CentroidDecomposition(const vector<vector<Entry>>&g,const vl&w={}){build(g,w);}
    void build(const graph&g){init<false>(g,{});}
    void build(const graph&g,const vl&w){init<false>(g,w);}
    template<class Entry> requires std::same_as<Entry,pll>
    void build(const vector<vector<Entry>>&g){init<false>(g,{});}
    template<class Entry> requires std::same_as<Entry,pll>
    void build(const vector<vector<Entry>>&g,const vl&w){init<false>(g,w);}
    void build_weighted(const vector<vector<pll>>&g,const vl&w={}){init<true>(g,w);}
    ll size()const{return ll(info_.size());}
    bool empty()const{return info_.empty();}
    ll root()const{return empty()?-1:order_[0];}
    ll parent(ll v)const{check(v);return info_[v].parent;}
    ll depth(ll v)const{check(v);return ll(ancestors_[v].size())-1;}
    const vector<pll>&ancestors(ll v)const{check(v);return ancestors_[v];}
    span<const ll> children(ll c)const{
        check(c);
        return span<const ll>(children_).subspan(offset_[c],offset_[c+1]-offset_[c]);
    }
    const vl&order()const{return order_;}
    pll range(ll c)const{check(c);return {info_[c].in,info_[c].out};}
    ll component_size(ll c)const{check(c);return info_[c].out-info_[c].in;}
    ll component_weight(ll c)const{check(c);return mass_.empty()?component_size(c):mass_[c];}
    span<const ll> vertices(ll c)const{
        auto [l,r]=range(c);
        return span<const ll>(order_).subspan(l,r-l);
    }
    bool is_ancestor(ll c,ll v)const{
        check(c);check(v);
        return info_[c].in<=info_[v].in&&info_[v].in<info_[c].out;
    }
    ll ancestor_dist(ll c,ll v)const{
        if(!is_ancestor(c,v))std::abort();
        return ancestors_[v][ancestors_[c].size()-1].second;
    }
    ll branch(ll c,ll v)const{
        return is_ancestor(c,v)&&c!=v?ancestors_[v][ancestors_[c].size()].first:-1;
    }
    template<class F>void for_each_ancestor(ll v,F&&f)const{
        const auto&a=ancestors(v);
        for(size_t i=0;i<a.size();++i)f(a[i].first,a[i].second,i+1<a.size()?a[i+1].first:-1LL);
    }
    ll lca(ll u,ll v)const{
        const auto&a=ancestors(u);const auto&b=ancestors(v);
        size_t l=0,r=min(a.size(),b.size());
        while(r-l>1){
            size_t m=(l+r)/2;
            if(a[m].first==b[m].first)l=m;
            else r=m;
        }
        return a[l].first;
    }
    ll dist(ll u,ll v)const{
        ll h=depth(lca(u,v));
        return plus_checked(ancestors_[u][h].second,ancestors_[v][h].second);
    }
};

/*
細かい注意点
0-indexed の無向木。各辺は両方向に1回ずつ登録。N<=INT_MAX。空の木も可。再帰なし。
g は graph / Graph、wg は Graph。通常の構築は辺数、build_weighted は辺重みの和を距離とする。
辺重みは両方向で一致させる。負辺も可。保存する経路和と dist の答えは ll に収める。
任意の vl w は頂点重み。空なら全点1。指定時は N 項、各値は非負、総和 W は ll に収める。
成分の総重みが0なら頂点数で分割。重心が複数ある場合の選択・子の順序は未規定。
H は祖先列の最大長（空なら1）。通常 O(log(N+2))、頂点重み付き O(log(W+2)+log(N+2))。
構築の時間・領域は O(1+NH)。再構築時は旧データの解放も必要。木の変更後は再構築する。
参照・span は再構築、代入、移動、破棄で無効。戻り値の一覧は参照・span の取得時間を記す。
parent,depth,lca は重心木上。距離は元の木上。所属成分の ID には重心木の子の頂点番号を使う。

使える関数一覧
CentroidDecomposition cd;          // 空の状態                                         O(1)
CentroidDecomposition cd(g);       // 頂点数で分割、距離は辺数                       O(1+NH)
CentroidDecomposition cd(g,w);     // 頂点重みで分割、距離は辺数                     O(1+NH)
cd.build(g);                       // void               頂点数で再構築、辺数距離     O(1+NH)
cd.build(g,w);                     // void               頂点重みで再構築、辺数距離   O(1+NH)
cd.build_weighted(wg,w={});        // void               辺重み付き距離で構築         O(1+NH)
cd.size();                         // ll                 頂点数                       O(1)
cd.empty();                        // bool               空か                         O(1)
cd.root();                         // ll                 重心木の根、空なら -1        O(1)
cd.parent(v);                      // ll                 親、根なら -1                O(1)
cd.depth(v);                       // ll                 深さ、根は0                  O(1)
cd.children(c);                    // span<const ll>     子の一覧                     O(1)
cd.order();                        // const vl&          重心木の先行順               O(1)
cd.range(c);                       // pll                order 上の担当区間 [l,r)     O(1)
cd.vertices(c);                    // span<const ll>     c 自身を含む担当頂点一覧     O(1)
cd.component_size(c);              // ll                 担当頂点数                   O(1)
cd.component_weight(c);            // ll                 担当頂点の重みの和           O(1)
cd.is_ancestor(c,v);               // bool               c が v の祖先か、自身も含む  O(1)
cd.branch(c,v);                    // ll                 c 除去後の所属成分、自身・範囲外は -1 O(1)
cd.ancestors(v);                   // const vector<pll>& 根から {重心,距離}、末尾 {v,0} O(1)
cd.ancestor_dist(c,v);             // ll                 祖先 c と v の距離           O(1)
cd.for_each_ancestor(v,f);         // void               根から f(重心,距離,成分ID)   O(depth(v)+1) 回
cd.lca(u,v);                       // ll                 重心木の最深共通祖先         O(log(H+1))
cd.dist(u,v);                      // ll                 元の木の単純パス長           O(log(H+1))

基本の関数
graph g={{1},{0,2},{1,3},{2,4},{3,5},{4,6},{5}};
CentroidDecomposition cd(g);
assert(cd.root()==3 && cd.lca(0,2)==1 && cd.dist(0,6)==6);
assert(cd.branch(3,0)==1 && cd.branch(3,4)==5);
assert(cd.component_size(1)==3 && cd.ancestor_dist(3,0)==3);
for(ll u:cd.children(3))assert(cd.parent(u)==3);
for(ll v:cd.vertices(1))assert(0<=v && v<=2);
auto [l,r]=cd.range(1);
assert(cd.order()[l]==1 && r-l==3);
cd.for_each_ancestor(0,[&](ll c,ll d,ll b){
    assert(d==cd.dist(c,0) && b==cd.branch(c,0));
});
Graph wg={{{1,7}},{{0,7},{2,4}},{{1,4}}};
cd.build(wg);
assert(cd.dist(0,2)==2);
cd.build_weighted(wg);
assert(cd.dist(0,2)==11);
cd.build_weighted(wg,vl{8,1,1});
assert(cd.root()==0 && cd.component_weight(0)==10 && cd.dist(0,2)==11);
*/
