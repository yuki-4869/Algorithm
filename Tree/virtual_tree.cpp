struct VirtualTreeResult{
    vector<ll> vertex;
    vector<pair<ll,ll>> edge;
    ll root=-1;
};

template<class F>
VirtualTreeResult VirtualTree(vector<ll> v,
    const vector<ll>& tin,const vector<ll>& dep,F lca){
    if(v.empty())return {};
    sort(v.begin(),v.end(),[&](ll a,ll b){return tin[a]<tin[b];});
    v.erase(unique(v.begin(),v.end()),v.end());

    constexpr size_t none=std::numeric_limits<size_t>::max();
    struct Node{ll vertex;size_t first,last,next;};
    vector<Node> nodes;
    nodes.reserve(v.size());
    auto add=[&](ll x){
        nodes.push_back({x,none,none,none});
        return nodes.size()-1;
    };
    auto link=[&](size_t parent,size_t child){
        auto& node=nodes[parent];
        if(node.first==none)node.first=child;
        else nodes[node.last].next=child;
        node.last=child;
    };
    vector<size_t> path{add(v.front())};
    auto close_child=[&]{
        const size_t child=path.back();
        path.pop_back();
        link(path.back(),child);
    };
    for(size_t i=1;i<v.size();++i){
        const ll ancestor=lca(v[i-1],v[i]);
        while(path.size()>1&&dep[nodes[path[path.size()-2]].vertex]>=dep[ancestor])close_child();
        if(nodes[path.back()].vertex!=ancestor){
            const size_t node=add(ancestor);
            link(node,path.back());
            path.back()=node;
        }
        path.push_back(add(v[i]));
    }
    while(path.size()>1)close_child();
    VirtualTreeResult result;
    result.root=nodes[path.back()].vertex;
    result.vertex.reserve(nodes.size());
    result.edge.reserve(nodes.size()-1);
    result.vertex.push_back(result.root);
    while(!path.empty()){
        auto& node=nodes[path.back()];
        if(node.first==none){path.pop_back();continue;}
        const size_t child=node.first;
        node.first=nodes[child].next;
        const ll x=nodes[child].vertex;
        result.vertex.push_back(x);
        result.edge.emplace_back(node.vertex,x);
        path.push_back(child);
    }
    return result;
}

/*
細かい注意点
0-indexed、元の木のDFS順tin・深さdep・LCA関数を渡す。
入力頂点の重複は除去され、必要なLCAが自動で追加される。空入力のrootは-1。
頂点はtin順、辺も子のtin順。親は圧縮木に含まれる元の木の最も近い祖先。
Kは入力頂点数、LCA1回の時間をLとするとO(K log K+K L)。
HLDなどの前計算は別途必要。結果の頂点番号は元の木の番号のまま。

使える関数一覧
VirtualTree(v,tin,dep,lca); // VirtualTreeResult: 圧縮木を返す
tree.vertex;               // vector<ll>: 圧縮木の頂点一覧
tree.edge;                 // vector<pair<ll,ll>>: 親->子の辺列
tree.root;                 // ll: 根、空なら-1

基本の関数
vl selected={1,3}, tin={0,1,2,3}, depth={0,1,1,2};
vl parent={-1,0,0,2};
auto lca = [&](ll a,ll b){
    while(a!=b){if(depth[a]>=depth[b])a=parent[a];else b=parent[b];}
    return a;
};
auto tree = VirtualTree(selected,tin,depth,lca);
auto root = tree.root;                       // 0
auto edges = tree.edge;                      // {{0,1},{0,3}}
assert((edges==vector<pair<ll,ll>>{{0,1},{0,3}}));
*/
