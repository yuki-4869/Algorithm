class TreeMo {
    vector<int> first_,walk_;
    vl weight_;
    vector<pair<int,int>> queries_;

    void check(ll v)const{
        if(v<0||v>=ll(first_.size()))std::abort();
    }
    ll weight(int a,int b)const{
        return weight_[first_[a]<first_[b]?b:a];
    }
    template<bool Edges,class AL,class AR,class RL,class RR,class Output>
    void execute(AL& add_left,AR& add_right,RL& remove_left,RR& remove_right,Output& output)const{
        if(queries_.empty())return;
        const int block=max(1,int(double(walk_.size())/sqrt(double(size()))));
        vector<pair<uint64_t,int>> order;
        order.reserve(size());
        for(int id=0;id<size();++id){
            auto [l,r]=queries_[id];
            uint64_t b=l/block;
            uint32_t end=r;
            order.emplace_back((b<<32)|(b&1?~end:end),id);
        }
        sort(order.begin(),order.end());
        int l=0,r=0;
        deque<int> path={walk_[0]};
        if constexpr(!Edges)add_right(path.back());
        auto move_left=[&](int y){
            int x=path.front();
            if(path.size()>1&&path[1]==y){
                if constexpr(Edges)remove_left(x,y,weight(x,y));
                else remove_left(x);
                path.pop_front();
            }else{
                if constexpr(Edges)add_left(y,x,weight(y,x));
                else add_left(y);
                path.push_front(y);
            }
        };
        auto pop_right=[&](){
            int y=path.back();
            path.pop_back();
            if constexpr(Edges)remove_right(path.back(),y,weight(path.back(),y));
            else remove_right(y);
        };
        auto move_right=[&](int y){
            if(path.size()>1&&path[path.size()-2]==y)pop_right();
            else{
                if constexpr(Edges)add_right(path.back(),y,weight(path.back(),y));
                else add_right(y);
                path.push_back(y);
            }
        };
        for(auto [key,id]:order){
            auto [a,b]=queries_[id];
            while(l<a)move_left(walk_[++l]);
            while(l>a)move_left(walk_[--l]);
            while(r<b)move_right(walk_[++r]);
            while(r>b)move_right(walk_[--r]);
            output(id);
        }
        while(path.size()>1)pop_right();
        if constexpr(!Edges)remove_right(path.back());
    }

public:
    template<class Edge> requires (same_as<Edge,ll>||same_as<Edge,pll>)
    explicit TreeMo(const vector<vector<Edge>>& g,ll root=0){
        if(g.empty()||g.size()>size_t(INT_MAX)/2+1)std::abort();
        first_.assign(g.size(),-1);
        check(root);
        weight_.resize(g.size());
        walk_.reserve(2*g.size()-1);
        struct Frame { int v,parent; size_t next; bool back; };
        vector<Frame> stack={{int(root),-1,0,false}};
        first_[root]=0;
        walk_.push_back(int(root));
        while(!stack.empty()){
            auto& f=stack.back();
            if(f.next==g[f.v].size()){
                if(f.parent!=-1){
                    if(!f.back)std::abort();
                    walk_.push_back(f.parent);
                }
                stack.pop_back();
                continue;
            }
            const auto& e=g[f.v][f.next++];
            ll to,w=1;
            if constexpr(same_as<Edge,ll>)to=e;
            else tie(to,w)=e;
            check(to);
            if(to==f.parent){
                if(f.back||w!=weight_[f.v])std::abort();
                f.back=true;
                continue;
            }
            if(first_[to]!=-1)std::abort();
            first_[to]=int(walk_.size());
            weight_[to]=w;
            walk_.push_back(int(to));
            stack.push_back({int(to),f.v,0,false});
        }
        if(walk_.size()!=2*g.size()-1)std::abort();
    }
    int add_query(ll u,ll v){
        check(u);check(v);
        if(size()==INT_MAX)std::abort();
        queries_.emplace_back(first_[u],first_[v]);
        return size()-1;
    }
    int size()const{return int(queries_.size());}
    void clear(){queries_.clear();}
    template<class Add,class Remove,class Output>
    void run(Add&& add,Remove&& remove,Output&& output)const{
        execute<false>(add,add,remove,remove,output);
    }
    template<class AL,class AR,class RL,class RR,class Output>
    void run(AL&& al,AR&& ar,RL&& rl,RR&& rr,Output&& output)const{
        execute<false>(al,ar,rl,rr,output);
    }
    template<class Add,class Remove,class Output>
    void run_edges(Add&& add,Remove&& remove,Output&& output)const{
        execute<true>(add,add,remove,remove,output);
    }
    template<class AL,class AR,class RL,class RR,class Output>
    void run_edges(AL&& al,AR&& ar,RL&& rl,RR&& rr,Output&& output)const{
        execute<true>(al,ar,rl,rr,output);
    }
};

/*
細かい注意点
0-indexedの静的な無向木。1<=N<=2^30、登録数Q<=INT_MAX。各辺を両方向に1回ずつ同じ重みで入れる。
graphは重み1、Graphは{行き先,重み}。重みに辺IDを入れてもよい。別のMoやLCAは不要。
左端が始点u、右端が終点v。頂点は両端を含み、u==vなら頂点1個・辺0本。辺はuからvへの向きで渡す。
実行前の集計は空にする。追加と削除は逆の操作とし、終了時には空に戻る。実行中はクエリを変更しない。
各コールバックO(1)なら実行時間をT=O(N sqrt(Q)+Q log(Q+1))とする。追加領域O(N+Q)。Q=0ではO(1)。

使える関数一覧
TreeMo mo(g,root=0);            // graph/Graphから構築 O(N)
mo.add_query(u,v);              // int: uからvへのパスを登録し、登録順のIDを返す ならしO(1)
mo.size();                      // int: 登録数 O(1)
mo.clear();                     // void: クエリを全削除しIDを0に戻す O(Q)
mo.run(add,remove,output);      // void: 頂点をadd(v),remove(v)で集計 T
mo.run(al,ar,rl,rr,output);     // void: 頂点の左追加・右追加・左削除・右削除を分けて集計 T
mo.run_edges(add,remove,output);// void: 辺をadd(from,to,w),remove(from,to,w)で集計 T
mo.run_edges(al,ar,rl,rr,output);// void: 辺の左右の操作を分けて集計 T
output(id);                     // void: IDのパスが揃ったときに1回、答えを保存する利用者定義の処理

基本の関数
graph g={{1},{0,2,3},{1},{1}};
TreeMo mo(g);
mo.add_query(2,3);
mo.add_query(1,1);
vl color={0,1,0,1},freq(2),ans(mo.size());
ll kinds=0;
mo.run([&](int v){if(++freq[color[v]]==1)++kinds;},
       [&](int v){if(--freq[color[v]]==0)--kinds;},
       [&](int id){ans[id]=kinds;});
assert((ans==vl{2,1}));
*/
