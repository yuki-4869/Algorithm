struct ImplicitTreap {
    struct Node {
        ll val, sum, lazy_add = 0;
        Node *l = nullptr, *r = nullptr;
        uint32_t pri;
        int sz = 1;
        bool rev = false;

        Node(ll v, uint32_t priority) : val(v), sum(v), pri(priority) {}
    };

    Node* root = nullptr;

    static uint32_t xorshift() {
        static uint32_t x = uint32_t(std::chrono::steady_clock::now().time_since_epoch().count()) | 1u;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        return x;
    }

    static int size(Node* t) { return t ? t->sz : 0; }
    static ll sum(Node* t) { return t ? t->sum : 0; }
    static Node* new_node(ll x) { return new Node(x, xorshift()); }

    static void update(Node* t) {
        if (!t) return;
        t->sz = 1 + size(t->l) + size(t->r);
        t->sum = t->val + sum(t->l) + sum(t->r);
    }

    static void apply_add(Node* t, ll x) {
        if (!t) return;
        t->val += x;
        t->sum += x * t->sz;
        t->lazy_add += x;
    }

    static void apply_rev(Node* t) {
        if (!t) return;
        std::swap(t->l, t->r);
        t->rev = !t->rev;
    }

    static void push(Node* t) {
        if (!t) return;
        if (t->rev) {
            apply_rev(t->l);
            apply_rev(t->r);
            t->rev = false;
        }
        if (t->lazy_add) {
            apply_add(t->l, t->lazy_add);
            apply_add(t->r, t->lazy_add);
            t->lazy_add = 0;
        }
    }

    static Node* merge(Node* a, Node* b) {
        if (!a) return b;
        if (!b) return a;
        if (a->pri > b->pri) {
            push(a);
            a->r = merge(a->r, b);
            update(a);
            return a;
        }
        push(b);
        b->l = merge(a, b->l);
        update(b);
        return b;
    }

    static pair<Node*, Node*> split(Node* t, int k) {
        if (k <= 0) return {nullptr, t};
        if (k >= size(t)) return {t, nullptr};
        push(t);
        int m = size(t->l);
        if (k <= m) {
            auto [a, b] = split(t->l, k);
            t->l = b;
            update(t);
            return {a, t};
        }
        auto [a, b] = split(t->r, k - m - 1);
        t->r = a;
        update(t);
        return {t, b};
    }

    static void destroy(Node* t) noexcept {
        while (t) {
            if (t->l) {
                Node* u = t->l;
                t->l = u->r;
                u->r = t;
                t = u;
            } else {
                Node* u = t->r;
                delete t;
                t = u;
            }
        }
    }

    static void dfs(Node* t, vector<ll>& out) {
        if (!t) return;
        push(t);
        dfs(t->l, out);
        out.push_back(t->val);
        dfs(t->r, out);
    }

private:
    void check_range(int l, int r) const {
        if (l < 0 || l > r || r > size()) std::abort();
    }
    void check_pos(int k) const {
        if (k < 0 || k >= size()) std::abort();
    }
    void check_room(int n) const {
        if (n > INT_MAX - size()) std::abort();
    }
    static Node* put(Node* t, int k, Node* u) {
        if (!t) return u;
        if (u->pri > t->pri) {
            std::tie(u->l, u->r) = split(t, k);
            update(u);
            return u;
        }
        push(t);
        int m = size(t->l);
        if (k <= m) t->l = put(t->l, k, u);
        else t->r = put(t->r, k - m - 1, u);
        update(t);
        return t;
    }
    static ll take(Node*& t, int k) {
        push(t);
        int m = size(t->l);
        if (k == m) {
            ll x = t->val;
            Node* old = t;
            t = merge(t->l, t->r);
            delete old;
            return x;
        }
        ll x = k < m ? take(t->l, k) : take(t->r, k - m - 1);
        update(t);
        return x;
    }
    static void assign_at(Node* t, int k, ll x) {
        push(t);
        int m = size(t->l);
        if (k == m) t->val = x;
        else if (k < m) assign_at(t->l, k, x);
        else assign_at(t->r, k - m - 1, x);
        update(t);
    }
    static void add(Node* t, int l, int r, ll x) {
        if (l == 0 && r == t->sz) {
            apply_add(t, x);
            return;
        }
        push(t);
        int m = size(t->l);
        if (l < m) add(t->l, l, std::min(r, m), x);
        if (l <= m && m < r) t->val += x;
        if (m + 1 < r) add(t->r, std::max(0, l - m - 1), r - m - 1, x);
        update(t);
    }
    static ll query(Node* t, int l, int r) {
        if (l == 0 && r == t->sz) return t->sum;
        push(t);
        int m = size(t->l);
        ll ans = l <= m && m < r ? t->val : 0;
        if (l < m) ans += query(t->l, l, std::min(r, m));
        if (m + 1 < r) ans += query(t->r, std::max(0, l - m - 1), r - m - 1);
        return ans;
    }

public:
    ImplicitTreap() = default;
    explicit ImplicitTreap(const vector<ll>& v) { build(v); }
    ImplicitTreap(const ImplicitTreap& other) { build(other.to_vector()); }
    ImplicitTreap(ImplicitTreap&& other) noexcept : root(std::exchange(other.root, nullptr)) {}
    ImplicitTreap& operator=(ImplicitTreap other) noexcept {
        std::swap(root, other.root);
        return *this;
    }
    ~ImplicitTreap() { clear(); }

    int size() const { return size(root); }
    bool empty() const { return !root; }
    ll total_sum() const { return sum(root); }
    void clear() noexcept { destroy(std::exchange(root, nullptr)); }

    void build(const vector<ll>& v) {
        if (v.size() > INT_MAX) std::abort();
        ImplicitTreap next;
        vector<Node*> spine;
        for (ll x : v) {
            Node* u = new_node(x);
            while (!spine.empty() && spine.back()->pri < u->pri) {
                u->l = spine.back();
                update(u->l);
                spine.pop_back();
            }
            if (spine.empty()) next.root = u;
            else spine.back()->r = u;
            spine.push_back(u);
        }
        while (!spine.empty()) {
            update(spine.back());
            spine.pop_back();
        }
        std::swap(root, next.root);
    }

    void insert(int pos, ll x) {
        check_range(pos, pos);
        check_room(1);
        root = put(root, pos, new_node(x));
    }
    void push_back(ll x) { insert(size(), x); }
    void push_front(ll x) { insert(0, x); }
    ll extract(int pos) {
        check_pos(pos);
        return take(root, pos);
    }
    void erase(int pos) { (void)extract(pos); }
    ll pop_back() { return extract(size() - 1); }
    ll pop_front() { return extract(0); }

    ll get(int pos) const {
        check_pos(pos);
        Node* t = root;
        for (;;) {
            push(t);
            int m = size(t->l);
            if (pos == m) return t->val;
            if (pos < m) t = t->l;
            else {
                pos -= m + 1;
                t = t->r;
            }
        }
    }
    ll operator[](int k) const { return get(k); }
    ll front() const { return get(0); }
    ll back() const { return get(size() - 1); }
    void set_val(int pos, ll x) {
        check_pos(pos);
        assign_at(root, pos, x);
    }

    void range_add(int l, int r, ll x) {
        check_range(l, r);
        if (l < r && x) add(root, l, r, x);
    }
    void range_reverse(int l, int r) {
        check_range(l, r);
        if (r - l <= 1) return;
        auto [a, bc] = split(root, l);
        auto [b, c] = split(bc, r - l);
        apply_rev(b);
        root = merge(a, merge(b, c));
    }
    ll range_sum(int l, int r) const {
        check_range(l, r);
        return l == r ? 0 : query(root, l, r);
    }

    pair<ImplicitTreap, ImplicitTreap> split_at(int k) {
        check_range(k, k);
        pair<ImplicitTreap, ImplicitTreap> parts;
        std::tie(parts.first.root, parts.second.root) = split(root, k);
        root = nullptr;
        return parts;
    }
    pair<ImplicitTreap, ImplicitTreap> split(int k) { return split_at(k); }
    ImplicitTreap extract_range(int l, int r) {
        check_range(l, r);
        ImplicitTreap mid;
        if (l < r) {
            auto [a, bc] = split(root, l);
            auto [b, c] = split(bc, r - l);
            root = merge(a, c);
            mid.root = b;
        }
        return mid;
    }
    void erase_range(int l, int r) { (void)extract_range(l, r); }
    void insert(int pos, ImplicitTreap&& other) {
        check_range(pos, pos);
        if (this == &other || other.empty()) return;
        check_room(other.size());
        auto [a, b] = split(root, pos);
        root = merge(a, merge(other.root, b));
        other.root = nullptr;
    }
    void join(ImplicitTreap& other) { insert(size(), std::move(other)); }
    void join(ImplicitTreap&& other) { join(other); }
    void merge_with(ImplicitTreap&& other) { join(other); }

    vector<ll> to_vector() const {
        vector<ll> out;
        out.reserve(size());
        dfs(root, out);
        return out;
    }
};

