template<class T>
class RectangleAffineKDTree{
    using Point=std::pair<long long,long long>;
    struct Node{
        long long min_x,max_x,min_y,max_y;
        int left=0,right=0,parent=0,count=0;
        T sum=T(0),a=T(1),b=T(0);
        bool pending=false;
    };
    struct Box{long long left,bottom,right,top;};
    std::vector<Node> tree_;
    std::vector<int> leaf_;
    int root_=0;

    int build(const std::vector<Point>& points,std::vector<int>& ids,int l,int r,int axis,int parent){
        const int v=tree_.size();
        const auto [x,y]=points[ids[l]];
        tree_.push_back({x,x,y,y,0,0,parent});
        if(r-l==1){leaf_[ids[l]]=v;return v;}

        const int mid=l+(r-l)/2;
        auto compare=[&](int a,int b){
            if(axis==0)return points[a]<points[b];
            const auto& [ax,ay]=points[a];
            const auto& [bx,by]=points[b];
            return std::tie(ay,ax)<std::tie(by,bx);
        };
        std::nth_element(ids.begin()+l,ids.begin()+mid,ids.begin()+r,compare);
        const int a=build(points,ids,l,mid,axis^1,v),b=build(points,ids,mid,r,axis^1,v);
        auto& node=tree_[v];
        node.left=a;node.right=b;
        node.min_x=std::min(tree_[a].min_x,tree_[b].min_x);
        node.max_x=std::max(tree_[a].max_x,tree_[b].max_x);
        node.min_y=std::min(tree_[a].min_y,tree_[b].min_y);
        node.max_y=std::max(tree_[a].max_y,tree_[b].max_y);
        return v;
    }
    void pull(int v){
        auto& node=tree_[v];
        node.count=tree_[node.left].count+tree_[node.right].count;
        node.sum=tree_[node.left].sum+tree_[node.right].sum;
    }
    void apply_node(int v,const T& a,const T& b){
        auto& node=tree_[v];
        if(!node.count)return;
        node.sum=a*node.sum+b*T(node.count);
        if(node.left){
            node.a=a*node.a;
            node.b=a*node.b+b;
            node.pending=true;
        }
    }
    void push(int v){
        auto& node=tree_[v];
        if(!node.pending)return;
        apply_node(node.left,node.a,node.b);
        apply_node(node.right,node.a,node.b);
        node.a=T(1);node.b=T(0);node.pending=false;
    }
    void push_path(int v){
        const int parent=tree_[v].parent;
        if(parent){push_path(parent);push(parent);}
    }
    static bool disjoint(const Node& n,const Box& q){
        return n.max_x<q.left||q.right<=n.min_x||n.max_y<q.bottom||q.top<=n.min_y;
    }
    static bool contained(const Node& n,const Box& q){
        return q.left<=n.min_x&&n.max_x<q.right&&q.bottom<=n.min_y&&n.max_y<q.top;
    }
    T query(int v,const Box& q){
        auto& node=tree_[v];
        if(!node.count||disjoint(node,q))return T(0);
        if(contained(node,q))return node.sum;
        push(v);
        return query(node.left,q)+query(node.right,q);
    }
    void update(int v,const Box& q,const T& a,const T& b){
        auto& node=tree_[v];
        if(!node.count||disjoint(node,q))return;
        if(contained(node,q)){apply_node(v,a,b);return;}
        push(v);
        update(node.left,q,a,b);update(node.right,q,a,b);
        pull(v);
    }
    int vertex(int id)const{
        if(id<0||static_cast<std::size_t>(id)>=leaf_.size())std::abort();
        return leaf_[id];
    }
    void assign(int id,const T& weight,bool insert){
        int v=vertex(id);
        if(insert==(tree_[v].count!=0))std::abort();
        push_path(v);
        tree_[v].count=1;
        tree_[v].sum=weight;
        for(v=tree_[v].parent;v;v=tree_[v].parent)pull(v);
    }

public:
    explicit RectangleAffineKDTree(const std::vector<Point>& points){
        if(points.size()>static_cast<std::size_t>(INT_MAX/2))std::abort();
        leaf_.resize(points.size());
        tree_.reserve(2*points.size()+1);tree_.push_back({0,0,0,0});
        if(points.empty())return;
        std::vector<int> ids(points.size());
        std::iota(ids.begin(),ids.end(),0);
        root_=build(points,ids,0,ids.size(),0,0);
    }
    int point_count()const{return leaf_.size();}
    int active_count()const{return tree_[root_].count;}
    bool active(int id)const{return tree_[vertex(id)].count!=0;}
    void activate(int id,const T& weight){assign(id,weight,true);}
    void set(int id,const T& weight){assign(id,weight,false);}
    T get(int id){
        const int v=vertex(id);
        if(!tree_[v].count)std::abort();
        push_path(v);
        return tree_[v].sum;
    }
    T prod(long long l,long long d,long long r,long long u){
        if(l>r||d>u)std::abort();
        return l==r||d==u?T(0):query(root_,{l,d,r,u});
    }
    void apply(long long l,long long d,long long r,long long u,const T& a,const T& b){
        if(l>r||d>u)std::abort();
        if(l<r&&d<u)update(root_,{l,d,r,u},a,b);
    }
};

/*
細かい注意点
構築時に後から追加する分も含む全座標を渡す。座標リストの添字が点ID。同じ座標の点は別々に管理。
構築直後は全点が無効。activateした点だけを照会・更新し、追加前のアフィン更新は新しい点にかからない。
矩形は[l,r)×[d,u)。Tは0、1、点数を表現でき、加減乗算の中間値が範囲内の型。
Nは事前登録する点数。構築は期待O(N log(N+2))、領域O(N+1)。矩形は中央値分割の境界探索でO(sqrt(N+1))。

使える関数一覧
RectangleAffineKDTree<T> kd(points);      // vector<pair<ll,ll>>から構築
kd.point_count();                         // int: 登録点数 O(1)
kd.active_count();                        // int: 有効点数 O(1)
kd.active(id);                            // bool: 点が有効か O(1)
kd.activate(id,w);                        // 無効点を重みwで有効にする O(log(N+2))
kd.set(id,w);                             // 有効点の値を設定 O(log(N+2))
kd.get(id);                               // T: 有効点の値 O(log(N+2))
kd.prod(l,d,r,u);                         // T: 矩形内の有効点の重みの和
kd.apply(l,d,r,u,a,b);                    // 矩形内の有効点に x <- a*x+b

基本の関数
RectangleAffineKDTree<mint> kd({{2,3},{2,3},{6,1}});
kd.activate(0,5);
kd.apply(0,0,4,4,2,1);
kd.activate(1,7);
if(kd.prod(0,0,4,4)!=18||kd.get(0)!=11||kd.active_count()!=2)std::abort();
*/
