struct SegBeats{
    static constexpr ll INF=(1LL<<60);

    struct Node{
        ll sum=0,mx1=-INF,mx2=-INF,mn1=INF,mn2=INF,add=0,setv=0;
        int mxc=0,mnc=0,len=0,mxid=INT_MAX,mnid=INT_MAX,lidx=INT_MAX;
        bool has_set=false,dirty=false;
    };

    int n=0;
    vector<Node> st;

    SegBeats()=default;
    SegBeats(int n):SegBeats(vector<ll>(n)){}
    SegBeats(const vector<ll>&a){init(a);}

private:
    static Node leaf(ll x,int i){
        Node t;
        t.sum=t.mx1=t.mn1=x;
        t.mxc=t.mnc=t.len=1;
        t.mxid=t.mnid=t.lidx=i;
        return t;
    }

    static void combine(Node&t,const Node&a,const Node&b){
        t.len=a.len+b.len;
        t.lidx=a.lidx;
        t.sum=a.sum+b.sum;

        if(a.mx1>b.mx1) t.mx1=a.mx1,t.mxc=a.mxc,t.mxid=a.mxid,t.mx2=std::max(a.mx2,b.mx1);
        else if(a.mx1<b.mx1) t.mx1=b.mx1,t.mxc=b.mxc,t.mxid=b.mxid,t.mx2=std::max(a.mx1,b.mx2);
        else t.mx1=a.mx1,t.mxc=a.mxc+b.mxc,t.mxid=a.mxid,t.mx2=std::max(a.mx2,b.mx2);

        if(a.mn1<b.mn1) t.mn1=a.mn1,t.mnc=a.mnc,t.mnid=a.mnid,t.mn2=std::min(a.mn2,b.mn1);
        else if(a.mn1>b.mn1) t.mn1=b.mn1,t.mnc=b.mnc,t.mnid=b.mnid,t.mn2=std::min(a.mn1,b.mn2);
        else t.mn1=a.mn1,t.mnc=a.mnc+b.mnc,t.mnid=a.mnid,t.mn2=std::min(a.mn2,b.mn2);
    }

    static Node merge(const Node&a,const Node&b){
        Node t;
        combine(t,a,b);
        return t;
    }

    void build(int p,int l,int r,const vector<ll>&a){
        if(r-l==1){st[p]=leaf(a[l],l);return;}
        int m=(l+r)/2;
        build(p*2,l,m,a);build(p*2+1,m,r,a);pull(p);
    }

    void pull(int p){combine(st[p],st[p*2],st[p*2+1]);}

    void tag_set(int p,ll x){
        auto&t=st[p];
        t.sum=x*t.len;
        t.mx1=t.mn1=x;t.mx2=-INF;t.mn2=INF;
        t.mxc=t.mnc=t.len;t.mxid=t.mnid=t.lidx;
        t.add=0;t.setv=x;t.has_set=t.dirty=true;
    }

    void tag_add(int p,ll x){
        auto&t=st[p];
        t.dirty=true;
        t.sum+=x*t.len;t.mx1+=x;t.mn1+=x;
        if(t.mx2!=-INF)t.mx2+=x;
        if(t.mn2!=INF)t.mn2+=x;
        if(t.has_set)t.setv+=x;
        else t.add+=x;
    }

    void tag_chmin(int p,ll x){
        auto&t=st[p];
        if(t.mx1<=x)return;

        ll old=t.mx1;
        t.dirty=true;
        t.sum+=(x-old)*t.mxc;

        if(t.mn1==old)t.mn1=x,t.mnid=t.lidx;
        else if(t.mn2==old)t.mn2=x;

        t.mx1=x;
        if(t.mn1==t.mx1)t.mxid=t.mnid=t.lidx;
        if(t.has_set)t.setv=x;
    }

    void tag_chmax(int p,ll x){
        auto&t=st[p];
        if(t.mn1>=x)return;

        ll old=t.mn1;
        t.dirty=true;
        t.sum+=(x-old)*t.mnc;

        if(t.mx1==old)t.mx1=x,t.mxid=t.lidx;
        else if(t.mx2==old)t.mx2=x;

        t.mn1=x;
        if(t.mn1==t.mx1)t.mxid=t.mnid=t.lidx;
        if(t.has_set)t.setv=x;
    }

