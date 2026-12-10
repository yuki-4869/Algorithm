template<class T,auto op,auto identity,auto inverse>
class GroupUnionFind{
    std::vector<int> parent_;
    std::vector<T> relative_;

    static int checked_size(int n){
        if(n<0)std::abort();
        return n;
    }
    void check(int v)const{
        if(v<0||static_cast<std::size_t>(v)>=parent_.size())std::abort();
    }
    int root(int v){
        const int parent=parent_[v];
        if(parent<0)return v;
        if(parent_[parent]<0)return parent;
        const int r=root(parent);
        relative_[v]=op(relative_[parent],relative_[v]);
        return parent_[v]=r;
    }

public:
    explicit GroupUnionFind(int n=0):parent_(checked_size(n),-1),relative_(n,identity()){}

    int leader(int v){check(v);return root(v);}
    bool same(int u,int v){return leader(u)==leader(v);}
    int size(int v){return -parent_[leader(v)];}

    T weight(int v){
        leader(v);
        return relative_[v];
    }
    std::optional<T> diff(int u,int v){
        if(!same(u,v))return std::nullopt;
        return op(inverse(relative_[u]),relative_[v]);
    }
    std::optional<int> merge(int u,int v,const T& w){
        int a=leader(u),b=leader(v);
        if(a==b){
            if(op(inverse(relative_[u]),relative_[v])==w)return a;
            return std::nullopt;
        }

        T offset=(a==u?w:op(relative_[u],w));
        if(b!=v)offset=op(offset,inverse(relative_[v]));
        if(parent_[a]>parent_[b]){
            std::swap(a,b);
            offset=inverse(offset);
        }
        relative_[b]=std::move(offset);
        parent_[a]+=parent_[b];
        parent_[b]=a;
        return a;
    }
    std::vector<std::vector<int>> groups(){
        const int n=parent_.size();
        std::vector<int> index(n);
        std::vector<std::vector<int>> result;
        result.reserve(std::count_if(parent_.begin(),parent_.end(),[](int p){return p<0;}));
        for(int v=0;v<n;++v)if(parent_[v]<0){
            index[v]=result.size();
            result.emplace_back().reserve(-parent_[v]);
        }
        for(int v=0;v<n;++v)result[index[root(v)]].push_back(v);
        return result;
    }
};

/*
細かい注意点
頂点は0-indexed。op(x,y)は群の積xy、identity()は単位元、inverse(x)は逆元。Tの等値比較を使う。
merge(u,v,w)はpotential(u)^(-1)*potential(v)=wを課す。既に連結で矛盾するときはnullopt。
左右の積の順序を保つ。Library Checkerのa_u=a_v*xならmerge(v,u,x)とする。
各群演算をO(1)としたとき、各頂点操作は償却O(alpha(N))。構築と領域はO(N+1)。
親がすでに代表の頂点では群の積を省く。groupsは各成分の頂点数だけ出力領域を確保する。

使える関数一覧
GroupUnionFind<T,op,identity,inverse> uf(N=0);  // N個の成分で初期化
uf.leader(v);     // int: 成分の代表
uf.same(u,v);     // bool: 同じ成分に属するか
uf.size(v);       // int: 成分の大きさ
uf.weight(v);     // T: potential(leader(v))^(-1)*potential(v)
uf.diff(u,v);     // optional<T>: potential(u)^(-1)*potential(v)。非連結ならnullopt
uf.merge(u,v,w);  // optional<int>: 更新後の代表。矛盾ならnullopt
uf.groups();      // vector<vector<int>>: 成分ごとの頂点集合 O(N alpha(N)+1)

基本の関数
auto plus=[](ll a,ll b){return a+b;};
auto zero=[](){return 0LL;};
auto minus=[](ll x){return -x;};
GroupUnionFind<ll,plus,zero,minus> uf(3);
if(!uf.merge(0,1,4)||!uf.merge(1,2,-1))std::abort();
if(uf.diff(0,2)!=3||uf.merge(0,2,5))std::abort();
*/
