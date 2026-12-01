template<class T=ll>
class DynamicSubtreeAddSum {
    struct Node {
        T value{},sum{},lazy{};
        uint64_t priority=0;
        int left=0,right=0,parent=0,tokens=1,vertices=0;
        bool vertex=false,dirty=false;
    };
    vector<Node> nodes{Node{}};
    vector<int> free_nodes;
    std::map<pair<int,int>,pair<int,int>> arcs;
    std::mt19937_64 random_engine{std::random_device{}()};
    int n;

    int tokens(int x)const{return x?nodes[x].tokens:0;}
    void check(int v)const{if(v<0||v>=n)std::abort();}
    int make_node(bool vertex,const T& value){
        int x;
        if(free_nodes.empty()){
            x=nodes.size();
            nodes.emplace_back();
        }else{
            x=free_nodes.back();free_nodes.pop_back();
            nodes[x]=Node{};
        }
        nodes[x].priority=random_engine();
        nodes[x].vertex=vertex;
        nodes[x].vertices=vertex;
        nodes[x].value=nodes[x].sum=value;
        return x;
    }
    void pull(int x){
        auto& a=nodes[x];
        a.tokens=1+tokens(a.left)+tokens(a.right);
        a.vertices=int(a.vertex)+nodes[a.left].vertices+nodes[a.right].vertices;
        a.sum=a.value+nodes[a.left].sum+nodes[a.right].sum;
    }
    void add(int x,const T& increment){
        if(!x||!nodes[x].vertices)return;
        auto& a=nodes[x];
        if(a.vertex)a.value+=increment;
        a.sum+=increment*T(a.vertices);
        a.lazy+=increment;
        a.dirty=true;
    }
    void push(int x){
        auto& a=nodes[x];
        if(!a.dirty)return;
        add(a.left,a.lazy);
        add(a.right,a.lazy);
        a.lazy=T{};
        a.dirty=false;
    }
    void set_parent(int x,int p){if(x)nodes[x].parent=p;}
    pair<int,int> split(int x,int k){
        if(!x)return {0,0};
        push(x);
        const int left=tokens(nodes[x].left);
        if(k<=left){
            auto [a,b]=split(nodes[x].left,k);
            nodes[x].left=b;
            set_parent(b,x);
            set_parent(x,0);
            pull(x);
            return {a,x};
        }
        auto [a,b]=split(nodes[x].right,k-left-1);
        nodes[x].right=a;
        set_parent(a,x);
        set_parent(x,0);
        pull(x);
        return {x,b};
    }
    int meld(int a,int b){
        if(!a||!b){set_parent(a+b,0);return a+b;}
        if(nodes[a].priority>nodes[b].priority){
            push(a);
            nodes[a].right=meld(nodes[a].right,b);
            set_parent(nodes[a].right,a);
            set_parent(a,0);
            pull(a);
            return a;
        }
        push(b);
        nodes[b].left=meld(a,nodes[b].left);
        set_parent(nodes[b].left,b);
        set_parent(b,0);
        pull(b);
        return b;
    }
    int root(int x)const{
        while(nodes[x].parent)x=nodes[x].parent;
        return x;
    }
    int rank(int x)const{
        int result=tokens(nodes[x].left);
        for(int p=nodes[x].parent;p;x=p,p=nodes[p].parent)
            if(nodes[p].right==x)result+=1+tokens(nodes[p].left);
        return result;
    }
    int rotate(int x){
        auto [a,b]=split(root(x),rank(x));
        return meld(b,a);
    }
    pair<int,int> arc_pair(int from,int to)const{
        auto it=arcs.find({min(from,to),max(from,to)});
        if(it==arcs.end())return {0,0};
        auto [a,b]=it->second;
        if(from>to)std::swap(a,b);
        return {a,b};
    }
    tuple<int,int,int> subtree(int v,int p){
        check(v);
        if(p==-1)return {0,root(v+1),0};
        check(p);
        auto [out,in]=arc_pair(p,v);
        if(!out)std::abort();
        int tour=rotate(out);
        auto [ab,c]=split(tour,rank(in));
        auto [a,b]=split(ab,1);
        return {a,b,c};
    }
public:
    explicit DynamicSubtreeAddSum(int n):DynamicSubtreeAddSum(vector<T>(n>=0?n:0)){
        if(n<0)std::abort();
    }
    explicit DynamicSubtreeAddSum(const vector<T>& values):n(values.size()){
        if(values.size()>size_t(INT_MAX/3))std::abort();
        nodes.reserve(size_t(n)*3+1);
        for(const auto& value:values)make_node(true,value);
    }
    template<class Entry>
        requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
    DynamicSubtreeAddSum(const vector<vector<Entry>>& g,const vector<T>& values)
        :DynamicSubtreeAddSum(values){
        if(g.size()!=values.size())std::abort();
        for(int u=0;u<n;++u)for(const auto& entry:g[u]){
            ll v;
            if constexpr(std::same_as<Entry,ll>)v=entry;
            else v=entry.first;
            if(v<0||v>=n||v==u)std::abort();
            if(u<v&&!link(u,v))std::abort();
        }
    }
    template<class Entry>
        requires (std::same_as<Entry,ll>||std::same_as<Entry,pll>)
    explicit DynamicSubtreeAddSum(const vector<vector<Entry>>& g)
        :DynamicSubtreeAddSum(g,vector<T>(g.size())){}
    int size()const{return n;}
    bool same(int u,int v)const{
        check(u);check(v);
        return root(u+1)==root(v+1);
    }
    int component_size(int v)const{
        check(v);
        return nodes[root(v+1)].vertices;
    }
    bool link(int u,int v){
        if(same(u,v))return false;
        if(u>v)std::swap(u,v);
        int a=rotate(u+1),b=rotate(v+1);
        int out=make_node(false,T{}),in=make_node(false,T{});
        arcs.emplace(pair{u,v},pair{out,in});
        meld(meld(meld(a,out),b),in);
        return true;
    }
    bool cut(int u,int v){
        check(u);check(v);
        auto [out,in]=arc_pair(u,v);
        if(!out)return false;
        int tour=rotate(out);
        auto [discarded,rest]=split(tour,1);
        auto [a,with_in]=split(rest,rank(in));
        split(with_in,1);
        free_nodes.push_back(out);
        free_nodes.push_back(in);
        arcs.erase({min(u,v),max(u,v)});
        return true;
    }
    T get(int v){
        check(v);
        int x=v+1;
        auto [a,bc]=split(root(x),rank(x));
        auto [b,c]=split(bc,1);
        T value=nodes[b].value;
        meld(meld(a,b),c);
        return value;
    }
    void set(int v,const T& value){
        check(v);
        int x=v+1;
        auto [a,bc]=split(root(x),rank(x));
        auto [b,c]=split(bc,1);
        nodes[b].value=value;
        pull(b);
        meld(meld(a,b),c);
    }
    void add_subtree(int v,int p,const T& increment){
        auto [a,b,c]=subtree(v,p);
        add(b,increment);
        meld(meld(a,b),c);
    }
    T subtree_sum(int v,int p=-1){
        auto [a,b,c]=subtree(v,p);
        T result=nodes[b].sum;
        meld(meld(a,b),c);
        return result;
    }
};