    void push(int p){
        if(!st[p].dirty)return;
        st[p].dirty=false;
        if(st[p].has_set){
            tag_set(p*2,st[p].setv);
            tag_set(p*2+1,st[p].setv);
            st[p].has_set=false;
            return;
        }

        if(st[p].add){
            ll x=st[p].add;
            tag_add(p*2,x);
            tag_add(p*2+1,x);
            st[p].add=0;
        }

        if(st[p*2].mx1>st[p].mx1)tag_chmin(p*2,st[p].mx1);
        if(st[p*2+1].mx1>st[p].mx1)tag_chmin(p*2+1,st[p].mx1);
        if(st[p*2].mn1<st[p].mn1)tag_chmax(p*2,st[p].mn1);
        if(st[p*2+1].mn1<st[p].mn1)tag_chmax(p*2+1,st[p].mn1);
    }

    void chmin_(int p,int l,int r,int ql,int qr,ll x){
        if(st[p].mx1<=x)return;
        if(ql<=l&&r<=qr){
            if(st[p].mn1>=x){tag_set(p,x);return;}
            if(st[p].mx2<x){tag_chmin(p,x);return;}
        }

        push(p);
        int m=(l+r)/2;

        if(ql<m)chmin_(p*2,l,m,ql,qr,x);
        if(m<qr)chmin_(p*2+1,m,r,ql,qr,x);
        pull(p);
    }

    void chmax_(int p,int l,int r,int ql,int qr,ll x){
        if(st[p].mn1>=x)return;
        if(ql<=l&&r<=qr){
            if(st[p].mx1<=x){tag_set(p,x);return;}
            if(st[p].mn2>x){tag_chmax(p,x);return;}
        }

        push(p);
        int m=(l+r)/2;

        if(ql<m)chmax_(p*2,l,m,ql,qr,x);
        if(m<qr)chmax_(p*2+1,m,r,ql,qr,x);
        pull(p);
    }

    void clamp_(int p,int l,int r,int ql,int qr,ll lo,ll hi){
        auto&t=st[p];
        if(t.mn1>=lo&&t.mx1<=hi)return;
        if(ql<=l&&r<=qr){
            if(t.mx1<=lo){tag_set(p,lo);return;}
            if(t.mn1>=hi){tag_set(p,hi);return;}
            if(t.mn2>lo&&t.mx2<hi){
                if(t.mn1<lo)tag_chmax(p,lo);
                if(t.mx1>hi)tag_chmin(p,hi);
                return;
            }
        }
        push(p);
        int m=(l+r)/2;
        if(ql<m)clamp_(p*2,l,m,ql,qr,lo,hi);
        if(m<qr)clamp_(p*2+1,m,r,ql,qr,lo,hi);
        pull(p);
    }

    void add_(int p,int l,int r,int ql,int qr,ll x){
        if(ql<=l&&r<=qr){tag_add(p,x);return;}

        push(p);
        int m=(l+r)/2;

        if(ql<m)add_(p*2,l,m,ql,qr,x);
        if(m<qr)add_(p*2+1,m,r,ql,qr,x);
        pull(p);
    }

    void assign_(int p,int l,int r,int ql,int qr,ll x){
        if(ql<=l&&r<=qr){tag_set(p,x);return;}

        push(p);
        int m=(l+r)/2;

        if(ql<m)assign_(p*2,l,m,ql,qr,x);
        if(m<qr)assign_(p*2+1,m,r,ql,qr,x);
        pull(p);
    }

    Node prod_(int p,int l,int r,int ql,int qr){
        if(ql<=l&&r<=qr)return st[p];

        push(p);
        int m=(l+r)/2;

        if(qr<=m)return prod_(p*2,l,m,ql,qr);
        if(m<=ql)return prod_(p*2+1,m,r,ql,qr);
        return merge(
            prod_(p*2,l,m,ql,qr),
            prod_(p*2+1,m,r,ql,qr)
        );
    }

