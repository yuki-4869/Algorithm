template<
    class DP,
    class E,
    class Merge,
    class Lift,
    class AddVertex
>
struct Rerooting {
    struct Edge {
        int to;
        int id;
        E data;
    };

    int n;
    int edge_count;

    DP identity;
    Merge merge;
    Lift lift;
    AddVertex add_vertex;

    vector<vector<Edge>> graph;

    vector<int> parent;
    vector<int> parent_edge;
    vector<int> order;

    vector<DP> subdp;
    vector<DP> answer;

private:
    static int adjacency_size_(std::size_t size){
        if(size>static_cast<std::size_t>(INT_MAX))std::abort();
        return static_cast<int>(size);
    }
public:
    Rerooting(
        int n,
        DP identity,
        Merge merge,
        Lift lift,
        AddVertex add_vertex
    )
        : n(n),
          edge_count(0),
          identity(identity),
          merge(merge),
          lift(lift),
          add_vertex(add_vertex),
          graph(n) {}

    Rerooting(const vector<vector<long long>>& adjacency,DP identity,Merge merge,
              Lift lift,AddVertex add_vertex,const E& edge_value=E(1))
        :Rerooting(adjacency_size_(adjacency.size()),identity,merge,lift,add_vertex){
        load_graph(adjacency,[&](long long){return edge_value;});
    }

    Rerooting(const vector<vector<pair<long long,long long>>>& adjacency,DP identity,
              Merge merge,Lift lift,AddVertex add_vertex)
        requires std::constructible_from<E,long long>
        :Rerooting(adjacency_size_(adjacency.size()),identity,merge,lift,add_vertex){
        load_graph(adjacency,[](long long weight){return E(weight);});
    }

    int add_edge(int a, int b, const E& data) {
        do { if (!(0 <= a && a < n)) std::abort(); } while (false);
        do { if (!(0 <= b && b < n)) std::abort(); } while (false);

        int id = edge_count++;

        graph[a].push_back({b, id, data});
        graph[b].push_back({a, id, data});

        return id;
    }

    vector<DP> build(int root = 0) {
        do { if (!(0 <= root && root < n)) std::abort(); } while (false);
        do { if (!(edge_count == n - 1)) std::abort(); } while (false);

        parent.assign(n, -2);
        parent_edge.assign(n, -1);

        order.clear();
        order.reserve(n);

        vector<int> st = {root};
        parent[root] = -1;

        while (!st.empty()) {
            int v = st.back();
            st.pop_back();

            order.push_back(v);

            for (auto& e : graph[v]) {
                if (parent[e.to] != -2) continue;

                parent[e.to] = v;
                parent_edge[e.to] = e.id;

                st.push_back(e.to);
            }
        }

        do { if (!((int)order.size() == n)) std::abort(); } while (false);

        subdp.assign(n, identity);

        for (int oi = n - 1; oi >= 0; oi--) {
            int v = order[oi];

            DP value = identity;

            for (auto& e : graph[v]) {
                int to = e.to;

                if (parent[to] != v) continue;

                value = merge(
                    value,
                    lift(
                        subdp[to],
                        e.data,
                        to,
                        v
                    )
                );
            }

            subdp[v] = add_vertex(value, v);
        }

        vector<DP> up(n, identity);

        answer.assign(n, identity);
        vector<DP> value, prefix{identity}, suffix{identity};

        for (int v : order) {
            int m = graph[v].size();

            if(value.size()<static_cast<size_t>(m)){
                value.resize(m,identity);
                prefix.resize(m+1,identity);
                suffix.resize(m+1,identity);
            }

            for (int i = 0; i < m; i++) {
                auto& e = graph[v][i];

                if (e.id == parent_edge[v]) {
                    value[i] = up[v];
                } else {
                    value[i] = lift(
                        subdp[e.to],
                        e.data,
                        e.to,
                        v
                    );
                }
            }

            prefix[0]=identity;
            suffix[m]=identity;

            for (int i = 0; i < m; i++) {
                prefix[i + 1] =
                    merge(prefix[i], value[i]);
            }

            for (int i = m - 1; i >= 0; i--) {
                suffix[i] =
                    merge(value[i], suffix[i + 1]);
            }

            answer[v] =
                add_vertex(prefix[m], v);

            for (int i = 0; i < m; i++) {
                auto& e = graph[v][i];

                if (parent[e.to] != v) continue;

                DP without_child = merge(
                    prefix[i],
                    suffix[i + 1]
                );

                DP from_v =
                    add_vertex(without_child, v);

                up[e.to] = lift(
                    from_v,
                    e.data,
                    v,
                    e.to
                );
            }
        }

        return answer;
    }

private:
    template<class Entry,class Convert>
    void load_graph(const vector<vector<Entry>>& adjacency,Convert convert){
        if(n==0)return;
        vector<int> tree_parent(n,-2),edge_id(n),work{0};
        vector<long long> edge_weight(n);
        tree_parent[0]=-1;
        for(size_t i=0;i<work.size();++i){
            const int u=work[i];
            int reverse_count=0;
            graph[u].reserve(adjacency[u].size());
            for(const auto& entry:adjacency[u]){
                long long v,weight;
                if constexpr(std::same_as<Entry,long long>){v=entry;weight=1;}
                else{v=entry.first;weight=entry.second;}
                if(v<0||v>=n||u==v)std::abort();
                int child;
                if(v==tree_parent[u]){
                    child=u;
                    if(++reverse_count!=1||edge_weight[child]!=weight)std::abort();
                }else{
                    if(tree_parent[v]!=-2)std::abort();
                    child=static_cast<int>(v);
                    tree_parent[child]=u;
                    edge_id[child]=edge_count++;
                    edge_weight[child]=weight;
                    work.push_back(child);
                }
                graph[u].push_back({static_cast<int>(v),edge_id[child],convert(weight)});
            }
            if(u!=0&&reverse_count!=1)std::abort();
        }
        if(work.size()!=adjacency.size())std::abort();
    }
};