/*
細かい注意点
頂点0始まり。頂点値付き無向森のEuler Tour Tree。隣接リストは両方向に辺を登録する。
Graphの辺重みは使わない。pはvの隣、p=-1はvの連結成分全体を指定する。
Tは加算・整数との乗算ができる型。既定はll。頂点値・遅延加算・成分和のオーバーフローに注意。
構築以外の時間は乱択Treapによる期待計算量。領域O(N)。

使える関数一覧
DynamicSubtreeAddSum<T> tree(N);         // 初期値0、孤立頂点N個 O(N)
DynamicSubtreeAddSum<T> tree(values);    // 初期値vector<T>、辺なし O(N)
DynamicSubtreeAddSum<T> tree(g);         // graph/Graphの森、初期値0 期待O(N log(N+2))
DynamicSubtreeAddSum<T> tree(g,values);  // graph/Graphの森と頂点値 期待O(N log(N+2))
tree.size();                            // int: 全頂点数 O(1)
tree.same(u,v);                         // bool: 連結か
tree.component_size(v);                 // int: vの連結成分の頂点数
tree.link(u,v);                         // bool: 異なる連結成分を結合できたか
tree.cut(u,v);                          // bool: 存在する辺を除去できたか
tree.get(v);                            // T: vの頂点値
tree.set(v,x);                          // void: vの頂点値をxに変更
tree.add_subtree(v,p,x);                 // void: pを親としたvの部分木に一様加算
tree.subtree_sum(v,p=-1);                // T: pを親としたvの部分木の総和
size以外の各操作は期待O(log(N+2))。

基本の関数
graph g={{1},{0,2},{1}};
DynamicSubtreeAddSum<> tree(g,vl{1,2,3});
tree.add_subtree(1,0,10);
assert(tree.subtree_sum(1,0)==25);
bool cut_ok=tree.cut(1,2),link_ok=tree.link(0,2);
assert(cut_ok&&link_ok&&tree.subtree_sum(0)==26);
*/