    template<ll Node::*field>
    ll query_(int p,int l,int r,int ql,int qr){
        if(ql<=l&&r<=qr)return st[p].*field;
        push(p);
        int m=(l+r)/2;
        if(qr<=m)return query_<field>(p*2,l,m,ql,qr);
        if(m<=ql)return query_<field>(p*2+1,m,r,ql,qr);
        ll a=query_<field>(p*2,l,m,ql,qr),b=query_<field>(p*2+1,m,r,ql,qr);
        if constexpr(field==&Node::sum)return a+b;
        else if constexpr(field==&Node::mn1)return std::min(a,b);
        else return std::max(a,b);
    }

    int first_ge_(int p,int l,int r,int ql,int qr,ll x){
        if(qr<=l||r<=ql||st[p].mx1<x)return -1;
        if(r-l==1)return l;

        push(p);
        int m=(l+r)/2,z=first_ge_(p*2,l,m,ql,qr,x);

        return z!=-1?z:first_ge_(p*2+1,m,r,ql,qr,x);
    }

    int last_ge_(int p,int l,int r,int ql,int qr,ll x){
        if(qr<=l||r<=ql||st[p].mx1<x)return -1;
        if(r-l==1)return l;

        push(p);
        int m=(l+r)/2,z=last_ge_(p*2+1,m,r,ql,qr,x);

        return z!=-1?z:last_ge_(p*2,l,m,ql,qr,x);
    }

    int first_le_(int p,int l,int r,int ql,int qr,ll x){
        if(qr<=l||r<=ql||st[p].mn1>x)return -1;
        if(r-l==1)return l;

        push(p);
        int m=(l+r)/2,z=first_le_(p*2,l,m,ql,qr,x);

        return z!=-1?z:first_le_(p*2+1,m,r,ql,qr,x);
    }

    int last_le_(int p,int l,int r,int ql,int qr,ll x){
        if(qr<=l||r<=ql||st[p].mn1>x)return -1;
        if(r-l==1)return l;

        push(p);
        int m=(l+r)/2,z=last_le_(p*2+1,m,r,ql,qr,x);

        return z!=-1?z:last_le_(p*2,l,m,ql,qr,x);
    }

public:
    void init(const vector<ll>&a){
        n=a.size();
        int base=1;
        while(base<n)base*=2;
        st.assign(2*base,{});
        if(n)build(1,0,n,a);
    }

    int size()const{return n;}
    bool empty()const{return !n;}

    void chmin(int l,int r,ll x){if(l<r)chmin_(1,0,n,l,r,x);}
    void chmax(int l,int r,ll x){if(l<r)chmax_(1,0,n,l,r,x);}
    void add(int l,int r,ll x){if(l<r)add_(1,0,n,l,r,x);}
    void assign(int l,int r,ll x){if(l<r)assign_(1,0,n,l,r,x);}
    void clamp(int l,int r,ll lo,ll hi){
        if(lo>hi)std::abort();
        if(l>=r)return;
        if(lo==hi)assign(l,r,lo);
        else clamp_(1,0,n,l,r,lo,hi);
    }
    void set(int i,ll x){assign(i,i+1,x);}

    Node prod(int l,int r){return l<r?prod_(1,0,n,l,r):Node{};}
    Node all_prod()const{return n?st[1]:Node{};}

    ll get(int i){return sum(i,i+1);}
    ll sum(int l,int r){return l<r?query_<&Node::sum>(1,0,n,l,r):0;}
    ll min(int l,int r){return l<r?query_<&Node::mn1>(1,0,n,l,r):INF;}
    ll max(int l,int r){return l<r?query_<&Node::mx1>(1,0,n,l,r):-INF;}
    ll second_min(int l,int r){return prod(l,r).mn2;}
    ll second_max(int l,int r){return prod(l,r).mx2;}
    int count_min(int l,int r){return prod(l,r).mnc;}
    int count_max(int l,int r){return prod(l,r).mxc;}

    pair<ll,int> argmin(int l,int r){
        auto t=prod(l,r);
        return {t.mn1,t.mnid};
    }

    pair<ll,int> argmax(int l,int r){
        auto t=prod(l,r);
        return {t.mx1,t.mxid};
    }

