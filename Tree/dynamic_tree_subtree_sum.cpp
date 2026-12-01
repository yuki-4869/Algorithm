template<class T=ll>
class DynamicTreeSubtreeSum {
    struct Node {
        array<int,2> child{-1,-1};
        int parent=-1;
        bool reverse=false;
        T value{},extra{},total{};
    };
    vector<Node> tree_;
    vector<int> ancestors_;

    static int length(size_t n){if(n>size_t(INT_MAX))std::abort();return static_cast<int>(n);}
    void check(int v)const{if(v<0||static_cast<size_t>(v)>=tree_.size())std::abort();}
    bool aux_root(int v)const{
        const int p=tree_[v].parent;
        return p<0||(tree_[p].child[0]!=v&&tree_[p].child[1]!=v);
    }
    T total(int v)const{return v<0?T{}:tree_[v].total;}
    void pull(int v){
        auto& node=tree_[v];
        node.total=node.value+node.extra+total(node.child[0])+total(node.child[1]);
    }
    void flip(int v){
        if(v<0)return;
        swap(tree_[v].child[0],tree_[v].child[1]);
        tree_[v].reverse=!tree_[v].reverse;
    }
    void push(int v){
        if(!tree_[v].reverse)return;
        flip(tree_[v].child[0]);flip(tree_[v].child[1]);tree_[v].reverse=false;
    }
    void rotate(int v){
        const int p=tree_[v].parent,g=tree_[p].parent;
        const bool right=tree_[p].child[1]==v;
        if(!aux_root(p))tree_[g].child[tree_[g].child[1]==p]=v;
        tree_[v].parent=g;
        const int middle=tree_[v].child[!right];
        tree_[p].child[right]=middle;
        if(middle>=0)tree_[middle].parent=p;
        tree_[v].child[!right]=p;tree_[p].parent=v;
        pull(p);pull(v);
    }
    void splay(int v){
        ancestors_.clear();ancestors_.push_back(v);
        while(!aux_root(ancestors_.back()))ancestors_.push_back(tree_[ancestors_.back()].parent);
        for(auto it=ancestors_.rbegin();it!=ancestors_.rend();++it)push(*it);
        while(!aux_root(v)){
            const int p=tree_[v].parent,g=tree_[p].parent;
            if(!aux_root(p)){
                const bool zigzag=(tree_[g].child[1]==p)!=(tree_[p].child[1]==v);
                rotate(zigzag?v:p);
            }
            rotate(v);
        }
    }
    void access(int v){
        int last=-1;
        for(int i=v;i>=0;i=tree_[i].parent){
            splay(i);
            auto& node=tree_[i];
            node.extra+=total(node.child[1])-total(last);
            node.child[1]=last;
            if(last>=0)tree_[last].parent=i;
            pull(i);last=i;
        }
        splay(v);
    }
    void make_root(int v){access(v);flip(v);}
    bool expose(int u,int v){
        make_root(u);access(v);
        return u==v||tree_[u].parent>=0;
    }
public:
    explicit DynamicTreeSubtreeSum(int n):tree_(n<0?0:n){if(n<0)std::abort();}
    explicit DynamicTreeSubtreeSum(const vector<T>& values):DynamicTreeSubtreeSum(length(values.size())){
        for(int v=0;v<size();++v)tree_[v].value=tree_[v].total=values[v];
    }
    template<class Entry>
        requires (std::same_as<Entry,ll>||std::same_as<Entry,pair<ll,ll>>)
    explicit DynamicTreeSubtreeSum(const vector<vector<Entry>>& g,const vector<T>& values={})
        :DynamicTreeSubtreeSum(length(g.size())){
        if(!values.empty()&&values.size()!=g.size())std::abort();
        for(size_t v=0;v<values.size();++v)tree_[v].value=tree_[v].total=values[v];
        for(int u=0;u<size();++u)for(const auto& entry:g[u]){
            ll v;
            if constexpr(std::same_as<Entry,ll>)v=entry;
            else v=entry.first;
            if(v<0||v>=size()||u==v)std::abort();
            if(u<v&&!link(u,static_cast<int>(v)))std::abort();
        }
    }
    int size()const{return static_cast<int>(tree_.size());}
    bool same(int u,int v){check(u);check(v);return expose(u,v);}
    bool link(int u,int v){
        check(u);check(v);
        if(expose(u,v))return false;
        tree_[u].parent=v;
        tree_[v].extra+=tree_[u].total;pull(v);
        return true;
    }
    bool cut(int u,int v){
        check(u);check(v);
        if(!expose(u,v)||tree_[v].child[0]!=u||tree_[u].child[1]>=0)return false;
        tree_[v].child[0]=-1;tree_[u].parent=-1;pull(v);
        return true;
    }
    void set(int v,const T& x){check(v);access(v);tree_[v].value=x;pull(v);}
    void add(int v,const T& x){check(v);access(v);tree_[v].value+=x;pull(v);}
    T get(int v)const{check(v);return tree_[v].value;}
    optional<T> subtree_sum(int root,int v){
        check(root);check(v);
        if(!expose(root,v))return nullopt;
        return tree_[v].value+tree_[v].extra;
    }
    T component_sum(int v){return *subtree_sum(v,v);}
};

/*
細かい注意点
0始まりの無向の森。隣接リストは両方向に登録し、Graphの辺重みは使わない。
valuesは各頂点の値。省略または空なら全頂点0。Tは零と可換な加減算を持つ。
返り値・中間の集計はTに収まること。linkの閉路・cutの存在しない辺はfalse。
subtree_sum(root,v)はrootを根にしたときのv自身を含む部分木和。非連結ならnullopt。
Link-Cut Treeで優先路以外の子の和も管理する。照会も補助木を書き換える。
保持領域O(N+1)、辺・集計の操作は償却O(log(N+2))。

使える関数一覧
DynamicTreeSubtreeSum<T> st(N);       // 全頂点0で構築 O(N+1)
DynamicTreeSubtreeSum<T> st(values);  // vector<T>の頂点値で構築 O(N+1)
DynamicTreeSubtreeSum<T> st(g,values={}); // graph/Graphから構築 償却O(N+M log(N+2))
st.size(), st.get(v);                 // 頂点数・頂点値 O(1)
st.link(u,v), st.cut(u,v);            // bool: 辺追加・削除
st.same(u,v);                        // bool: 連結判定
st.set(v,x), st.add(v,x);             // 頂点値を代入・加算
st.subtree_sum(root,v);               // optional<T>: 部分木和
st.component_sum(v);                  // T: 連結成分和

基本の関数
graph g={{1},{0,2},{1}};
DynamicTreeSubtreeSum<> st(g,{2,3,5});
assert(st.subtree_sum(0,1)==8);
assert(st.cut(1,2) && st.component_sum(2)==5);
*/
