class RangeToRangeGraph {
    int n_;
    Graph adjacency_;

    static int checked_size(int n){
        if(n<0||n>INT_MAX/3)std::abort();
        return n==0?0:3*n-2;
    }
    int down(int i)const{return i>=n_?i-n_:n_+i-1;}
    int up(int i)const{return i>=n_?i-n_:2*n_+i-2;}
    void check_vertex(int v)const{if(v<0||v>=n_)std::abort();}
    void check_range(int l,int r)const{if(l<0||r<l||r>n_)std::abort();}
    template<class F>
    void cover(int l,int r,F visit)const{
        for(l+=n_,r+=n_;l<r;l/=2,r/=2){
            if(l%2)visit(l++);
            if(r%2)visit(--r);
        }
    }
public:
    explicit RangeToRangeGraph(int n):n_(n),adjacency_(checked_size(n)){
        for(int child=2;child<2*n_;++child){
            adjacency_[down(child/2)].emplace_back(down(child),0);
            adjacency_[up(child)].emplace_back(up(child/2),0);
        }
    }
    int size()const{return n_;}
    const Graph& adjacency()const & {return adjacency_;}
    const Graph& adjacency()const && =delete;

    void add_edge(int from,int to,ll weight){
        check_vertex(from);check_vertex(to);
        adjacency_[from].emplace_back(to,weight);
    }
    void add_to_range(int from,int l,int r,ll weight){
        check_vertex(from);check_range(l,r);
        cover(l,r,[&](int i){adjacency_[from].emplace_back(down(i),weight);});
    }
    void add_from_range(int l,int r,int to,ll weight){
        check_range(l,r);check_vertex(to);
        cover(l,r,[&](int i){adjacency_[up(i)].emplace_back(to,weight);});
    }
    void add_range_to_range(int l,int r,int a,int b,ll weight){
        check_range(l,r);check_range(a,b);
        if(l==r||a==b)return;
        if(adjacency_.size()>=size_t(INT_MAX))std::abort();
        const int relay=adjacency_.size();
        adjacency_.emplace_back();
        cover(l,r,[&](int i){adjacency_[up(i)].emplace_back(relay,weight);});
        cover(a,b,[&](int i){adjacency_[relay].emplace_back(down(i),0);});
    }
};

/*
細かい注意点
元の頂点は0..N-1。0<=N<=INT_MAX/3、拡張後の頂点数はINT_MAX以下。区間は半開。
元の頂点間の到達可能性と経路の重みを保つ。有向辺として追加する。
空区間の追加は何もしない。重みはll。Dijkstraを使うなら全重みを非負にする。
adjacencyの参照はオブジェクトの生存中有効。追加時は隣接行・辺の参照を取り直す。

使える関数一覧
RangeToRangeGraph rg(N);                   // O(N)時間・領域で構築
rg.size();                                 // int: 元の頂点数 O(1)
rg.adjacency();                            // const Graph&: 拡張グラフ O(1)
rg.add_edge(u,v,w);                        // u -> v 償却O(1)
rg.add_to_range(u,l,r,w);                  // u -> [l,r) 償却O(log(N+2))
rg.add_from_range(l,r,v,w);                // [l,r) -> v 償却O(log(N+2))
rg.add_range_to_range(l,r,a,b,w);          // [l,r) -> [a,b) 償却O(log(N+2))

基本の関数
RangeToRangeGraph rg(5);
rg.add_to_range(0,1,3,4);
rg.add_range_to_range(1,3,3,5,2);
rg.add_from_range(3,5,2,1);
rg.add_edge(0,4,10);
auto d=dijkstra(rg.adjacency(),0);
assert(d[1]==4&&d[3]==6&&d[4]==6);
*/