/*
細かい注意点
ll の列。位置は 0-indexed、区間は [l,r)。挿入は 0<=pos<=size()、取得・削除は 0<=pos<size()。
列長は INT_MAX 以下。要素・部分和・遅延加算・計算途中の積や和はすべて ll に収める。範囲外は停止。
コピーは独立した列。分割・連結・列の挿入は所有権を移し、移動元を空にする。自分自身の連結・挿入は変化なし。
root と Node* 版の split, merge は低水準操作。結果の各木を必ず一つの所有者だけに持たせる。
高さに依存する計算量は乱択優先度での期待値。N は列長、M は相手の列長、K は消す要素数。

使える関数一覧
ImplicitTreap tr(v); tr.build(v);           // 配列から O(N) で構築。再構築時は旧ノードの解放時間も必要
tr.size(); tr.empty(); tr.total_sum();     // int: 長さ、bool: 空か、ll: 全体の和 O(1)
tr.clear(); tr.to_vector();                // 全削除、vector<ll> に変換 各 O(N)
tr.insert(pos,x); tr.erase(pos);           // pos の直前に挿入、pos の要素を削除 各期待 O(log N)
tr.push_front(x); tr.push_back(x);         // 先頭・末尾に挿入 各期待 O(log N)
tr.extract(pos);                           // ll: pos の要素を取り除いて返す 期待 O(log N)
tr.pop_front(); tr.pop_back();             // ll: 先頭・末尾を取り除いて返す 各期待 O(log N)
tr.get(pos); tr[pos]; tr.front(); tr.back(); // ll: 指定位置・先頭・末尾の値 各期待 O(log N)
tr.set_val(pos,x);                         // pos の値を x に変更 期待 O(log N)
tr.range_add(l,r,x);                       // 区間加算 期待 O(log N)
tr.range_reverse(l,r);                     // 区間反転 期待 O(log N)
tr.range_sum(l,r);                         // ll: 区間和 期待 O(log N)
auto [a,b]=tr.split_at(k);                 // 先頭 k 個と残りに分割。split(k) も同じ 期待 O(log N)
auto t=tr.extract_range(l,r);              // 区間を切り出して別の列にする 期待 O(log N)
tr.erase_range(l,r);                       // 区間を削除 期待 O(log N + K)
tr.insert(pos,move(t));                    // t 全体を pos の直前に移す 期待 O(log(N+M+1))
tr.join(t); tr.join(move(t));              // t を末尾に連結。merge_with(move(t)) も同じ 期待 O(log(N+M+1))

基本の関数
ImplicitTreap tr;
tr.build({1,2,3,4});
tr.range_add(0,2,5);
tr.range_reverse(1,4);
assert((tr.to_vector()==vl{6,4,3,7}));
auto mid=tr.extract_range(1,3);
tr.insert(0,move(mid));
assert(tr.range_sum(0,2)==7);
auto [a,b]=tr.split_at(2);
b.join(a);
assert(a.empty() && b.total_sum()==20);
*/