template<
    class DP,
    class E,
    class Merge,
    class Lift,
    class AddVertex
>
auto make_rerooting(
    int n,
    DP identity,
    Merge merge,
    Lift lift,
    AddVertex add_vertex
) {
    return Rerooting<
        DP,
        E,
        Merge,
        Lift,
        AddVertex
    >(
        n,
        identity,
        merge,
        lift,
        add_vertex
    );
}

template<class DP,class E=long long,class Merge,class Lift,class AddVertex>
auto make_rerooting(const vector<vector<long long>>& adjacency,DP identity,Merge merge,
                    Lift lift,AddVertex add_vertex,const E& edge_value=E(1)){
    return Rerooting<DP,E,Merge,Lift,AddVertex>(adjacency,identity,merge,lift,add_vertex,edge_value);
}

template<class DP,class E=long long,class Merge,class Lift,class AddVertex>
auto make_rerooting(const vector<vector<pair<long long,long long>>>& adjacency,DP identity,
                    Merge merge,Lift lift,AddVertex add_vertex){
    return Rerooting<DP,E,Merge,Lift,AddVertex>(adjacency,identity,merge,lift,add_vertex);
}

/*
細かい注意点
0-indexed、連結な無向木。DP/Eと各演算は問題に合わせて指定する。
mergeは結合則を満たし、identityは単位元。liftはfrom側の情報を辺越しにto側へ渡す。
add_vertexは集約結果に頂点自身を反映する。各演算O(1)なら全体O(N)。
再帰を使わない。build(root)のrootは内部計算用で、answer[v]は常にvを根とした答え。
subdp[v]はbuildで指定した根に対する部分木側のDP。

graph/Graphは連結な無向木で両方向に登録する。Graphの重みは両方向で一致させ、Eに変換する。
graphでは各辺にedge_valueを使う。隣接リストの各行の順序を維持する。照会の前にbuildする。

使える関数一覧
make_rerooting<DP,E>(N,identity,merge,lift,add_vertex); // Rerootingを構築 O(N)
rr.add_edge(u,v,e);     // void: 辺情報eで無向辺を追加 O(1)
rr.build(root=0);       // vector<DP>: 全頂点を根にしたDP O(N)
rr.answer[v];          // DP: vを根とした答え O(1)
rr.subdp[v];           // DP: 内部の根に対する部分木側DP O(1)
merge(a,b);            // DP: 複数方向を結合する利用者定義の演算
lift(x,e,from,to);     // DP: 辺越しの変換を行う利用者定義の演算
add_vertex(x,v);       // DP: 頂点vを加える利用者定義の演算

make_rerooting<DP,E>(g,identity,merge,lift,add_vertex,edge_value=E(1)); // graphから辺登録 O(N)
make_rerooting<DP,E>(G,identity,merge,lift,add_vertex); // Graphから辺登録 O(N)
Rerooting<DP,E,Merge,Lift,AddVertex>(g,identity,merge,lift,add_vertex,edge_value=E(1)); // 同上
Rerooting<DP,E,Merge,Lift,AddVertex>(G,identity,merge,lift,add_vertex); // 同上

基本の関数
auto rr = make_rerooting<ll,int>(3,0LL,
    [](ll a,ll b){return max(a,b);},
    [](ll x,int w,int from,int to){return x+w;},
    [](ll x,int v){return x;});
rr.add_edge(0,1,1); rr.add_edge(1,2,1);
auto answer = rr.build(0);                    // 各頂点からの最遠距離{2,1,2}
*/
