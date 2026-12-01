struct LowLink {
    int n;
    vector<pair<int, int>> edges;
    vector<vector<pair<int, int>>> graph;

    vector<int> ord;
    vector<int> low;
    vector<int> parent;
    vector<int> parent_edge;

    vector<bool> articulation;
    vector<bool> bridge;

    vector<int> articulation_points;
    vector<int> bridge_ids;
    vector<pair<int, int>> bridges;

    vector<pair<int, int>> dfs_edges;
    vl dfs_edge_ids;

    int components;

private:
    static int adjacency_size_(std::size_t size){
        if(size>static_cast<std::size_t>(INT_MAX))std::abort();
        return static_cast<int>(size);
    }
public:
    LowLink() : n(0) {}

    explicit LowLink(int n)
        : n(n),
          graph(n) {}

    template<class Entry>
        requires (std::same_as<Entry,long long>||std::same_as<Entry,std::pair<long long,long long>>)
    explicit LowLink(const std::vector<std::vector<Entry>>& adjacency)
        :LowLink(adjacency_size_(adjacency.size())){
        for(int u=0;u<n;++u){
            bool unmatched_loop=false;
            for(const auto& entry:adjacency[u]){
                long long v;
                if constexpr(std::same_as<Entry,long long>)v=entry;
                else v=entry.first;
                if(v<0||v>=n)std::abort();
                if(u<v||(u==v&&(unmatched_loop=!unmatched_loop)))add_edge(u,static_cast<int>(v));
            }
            if(unmatched_loop)std::abort();
        }
        build();
    }

    int add_edge(int a, int b) {
        do { if (!(0 <= a && a < n)) std::abort(); } while (false);
        do { if (!(0 <= b && b < n)) std::abort(); } while (false);

        int id = edges.size();

        edges.push_back({a, b});

        graph[a].push_back({b, id});
        graph[b].push_back({a, id});

        return id;
    }

    void build() {
        int m = edges.size();

        ord.assign(n, -1);
        low.assign(n, -1);
        parent.assign(n, -1);
        parent_edge.assign(n, -1);

        articulation.assign(n, false);
        bridge.assign(m, false);

        articulation_points.clear();
        bridge_ids.clear();
        bridges.clear();

        dfs_edges.clear();
        dfs_edge_ids.clear();

        components = 0;

        struct Frame { int vertex, next, lowest; };
        vector<Frame> stack;

        int timer = 0;

        for (int root = 0; root < n; root++) {
            if (ord[root] != -1) continue;

            components++;

            ord[root]=timer++;
            if(graph[root].empty()){
                low[root]=ord[root];
                continue;
            }
            int root_children=0;
            stack.push_back({root,0,ord[root]});

            while (!stack.empty()) {
                auto& frame=stack.back();
                const int v=frame.vertex;

                if (frame.next < (int)graph[v].size()) {
                    auto [to, id] = graph[v][frame.next++];

                    if (id == parent_edge[v]) continue;

                    if (ord[to] == -1) {
                        parent[to] = v;
                        parent_edge[to] = id;
                        if(v==root)++root_children;

                        dfs_edges.push_back({v, to});
                        dfs_edge_ids.push_back(id);

                        ord[to] = timer++;
                        stack.push_back({to,0,ord[to]});
                    } else {
                        frame.lowest = min(frame.lowest, ord[to]);
                    }

                    continue;
                }

                const int lowest=low[v]=frame.lowest;
                stack.pop_back();
                if(stack.empty()){
                    articulation[root]=root_children>=2;
                    continue;
                }

                auto& previous=stack.back();
                const int p=previous.vertex;
                previous.lowest=min(previous.lowest,lowest);

                if (p!=root && ord[p]<=lowest) {
                    articulation[p] = true;
                }

                if (ord[p]<lowest) {
                    int id = parent_edge[v];
                    bridge[id] = true;
                }
            }
        }

        for (int v = 0; v < n; v++) {
            if (articulation[v]) {
                articulation_points.push_back(v);
            }
        }

        for (int id = 0; id < m; id++) {
            if (!bridge[id]) continue;

            bridge_ids.push_back(id);

            auto [a, b] = edges[id];

            if (a > b) swap(a, b);

            bridges.push_back({a, b});
        }
    }

    vl all_ord() const {
        return vl(ord.begin(), ord.end());
    }

    vl all_low() const {
        return vl(low.begin(), low.end());
    }

    int connected_components() const {
        return components;
    }

    bool is_articulation(int v) const {
        do { if (!(0 <= v && v < n)) std::abort(); } while (false);

        return articulation[v];
    }

    bool is_bridge(int id) const {
        do { if (!(0 <= id && id < (int)edges.size())) std::abort(); } while (false);

        return bridge[id];
    }
};

/*
細かい注意点
0-indexed、無向グラフ。非連結・多重辺・自己ループ対応。
全辺をadd_edgeしてからbuildし、その後に結果を参照する。
頂点番号と辺番号を混同しない。橋の判定はadd_edgeの返す辺番号を使う。

隣接リストでは同じ無向辺を両方向に登録する。自己ループ1本は同じ行に2項目。Graphの重みは使わない。
隣接リスト版の辺番号はu<vの項目と各自己ループの先頭を、頂点昇順・行内順に読んだ順番。

使える関数一覧
LowLink lowlink(N);                            // N 頂点で初期化 O(N)

int id = lowlink.add_edge(a,b);                // 無向辺 a-b を追加し辺番号を返す O(1)

lowlink.build();                               // LowLink を構築 O(N+M)

lowlink.ord[v];                                // v の DFS 訪問順 O(1)
lowlink.low[v];                                // v から後退辺を高々1本使って到達可能な最小 ord O(1)

lowlink.all_ord();                             // ord の配列を vl で返す O(N)
lowlink.all_low();                             // low の配列を vl で返す O(N)

lowlink.connected_components();                // 連結成分数を返す O(1)

lowlink.is_articulation(v);                    // v が関節点なら true O(1)
lowlink.is_bridge(id);                         // 辺 id が橋なら true O(1)

lowlink.articulation_points;                   // 全関節点の vector<int>
lowlink.bridge_ids;                            // 全ての橋の辺番号の vector<int>
lowlink.bridges;                               // 全ての橋 {min(a,b),max(a,b)} の vector<pair<int,int>>

lowlink.dfs_edges;                             // 全ての DFS 木の辺 {親,子}
lowlink.dfs_edge_ids;                          // 全ての DFS 木の辺番号を vl で取得

lowlink.edges[id];                             // 辺 id の両端 {a,b} O(1)

LowLink lowlink(g);                            // graph/Graphで辺を登録してbuildまで実行 O(N+M)

基本の関数
LowLink lowlink(3);
int edge = lowlink.add_edge(0,1);
lowlink.add_edge(1,2);
lowlink.build();
auto bridge = lowlink.is_bridge(edge);        // true
auto articulation = lowlink.is_articulation(1); // true
*/