    int first_ge(int l,int r,ll x){return first_ge_(1,0,n,l,r,x);}
    int last_ge(int l,int r,ll x){return last_ge_(1,0,n,l,r,x);}
    int first_le(int l,int r,ll x){return first_le_(1,0,n,l,r,x);}
    int last_le(int l,int r,ll x){return last_le_(1,0,n,l,r,x);}

    ll all_sum()const{return n?st[1].sum:0;}
    ll all_min()const{return n?st[1].mn1:INF;}
    ll all_max()const{return n?st[1].mx1:-INF;}
};

/*
細かい注意点
0-indexed、区間は [l,r)。0<=l<=r<=n、0<=i<n、clamp は lo<=hi。
値と更新に使う上下限は -INF より大きく INF より小さいこと。INF=1LL<<60。
区間和、遅延加算、値の差と個数の積など、中間演算も long long に収める。
prod の集約情報は sum,len,lidx,mn1,mn2,mnc,mnid,mx1,mx2,mxc,mxid。
第2値は異なる値の第2位。極値の位置は同値なら最左。空区間の和と個数は0、
最小値と第2最小値はINF、最大値と第2最大値は-INF、位置はINT_MAX。
add,setv,has_set,dirty は内部の遅延情報。Node の構造化束縛ではフィールド追加に注意。
chmin/chmax/clamp は操作列についての償却計算量。領域は O(n)。

使える関数一覧
SegBeats seg;                       // 空の木                                 O(1)
SegBeats seg(n);                    // int n>=0 個の 0                         O(n)
SegBeats seg(a);                    // const vector<ll>& a から構築            O(n)
seg.init(a);                        // void         a から再構築               O(n)
seg.size();                         // int          要素数                     O(1)
seg.empty();                        // bool         空かどうか                 O(1)
seg.chmin(l,r,x);                   // void         各値を min(A[i],x) に更新  償却 O(log^2 n)
seg.chmax(l,r,x);                   // void         各値を max(A[i],x) に更新  償却 O(log^2 n)
seg.clamp(l,r,lo,hi);               // void         各値を [lo,hi] に丸める    償却 O(log^2 n)
seg.add(l,r,x);                     // void         区間加算                   O(log n)
seg.assign(l,r,x);                  // void         区間代入                   O(log n)
seg.set(i,x);                       // void         A[i] に x を代入           O(log n)
seg.get(i);                         // ll           A[i]                       O(log n)
seg.prod(l,r);                      // Node         区間の集約情報             O(log n)
seg.sum(l,r);                       // ll           区間和                     O(log n)
seg.min(l,r);                       // ll           最小値                     O(log n)
seg.max(l,r);                       // ll           最大値                     O(log n)
seg.second_min(l,r);                // ll           第2最小値、なければ INF    O(log n)
seg.second_max(l,r);                // ll           第2最大値、なければ -INF   O(log n)
seg.count_min(l,r);                 // int          最小値の個数               O(log n)
seg.count_max(l,r);                 // int          最大値の個数               O(log n)
seg.argmin(l,r);                    // pair<ll,int> {最小値,最左位置}          O(log n)
seg.argmax(l,r);                    // pair<ll,int> {最大値,最左位置}          O(log n)
seg.first_ge(l,r,x);                // int          A[i]>=x の最左、なければ-1 O(log n)
seg.last_ge(l,r,x);                 // int          A[i]>=x の最右、なければ-1 O(log n)
seg.first_le(l,r,x);                // int          A[i]<=x の最左、なければ-1 O(log n)
seg.last_le(l,r,x);                 // int          A[i]<=x の最右、なければ-1 O(log n)
seg.all_prod();                     // Node         全体の集約情報             O(1)
seg.all_sum();                      // ll           全体の和                   O(1)
seg.all_min();                      // ll           全体の最小値               O(1)
seg.all_max();                      // ll           全体の最大値               O(1)

基本の関数
SegBeats seg(vl{1,5,3});
seg.chmin(0,3,4);                   // {1,4,3}
seg.add(0,2,2);                     // {3,6,3}
seg.clamp(0,3,4,5);                 // {4,5,4}
auto result=seg.prod(0,3);          // result.mn1==4, result.mnc==2
auto sum=seg.sum(0,3);              // 13
auto pos=seg.first_ge(0,3,5);       // 1
*/
