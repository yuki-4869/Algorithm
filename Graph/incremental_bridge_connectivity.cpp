class IncrementalBridgeConnectivity {
    int n_,bridges_=0,stamp_=0;
    vector<int> cc_,ecc_,parent_,seen_,left_,right_;

    static int checked_size(int n){if(n<0)std::abort();return n;}
    void check(int v)const{if(v<0||v>=n_)std::abort();}
    static int leader(vector<int>& uf,int v){
        int root=v;
        while(uf[root]>=0)root=uf[root];
        while(v!=root){
            const int next=uf[v];
            uf[v]=root;v=next;
        }
        return root;
    }
    static int unite(vector<int>& uf,int a,int b){
        a=leader(uf,a);b=leader(uf,b);
        if(a==b)return a;
        if(uf[a]>uf[b])swap(a,b);
        uf[a]+=uf[b];uf[b]=a;
        return a;
    }
    int above(int v){return parent_[v]<0?-1:leader(ecc_,parent_[v]);}
    void reroot(int v){
        int child=-1;
        while(v!=-1){
            const int next=above(v);
            parent_[v]=child;
            child=v;v=next;
        }
    }
    void contract(int u,int v){
        left_.clear();right_.clear();
        ++stamp_;
        auto advance=[&](int& at,vector<int>& route){
            if(at==-1)return -1;
            if(seen_[at]==stamp_)return at;
            seen_[at]=stamp_;
            route.push_back(at);
            at=above(at);
            return -1;
        };
        int ancestor=-1;
        while(ancestor==-1){
            ancestor=advance(u,left_);
            if(ancestor==-1)ancestor=advance(v,right_);
        }
        const int parent=parent_[ancestor];
        int root=ancestor;
        for(const auto* route:{&left_,&right_})for(int x:*route){
            if(x==ancestor)break;
            root=unite(ecc_,root,x);
            --bridges_;
        }
        parent_[root]=parent;
    }

public:
    explicit IncrementalBridgeConnectivity(int n)
        :n_(checked_size(n)),cc_(n_,-1),ecc_(n_,-1),parent_(n_,-1),seen_(n_){}
    int size()const{return n_;}
    int count_bridges()const{return bridges_;}
    bool same(int u,int v){
        check(u);check(v);
        return leader(cc_,u)==leader(cc_,v);
    }
    bool same_2edge(int u,int v){
        check(u);check(v);
        return leader(ecc_,u)==leader(ecc_,v);
    }
    void add_edge(int u,int v){
        check(u);check(v);
        u=leader(ecc_,u);v=leader(ecc_,v);
        if(u==v)return;
        int a=leader(cc_,u),b=leader(cc_,v);
        if(a==b){contract(u,v);return;}
        if(cc_[a]<cc_[b])swap(u,v);
        reroot(u);
        parent_[u]=v;
        unite(cc_,a,b);
        ++bridges_;
    }
};

/*
細かい注意点
頂点は0-indexed。初期状態は辺なしの無向グラフ。自己ループ・多重辺可。操作は辺追加のみ。
二辺連結成分は現在の全ての橋を除いた連結成分。経路圧縮するのでsame系は非const。
頂点数N、追加と照会の合計Qに対して総時間O((N log(N+2)+Q) alpha(N))、領域O(N)。

使える関数一覧
IncrementalBridgeConnectivity bc(N); // O(N)で構築
bc.size();                           // int: 頂点数 O(1)
bc.count_bridges();                  // int: 現在の橋の本数 O(1)
bc.same(u,v);                        // bool: 同じ連結成分か 償却O(alpha(N))
bc.same_2edge(u,v);                  // bool: 同じ二辺連結成分か 償却O(alpha(N))
bc.add_edge(u,v);                    // 無向辺を1本追加、総計算量は上記

基本の関数
IncrementalBridgeConnectivity bc(4);
bc.add_edge(0,1);
bc.add_edge(1,2);
assert(bc.count_bridges()==2&&!bc.same_2edge(0,2));
bc.add_edge(0,2);
assert(bc.count_bridges()==0&&bc.same_2edge(0,2)&&!bc.same(0,3));
*/
