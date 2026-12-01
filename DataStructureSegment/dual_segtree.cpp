template<class S,class F,auto mapping,auto composition,auto id>
class DualSegTree {
    int n,base=1,height=0;
    vector<S> values;
    vector<F> tags;
    vector<unsigned char> pending;

    void record(int k,const F& f){
        tags[k]=pending[k]?composition(f,tags[k]):f;
        pending[k]=1;
    }
    void push(int k){
        if(!pending[k])return;
        record(k*2,tags[k]);
        record(k*2+1,tags[k]);
        tags[k]=id();
        pending[k]=0;
    }
    int expose(int k){
        if(k<0||k>=n)std::abort();
        int leaf=k+base;
        for(int h=height;h>0;--h)push(leaf>>h);
        return leaf;
    }
public:
    explicit DualSegTree(const vector<S>& a):n(0),values(a){
        if(a.size()>size_t(1<<29))std::abort();
        n=a.size();
        while(base<n){base*=2;++height;}
        tags.assign(base*2,id());
        pending.resize(base*2);
    }
    void set(int k,S x){
        int leaf=expose(k);
        values[k]=std::move(x);
        tags[leaf]=id();
        pending[leaf]=0;
    }
    S get(int k){
        if(k<0||k>=n)std::abort();
        std::optional<F> combined;
        for(int index=k+base;index>0;index>>=1)if(pending[index]){
            if(combined)*combined=composition(tags[index],*combined);
            else combined.emplace(tags[index]);
        }
        return combined?mapping(*combined,values[k]):values[k];
    }
    void apply(int k,F f){
        int leaf=expose(k);
        record(leaf,f);
    }
    void apply(int l,int r,F f){
        if(l<0||l>r||r>n)std::abort();
        if(l==r)return;
        l+=base;r+=base;
        for(int h=height;h>0;--h){
            if(((l>>h)<<h)!=l)push(l>>h);
            if(((r>>h)<<h)!=r)push((r-1)>>h);
        }
        while(l<r){
            if(l&1){record(l,f);++l;}
            if(r&1){--r;record(r,f);}
            l>>=1;r>>=1;
        }
    }
};

/*
細かい注意点
添字は0始まり、区間は[l,r)。空区間・空配列に対応。要素数は2^29以下。
mapping(f,x)はf(x)。composition(f,g)は先にg、後にf。id()は恒等写像。
写像の合成は結合的で、mapping(id(),x)==x、mapping(composition(f,g),x)==mapping(f,mapping(g,x))を満たすこと。
getは経路上の保留タグを合成して値を返す。既存の宣言に合わせて非const。
setはその点の過去の写像を反映済みの値を上書きする。

使える関数一覧
DualSegTree<S,F,mapping,composition,id> seg(a); // vector<S> から構築 O(N)
seg.set(k,x);       // void: 1点を上書き O(log(N+2))
seg.get(k);         // S: 1点の値 O(log(N+2))
seg.apply(k,f);     // void: 1点へ写像を適用 O(log(N+2))
seg.apply(l,r,f);   // void: 区間へ写像を適用 O(log(N+2))

基本の関数
using F=pair<mint,mint>;
constexpr auto mapping=[](F f,mint x){return f.first*x+f.second;};
constexpr auto composition=[](F f,F g){return F{f.first*g.first,f.first*g.second+f.second};};
constexpr auto id=[](){return F{1,0};};
DualSegTree<mint,F,mapping,composition,id> seg(vector<mint>{1,2,3});
seg.apply(0,2,{2,1});
seg.apply(1,{3,0});
if(seg.get(1)!=15)std::abort();
seg.set(1,4);
if(seg.get(1)!=4)std::abort();
*/
