template<class Mint=mint>
class SparseAffineSegmentTree {
    struct Tag { Mint a=1,b=0; };
    struct Node { Mint sum=0;Tag tag;int left=0,right=0; };
    ll n_;
    vector<Node> tree_{Node{}};
    static Tag composition(Tag f,Tag g){return {f.a*g.a,f.a*g.b+f.b};}
    void map(int v,ll length,Tag f){
        tree_[v].sum=f.a*tree_[v].sum+f.b*Mint(length);
        tree_[v].tag=composition(f,tree_[v].tag);
    }
    int real(int v){
        if(v!=0)return v;
        if(tree_.size()>=size_t(INT_MAX))std::abort();
        tree_.emplace_back();return static_cast<int>(tree_.size()-1);
    }
    int update(int v,ll l,ll r,ll a,ll b,Tag f){
        v=real(v);
        if(a<=l&&r<=b){map(v,r-l,f);return v;}
        const ll m=l+(r-l)/2;
        int left=tree_[v].left,right=tree_[v].right;
        const auto pending=tree_[v].tag;
        if(pending.a!=Mint(1)||pending.b!=Mint(0)){
            if(left!=0||pending.b!=Mint(0)){left=real(left);map(left,m-l,pending);}
            if(right!=0||pending.b!=Mint(0)){right=real(right);map(right,r-m,pending);}
            tree_[v].tag=Tag{};
        }
        if(a<m)left=update(left,l,m,a,b,f);
        if(m<b)right=update(right,m,r,a,b,f);
        tree_[v].left=left;tree_[v].right=right;
        tree_[v].sum=tree_[left].sum+tree_[right].sum;
        return v;
    }
    Mint query(int v,ll l,ll r,ll a,ll b,Tag inherited)const{
        if(v==0)return inherited.b*Mint(min(r,b)-max(l,a));
        if(a<=l&&r<=b)return inherited.a*tree_[v].sum+inherited.b*Mint(r-l);
        if(tree_[v].tag.a==Mint(0)){
            const Mint value=inherited.a*tree_[v].tag.b+inherited.b;
            return value*Mint(min(r,b)-max(l,a));
        }
        const ll m=l+(r-l)/2;
        inherited=composition(inherited,tree_[v].tag);
        if(b<=m)return query(tree_[v].left,l,m,a,b,inherited);
        if(m<=a)return query(tree_[v].right,m,r,a,b,inherited);
        return query(tree_[v].left,l,m,a,b,inherited)+query(tree_[v].right,m,r,a,b,inherited);
    }
    void check(ll l,ll r)const{if(l<0||l>r||r>n_)std::abort();}
    int root_=0;
public:
    explicit SparseAffineSegmentTree(ll n):n_(n){if(n<0)std::abort();}
    ll size()const{return n_;}
    size_t nodes_used()const{return tree_.size()-1;}
    void apply(ll l,ll r,Mint a,Mint b){
        check(l,r);
        if(l!=r&&(a!=Mint(1)||b!=Mint(0)))root_=update(root_,0,n_,l,r,{a,b});
    }
    Mint prod(ll l,ll r)const{check(l,r);return l==r?Mint(0):query(root_,0,n_,l,r,{});}
    Mint all_prod()const{return tree_[root_].sum;}
    void set(ll i,Mint x){if(i<0||i>=n_)std::abort();apply(i,i+1,0,x);}
    Mint get(ll i)const{if(i<0||i>=n_)std::abort();return prod(i,i+1);}
};

/*
細かい注意点
長さはlong longの非負整数。全要素0、添字0始まり、区間は半開。
Mintは整数から構築できる剰余型。codecfでは既存の<atcoder/modint>でmintを使える。
照会はノードを追加しない。U回の更新に対して領域O(1+U log(N+2))。
区間更新・集計では区間が重なる子だけをたどる。

使える関数一覧
SparseAffineSegmentTree<Mint> seg(N); // 全要素0で構築 O(1)
seg.size(), seg.nodes_used();         // 長さと使用ノード数 O(1)
seg.apply(l,r,a,b);                   // a*x+bを適用 償却O(log(N+2))
seg.set(i,x), seg.get(i);              // 点代入・点取得 O(log(N+2))、代入は償却
seg.prod(l,r);                        // Mint: 半開区間の和 O(log(N+2))
seg.all_prod();                       // Mint: 全体和 O(1)

基本の関数
SparseAffineSegmentTree<> seg(1LL<<40);
seg.apply(5,10,1,3);
seg.apply(6,8,2,1);
assert(seg.prod(5,10)==23);
*/
