template<class S,auto op,auto e,class F,auto mapping,auto composition,auto id>
class segtree_beats{
    using U=unsigned;
    int n_,height_;
    U base_;
    vector<S> d_;
    vector<F> lazy_;
    vector<unsigned char> pending_;
    static int length_(size_t n){
        if(n>(1u<<30))std::abort();
        return int(n);
    }
    void point_(int i)const{if(i<0||i>=n_)std::abort();}
    void range_(int l,int r)const{if(l<0||l>r||r>n_)std::abort();}
    static S valid_(S x){if(x.fail)std::abort();return x;}
    void pull_(U k){d_[k]=valid_(op(d_[2*k],d_[2*k+1]));}
    void act_(U k,const F&f){
        S x=mapping(f,d_[k]);
        if(k<base_){
            if(pending_[k])lazy_[k]=composition(f,lazy_[k]);
            else{lazy_[k]=f;pending_[k]=1;}
            if(x.fail){push_(k);pull_(k);return;}
        }else if(x.fail)std::abort();
        d_[k]=std::move(x);
    }
    void push_(U k){
        if(!pending_[k])return;
        act_(2*k,lazy_[k]);
        act_(2*k+1,lazy_[k]);
        pending_[k]=0;
    }
    void down_(U k){
        for(int h=height_;h;--h)push_(k>>h);
    }
    void up_(U k){
        while(k>1){k>>=1;pull_(k);}
    }
    template<bool rebuild> void edges_(U l,U r){
        int a=std::countr_zero(l),b=std::countr_zero(r);
        int stop=min(a,b);
        for(int i=stop+1;i<=height_;++i){
            int h=rebuild?i:height_+stop+1-i;
            U x=h>a?l>>h:0,y=h>b?(r-1)>>h:0;
            if constexpr(rebuild){
                if(x)pull_(x);
                if(y&&y!=x)pull_(y);
            }else{
                if(x)push_(x);
                if(y&&y!=x)push_(y);
            }
        }
    }
    template<bool left,class G> int search_(int p,G&g){
        S acc=e();
        if(p<0||p>n_||!g(acc))std::abort();
        int end=left?0:n_;
        if(p==end)return end;
        U k=base_+U(p)-U(left);
        down_(k);
        auto join=[&](U i){
            if constexpr(left)return op(d_[i],acc);
            else return op(acc,d_[i]);
        };
        for(;;){
            while(k>1&&(k&1u)==U(left))k>>=1;
            S next=join(k);
            if(!g(next)){
                while(k<base_){
                    push_(k);
                    k=2*k+U(left);
                    next=join(k);
                    if(g(next)){acc=std::move(next);k^=1;}
                }
                return int(k-base_)+int(left);
            }
            acc=std::move(next);
            if(std::has_single_bit(left?k:k+1))return end;
            if constexpr(left)--k;
            else ++k;
        }
    }
    void init_(int n,const S*v){
        n_=n;
        base_=std::bit_ceil(U(max(1,n)));
        height_=std::countr_zero(base_);
        d_.assign(2*base_,valid_(e()));
        lazy_.assign(base_,id());
        pending_.assign(base_,0);
        if(v){
            for(int i=0;i<n;++i){
                if(v[i].fail)std::abort();
                d_[base_+U(i)]=v[i];
            }
            for(U k=base_-1;k;--k)pull_(k);
        }
    }
public:
    segtree_beats():segtree_beats(0){}
    explicit segtree_beats(int n){init_(length_(size_t(n)),nullptr);}
    explicit segtree_beats(const vector<S>&v){init_(length_(v.size()),v.data());}
    int size()const{return n_;}
    bool empty()const{return n_==0;}
    void set(int p,S x){
        point_(p);
        U k=base_+U(p);
        down_(k);
        d_[k]=valid_(std::move(x));
        up_(k);
    }
    S get(int p){
        point_(p);
        U k=base_+U(p);
        down_(k);
        return d_[k];
    }
    S prod(int l,int r){
        range_(l,r);
        if(l==r)return e();
        U a=base_+U(l),b=base_+U(r);
        edges_<false>(a,b);
        S x=e(),y=e();
        while(a<b){
            if(a&1)x=op(x,d_[a++]);
            if(b&1)y=op(d_[--b],y);
            a>>=1;b>>=1;
        }
        return op(x,y);
    }
    S all_prod()const{return d_[1];}
    void apply(int p,F f){
        point_(p);
        U k=base_+U(p);
        down_(k);
        act_(k,f);
        up_(k);
    }
    void apply(int l,int r,F f){
        range_(l,r);
        if(l==r)return;
        U a=base_+U(l),b=base_+U(r);
        edges_<false>(a,b);
        for(U x=a,y=b;x<y;x>>=1,y>>=1){
            if(x&1)act_(x++,f);
            if(y&1)act_(--y,f);
        }
        edges_<true>(a,b);
    }
    template<class G> int max_right(int l,G g){return search_<false>(l,g);}
    template<auto g> int max_right(int l){return max_right(l,g);}
    template<class G> int min_left(int r,G g){return search_<true>(r,g);}
    template<auto g> int min_left(int r){return min_left(r,g);}
};

