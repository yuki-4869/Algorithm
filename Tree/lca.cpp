template<class T = long long>
struct LCA {
    int n;
    int log;
    vector<vector<pair<int, T>>> graph;
    vector<vector<int>> parent;
    vector<int> depth;
    vector<T> dist_root;

private:
    static int adjacency_size_(std::size_t size){
        if(size>static_cast<std::size_t>(INT_MAX))std::abort();
        return static_cast<int>(size);
    }
public:
    LCA() : n(0), log(0) {}

    explicit LCA(int n)
        : n(n),
          log(1),
          graph(n),
          depth(n, -1),
          dist_root(n, T{}) {
        while ((1LL << log) <= n) log++;

        parent.assign(log, vector<int>(n, -1));
    }

    template<class Entry>
        requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
    explicit LCA(const std::vector<std::vector<Entry>>& adjacency,int root=0)
        :LCA(adjacency_size_(adjacency.size())){
        for(int u=0;u<n;++u){
            graph[u].reserve(adjacency[u].size());
            for(const auto& entry:adjacency[u]){
                long long v,weight;
                if constexpr(std::same_as<Entry,long long>){v=entry;weight=1;}
                else{v=entry.first;weight=entry.second;}
                if(v<0||v>=n)std::abort();
                graph[u].emplace_back(static_cast<int>(v),static_cast<T>(weight));
            }
        }
        if(n!=0)build(root);
    }

    void add_edge(int a, int b, T w = T{1}) {
        do { if (!(0 <= a && a < n)) std::abort(); } while (false);
        do { if (!(0 <= b && b < n)) std::abort(); } while (false);

        graph[a].push_back({b, w});
        graph[b].push_back({a, w});
    }

    void build(int root = 0) {
        do { if (!(0 <= root && root < n)) std::abort(); } while (false);

        fill(depth.begin(), depth.end(), -1);
        fill(dist_root.begin(), dist_root.end(), T{});

        fill(parent[0].begin(), parent[0].end(), -1);

        queue<int> que;

        depth[root] = 0;
        que.push(root);

        while (!que.empty()) {
            int v = que.front();
            que.pop();

            for (const auto& [to, w] : graph[v]) {
                if (depth[to] != -1) continue;

                depth[to] = depth[v] + 1;
                dist_root[to] = dist_root[v] + w;
                parent[0][to] = v;

                que.push(to);
            }
        }

        for (int k = 0; k + 1 < log; k++) {
            const auto& previous = parent[k];
            auto& next = parent[k+1];
            for (int v = 0; v < n; v++) {
                const int p = previous[v];
                next[v] = p == -1 ? -1 : previous[p];
            }
        }
    }

    int kth_ancestor(int v, long long k) const {
        do { if (!(0 <= v && v < n)) std::abort(); } while (false);

        if (k < 0 || k > depth[v]) return -1;

        return ascend(v,static_cast<unsigned>(k));
    }

    int lca(int a, int b) const {
        do { if (!(0 <= a && a < n)) std::abort(); } while (false);
        do { if (!(0 <= b && b < n)) std::abort(); } while (false);
        do { if (!(depth[a] != -1)) std::abort(); } while (false);
        do { if (!(depth[b] != -1)) std::abort(); } while (false);

        if (depth[a] < depth[b]) swap(a, b);

        a = ascend(a,static_cast<unsigned>(depth[a] - depth[b]));

        if (a == b) return a;

        for (int k = std::bit_width(static_cast<unsigned>(depth[a])) - 1; k >= 0; k--) {
            const int ancestor_a = parent[k][a], ancestor_b = parent[k][b];
            if (ancestor_a == ancestor_b) continue;

            a = ancestor_a;
            b = ancestor_b;
        }

        return parent[0][a];
    }

    int dist_edges(int a, int b) const {
        int c = lca(a, b);

        return (depth[a]-depth[c]) + (depth[b]-depth[c]);
    }

    T dist(int a, int b) const {
        int c = lca(a, b);

        return dist_root[a] + dist_root[b] - T{2} * dist_root[c];
    }

    int jump(int a, int b, long long k) const {
        do { if (!(0 <= a && a < n)) std::abort(); } while (false);
        do { if (!(0 <= b && b < n)) std::abort(); } while (false);

        int c = lca(a, b);

        long long da = depth[a] - depth[c];
        long long db = depth[b] - depth[c];
        long long d = da + db;

        if (k < 0 || k > d) return -1;

        if (k <= da) {
            return kth_ancestor(a, k);
        }

        return kth_ancestor(b, d - k);
    }

    bool is_ancestor(int a, int b) const {
        do { if (!(0 <= a && a < n)) std::abort(); } while (false);
        do { if (!(0 <= b && b < n)) std::abort(); } while (false);

        if(depth[a]<0||depth[b]<0)std::abort();
        return depth[a]<=depth[b]&&ascend(b,static_cast<unsigned>(depth[b]-depth[a]))==a;
    }

private:
    int ascend(int v,unsigned k) const {
        for(;k;k&=k-1)v=parent[std::countr_zero(k)][v];
        return v;
    }
};

/*
細かい注意点
0-indexed、無向木。全辺をadd_edgeしてからbuild(root)。
dist_edgesは辺数、distは辺重みの総和。重みと中間演算がTに収まること。
kth_ancestor/jumpで該当頂点がなければ-1。jumpのkは辺数で数える。
is_ancestorはbをaと同じ深さまで移動して判定する。

隣接リストからも構築できる。graphは全辺の長さ1、Graphは{行き先,辺重み}。
指定根から全頂点に届く無向木または親から子への木を渡す。辺重みと距離はTに収まること。

使える関数一覧
LCA<ll> lca(N);                                // N 頂点で初期化 O(N log N) 0-index

lca.add_edge(a,b);                             // 無重み辺 a-b を追加 O(1)
lca.add_edge(a,b,w);                           // 重み w の辺 a-b を追加 O(1)
lca.build(root);                               // root を根として前計算 O(N log N)

lca.lca(a,b);                                  // a,b の最小共通祖先を返す O(log N)
lca.kth_ancestor(v,k);                         // v から k 個上の祖先、存在しなければ -1 O(log N)

lca.dist_edges(a,b);                           // a-b 間の辺数 O(log N)
lca.dist(a,b);                                 // a-b 間の辺重みの総和 O(log N)

lca.jump(a,b,k);                               // a から b へのパスを k 辺進んだ頂点 O(log N)
                                                // k=0 なら a、k=dist_edges(a,b) なら b
                                                // パスの長さを超えるなら -1

lca.is_ancestor(a,b);                          // a が b の祖先なら true O(log N)

lca.depth[v];                                  // root から v までの辺数 O(1)
lca.dist_root[v];                              // root から v までの重みの総和 O(1)

LCA<T> lca(g,root=0);                         // graph/Graphから構築・前計算 O(N log(N+2))

基本の関数
LCA<ll> lca(3);
lca.add_edge(0,1,2); lca.add_edge(1,2,3);
lca.build(0);
auto ancestor = lca.lca(0,2);                 // 0
auto distance = lca.dist(0,2);                // 5
auto next = lca.jump(0,2,1);                  // 1
*/