/*
細かい注意点
0-indexed、区間 [l,r)、0<=n<=2^30。基本テンプレートの main または solve より前に貼る。
S は bool fail=false を持つ。op は結合的、e は単位元。葉・e・op の結果は fail=false。
mapping(f,s) は集約だけで正確に更新できないときのみ fail=true を返せる。葉では必ず成功させる。
composition(f,g) は g の後に f。失敗した更新も合成する。id は恒等写像。F の等値比較は不要。
n 指定は e() を n 個並べる。長さを持つ S で 0 列を作るなら vector<S>(n,leaf(0)) を使う。
範囲外・葉での失敗は無出力で停止。値、差、積、合成中の値も型に収める。
下の例は区間 chmin。値・上限に LLONG_MIN は使えない。和による探索例は非負列に限る。
演算が定数時間のとき H=1+ceil(log2(max(1,n)))、K=その操作の伝播を含む失敗回数。
償却計算量は作用ごとに要証明。問い合わせでも伝播する。g(e()) は true、g は延長に対して単調。

使える関数一覧
using Seg=segtree_beats<S,op,e,F,mapping,composition,id>;
Seg seg;                 // 空で構築                               O(1)
Seg seg(n);              // int n 個の e() で構築                 O(n+1)
Seg seg(v);              // const vector<S>& v から構築           O(n+1)
seg.size();              // int  要素数                           O(1)
seg.empty();             // bool 空か                             O(1)
seg.set(p,x);            // void A[p] を S x に置換               O(H+K)
seg.get(p);              // S    A[p]                             O(H+K)
seg.prod(l,r);           // S    [l,r) の左からの積               O(H+K)
seg.all_prod();          // S    全体の積                         O(1)
seg.apply(p,f);          // void A[p] に F f を適用               O(H+K)
seg.apply(l,r,f);        // void [l,r) に F f を適用              O(H+K)
seg.max_right(l,g);      // int  g(prod(l,r)) を満たす最大の r    O(H+K)
seg.max_right<g>(l);     // int  同上、g をテンプレート引数で指定 O(H+K)
seg.min_left(r,g);       // int  g(prod(l,r)) を満たす最小の l    O(H+K)
seg.min_left<g>(r);      // int  同上、g をテンプレート引数で指定 O(H+K)

基本の関数
struct S{
    ll sum,mx,second;
    int cnt;
    bool fail=false;
};
using F=ll;
auto e=[](){return S{0,LLONG_MIN,LLONG_MIN,0};};
auto leaf=[](ll x){return S{x,x,LLONG_MIN,1};};
auto op=[](S a,S b){
    if(a.mx<b.mx)swap(a,b);
    a.sum+=b.sum;
    if(a.mx==b.mx){
        a.cnt+=b.cnt;
        a.second=max(a.second,b.second);
    }else a.second=max(a.second,b.mx);
    return a;
};
auto mapping=[](F cap,S s){
    if(s.mx<=cap)return s;
    if(cap<=s.second){s.fail=true;return s;}
    s.sum-=(s.mx-cap)*s.cnt;
    s.mx=cap;
    return s;
};
auto composition=[](F f,F g){return min(f,g);};
auto id=[](){return LLONG_MAX;};
using Seg=segtree_beats<S,op,e,F,mapping,composition,id>;
vector<S> v;
for(ll x:vl{8,3,8,5})v.push_back(leaf(x));
Seg seg(v);
seg.apply(0,4,6);                     // [6,3,6,5]
assert(seg.all_prod().sum==20);
seg.apply(0,4,5);                     // [5,3,5,5]
assert(seg.prod(0,3).sum==13 && seg.all_prod().cnt==3);
auto ok=[](S s){return s.sum<=8;};
assert(seg.max_right(0,ok)==2 && seg.min_left(4,ok)==3);
seg.apply(1,2LL);                     // [5,2,5,5]
seg.set(3,leaf(7));                   // [5,2,5,7]
assert(seg.get(1).mx==2 && seg.all_prod().sum==19);
*/
