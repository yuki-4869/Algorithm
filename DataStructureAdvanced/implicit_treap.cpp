struct ImplicitTreap {
    struct Node {
        ll val, sum, lazy_add = 0;
        Node *l = nullptr, *r = nullptr, *walk_parent = nullptr;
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
    uint64_t revision_ = 0;
    static Node* visit(Node* t, Node* parent) {
        t->walk_parent = parent;
        push(t);
        return t;
    }
    Node* seek(int k) const {
        check_pos(k);
        Node* t = visit(root, nullptr);
        for (;;) {
            int m = size(t->l);
            if (k == m) return t;
            if (k < m) t = visit(t->l, t);
            else {
                k -= m+1;
                t = visit(t->r, t);
            }
        }
    }
    static Node* adjacent(Node* t, bool forward) {
        Node* child = forward ? t->r : t->l;
        if (child) {
            t = visit(child,t);
            while ((child = forward ? t->l : t->r)) t = visit(child,t);
            return t;
        }
        while (t->walk_parent) {
            Node* parent = t->walk_parent;
            if (t == (forward ? parent->l : parent->r)) return parent;
            t = parent;
        }
        return nullptr;
    }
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
    using value_type = ll;
    using size_type = int;
    using difference_type = int;
    using const_reference = ll;
    template<bool Const> class Iter;

    class reference {
        friend struct ImplicitTreap;
        template<bool> friend class Iter;
        ImplicitTreap* owner_;
        int pos_;
        Node* node_;
        uint64_t revision_;
        reference(ImplicitTreap* owner, int pos, Node* node = nullptr)
            : owner_(owner), pos_(pos), node_(node), revision_(owner->revision_) {}
    public:
        reference(const reference&) = default;
        operator ll() const {
            if (node_ && revision_ == owner_->revision_) return node_->val;
            return owner_->get(pos_);
        }
        const reference& operator=(ll x) const {
            owner_->set_val(pos_,x);
            return *this;
        }
        const reference& operator=(const reference& x) const { return *this = ll(x); }
        const reference& operator+=(ll x) const { return *this = ll(*this)+x; }
        const reference& operator-=(ll x) const { return *this = ll(*this)-x; }
        const reference& operator*=(ll x) const { return *this = ll(*this)*x; }
        const reference& operator/=(ll x) const { return *this = ll(*this)/x; }
        const reference& operator%=(ll x) const { return *this = ll(*this)%x; }
        const reference& operator^=(ll x) const { return *this = ll(*this)^x; }
        const reference& operator|=(ll x) const { return *this = ll(*this)|x; }
        const reference& operator&=(ll x) const { return *this = ll(*this)&x; }
        const reference& operator<<=(int d) const { return *this = ll(*this)<<d; }
        const reference& operator>>=(int d) const { return *this = ll(*this)>>d; }
        const reference& operator++() const { return *this += 1; }
        const reference& operator--() const { return *this -= 1; }
        ll operator++(int) const { ll x = *this; *this = x+1; return x; }
        ll operator--(int) const { ll x = *this; *this = x-1; return x; }
        friend void swap(reference x, reference y) {
            ll tmp = x;
            x = y;
            y = tmp;
        }
        friend std::istream& operator>>(std::istream& in, reference x) {
            ll v;
            if (in >> v) x = v;
            return in;
        }
    };

    template<bool Const>
    class Iter {
        friend struct ImplicitTreap;
        template<bool> friend class Iter;
        using Owner = std::conditional_t<Const, const ImplicitTreap, ImplicitTreap>;
        Owner* owner_ = nullptr;
        int pos_ = 0;
        mutable Node* node_ = nullptr;
        mutable uint64_t revision_ = 0;

        Iter(Owner* owner, int pos) : owner_(owner), pos_(pos) {}
        Node* current() const {
            if (!node_ || revision_ != owner_->revision_) {
                node_ = owner_->seek(pos_);
                revision_ = owner_->revision_;
            }
            return node_;
        }
        void advance_one(bool forward) {
            int n = owner_->size();
            if (forward ? pos_ >= n : pos_ <= 0) std::abort();
            pos_ += forward ? 1 : -1;
            if (pos_ == n) node_ = nullptr;
            else if (node_ && revision_ == owner_->revision_)
                node_ = adjacent(node_,forward);
            else {
                node_ = owner_->seek(pos_);
                revision_ = owner_->revision_;
            }
        }

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using iterator_concept = std::bidirectional_iterator_tag;
        using value_type = ll;
        using difference_type = int;
        using pointer = void;
        using reference = std::conditional_t<Const,ll,ImplicitTreap::reference>;
        Iter() = default;
        template<bool B> requires (Const && !B)
        Iter(const Iter<B>& it)
            : owner_(it.owner_), pos_(it.pos_), node_(it.node_), revision_(it.revision_) {}
        reference operator*() const {
            if constexpr (Const) return current()->val;
            else return {owner_,pos_,current()};
        }
        reference operator[](int d) const { return *(*this+d); }
        Iter& operator++() { advance_one(true); return *this; }
        Iter& operator--() { advance_one(false); return *this; }
        Iter operator++(int) { auto old = *this; ++*this; return old; }
        Iter operator--(int) { auto old = *this; --*this; return old; }
        Iter& operator+=(int d) {
            if (d < -pos_ || d > owner_->size()-pos_) std::abort();
            pos_ += d;
            node_ = nullptr;
            return *this;
        }
        Iter& operator-=(int d) {
            if (d == INT_MIN) std::abort();
            return *this += -d;
        }
        Iter operator+(int d) const { auto t = *this; return t += d; }
        Iter operator-(int d) const { auto t = *this; return t -= d; }
        friend Iter operator+(int d, Iter it) { return it += d; }
        template<bool B> int operator-(const Iter<B>& it) const {
            if (owner_ != it.owner_) std::abort();
            return pos_-it.pos_;
        }
        template<bool B> bool operator==(const Iter<B>& it) const {
            return owner_ == it.owner_ && pos_ == it.pos_;
        }
        template<bool B> auto operator<=>(const Iter<B>& it) const {
            if (owner_ != it.owner_) std::abort();
            return pos_ <=> it.pos_;
        }
        friend ll iter_move(const Iter& it) { return ll(*it); }
    };

    using iterator = Iter<false>;
    using const_iterator = Iter<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

private:
    int position(const_iterator it) const {
        if (it.owner_ != this) std::abort();
        check_range(it.pos_,it.pos_);
        return it.pos_;
    }

public:
    iterator begin() { return {this,0}; }
    iterator end() { return {this,size()}; }
    const_iterator begin() const { return {this,0}; }
    const_iterator end() const { return {this,size()}; }
    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }
    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const { return rbegin(); }
    const_reverse_iterator crend() const { return rend(); }

    ImplicitTreap() = default;
    explicit ImplicitTreap(int n, ll x = 0) { assign(n,x); }
    ImplicitTreap(std::initializer_list<ll> v) { assign(v); }
    template<std::input_iterator I, std::sentinel_for<I> S>
    ImplicitTreap(I first, S last) { assign(first,last); }
    explicit ImplicitTreap(const vector<ll>& v) { build(v); }
    ImplicitTreap(const ImplicitTreap& other) { build(other.to_vector()); }
    ImplicitTreap(ImplicitTreap&& other) noexcept : root(std::exchange(other.root, nullptr)) { ++other.revision_; }
    ImplicitTreap& operator=(ImplicitTreap other) noexcept {
        swap(other);
        return *this;
    }
    ~ImplicitTreap() { clear(); }

    int size() const { return size(root); }
    bool empty() const { return !root; }
    ll total_sum() const { return sum(root); }
    void clear() noexcept { ++revision_; destroy(std::exchange(root, nullptr)); }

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
        swap(next);
    }

    void insert(int pos, ll x) {
        check_range(pos, pos);
        check_room(1);
        root = put(root, pos, new_node(x));
        ++revision_;
    }
    void push_back(ll x) { insert(size(), x); }
    void push_front(ll x) { insert(0, x); }
    ll extract(int pos) {
        check_pos(pos);
        ++revision_;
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
    reference operator[](int k) { check_pos(k); return {this,k}; }
    ll operator[](int k) const { return get(k); }
    reference at(int k) { return (*this)[k]; }
    ll at(int k) const { return get(k); }
    reference front() { return (*this)[0]; }
    reference back() { return (*this)[size()-1]; }
    ll front() const { return get(0); }
    ll back() const { return get(size() - 1); }
    void set_val(int pos, ll x) {
        check_pos(pos);
        assign_at(root, pos, x);
    }

    void range_add(int l, int r, ll x) {
        check_range(l, r);
        if (l < r && x) {
            ++revision_;
            add(root, l, r, x);
        }
    }
    void range_reverse(int l, int r) {
        check_range(l, r);
        if (r - l <= 1) return;
        ++revision_;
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
        ++revision_;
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
            ++revision_;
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
        ++revision_;
        ++other.revision_;
    }
    void join(ImplicitTreap& other) { insert(size(), std::move(other)); }
    void join(ImplicitTreap&& other) { join(other); }
    void merge_with(ImplicitTreap&& other) { join(other); }

    void swap(ImplicitTreap& other) noexcept {
        if (this == &other) return;
        ++revision_;
        ++other.revision_;
        std::swap(root,other.root);
    }
    friend void swap(ImplicitTreap& a, ImplicitTreap& b) noexcept { a.swap(b); }
    bool operator==(const ImplicitTreap& other) const {
        return size() == other.size() && std::equal(begin(),end(),other.begin());
    }
    void assign(int n, ll x) {
        if (n < 0) std::abort();
        build(vector<ll>(n,x));
    }
    template<std::input_iterator I, std::sentinel_for<I> S>
    void assign(I first, S last) {
        vector<ll> v;
        if constexpr (std::sized_sentinel_for<S,I>) {
            auto n = last-first;
            if (n < 0 || n > INT_MAX) std::abort();
            v.reserve(n);
        }
        for (; first != last; ++first) v.push_back(*first);
        build(v);
    }
    void assign(std::initializer_list<ll> v) { assign(v.begin(),v.end()); }
    void assign_range(std::ranges::input_range auto&& r) {
        assign(std::ranges::begin(r),std::ranges::end(r));
    }
    void resize(int n, ll x = 0) {
        if (n < 0) std::abort();
        if (n < size()) erase_range(n,size());
        else if (n > size()) join(ImplicitTreap(n-size(),x));
    }
    iterator insert(const_iterator pos, ll x) {
        int k = position(pos);
        insert(k,x);
        return {this,k};
    }
    iterator insert(const_iterator pos, ImplicitTreap&& other) {
        int k = position(pos);
        insert(k,std::move(other));
        return {this,k};
    }
    iterator insert(const_iterator pos, int n, ll x) {
        if (n < 0) std::abort();
        check_room(n);
        return insert(pos,ImplicitTreap(n,x));
    }
    template<std::input_iterator I, std::sentinel_for<I> S>
    iterator insert(const_iterator pos, I first, S last) {
        return insert(pos,ImplicitTreap(first,last));
    }
    iterator insert(const_iterator pos, std::initializer_list<ll> v) {
        return insert(pos,v.begin(),v.end());
    }
    iterator insert_range(const_iterator pos, std::ranges::input_range auto&& r) {
        return insert(pos,std::ranges::begin(r),std::ranges::end(r));
    }
    void prepend_range(std::ranges::input_range auto&& r) { insert_range(begin(),r); }
    void append_range(std::ranges::input_range auto&& r) { insert_range(end(),r); }
    iterator emplace(const_iterator pos, ll x = 0) { return insert(pos,x); }
    reference emplace_back(ll x = 0) { push_back(x); return back(); }
    reference emplace_front(ll x = 0) { push_front(x); return front(); }
    iterator erase(const_iterator pos) {
        int k = position(pos);
        erase(k);
        return {this,k};
    }
    iterator erase(const_iterator first, const_iterator last) {
        int k = position(first);
        erase_range(k,position(last));
        return {this,k};
    }
    ll extract(const_iterator pos) { return extract(position(pos)); }
    pair<ImplicitTreap, ImplicitTreap> split(const_iterator pos) {
        return split_at(position(pos));
    }
    ImplicitTreap extract_range(const_iterator first, const_iterator last) {
        return extract_range(position(first),position(last));
    }
    void range_add(const_iterator first, const_iterator last, ll x) {
        range_add(position(first),position(last),x);
    }
    void range_reverse(const_iterator first, const_iterator last) {
        range_reverse(position(first),position(last));
    }
    ll range_sum(const_iterator first, const_iterator last) const {
        return range_sum(position(first),position(last));
    }
    void reverse() { range_reverse(0,size()); }
    template<class Compare = std::less<>>
    void sort(Compare cmp = {}) {
        auto v = to_vector();
        std::sort(v.begin(),v.end(),cmp);
        build(v);
    }
    void splice(const_iterator pos, ImplicitTreap& src, const_iterator first, const_iterator last) {
        int k = position(pos), l = src.position(first), r = src.position(last);
        src.check_range(l,r);
        if (l == r) return;
        if (this == &src) {
            if (l <= k && k <= r) return;
            if (r < k) k -= r-l;
        } else check_room(r-l);
        insert(k,src.extract_range(l,r));
    }
    void splice(const_iterator pos, ImplicitTreap& src, const_iterator it) {
        src.check_pos(src.position(it));
        splice(pos,src,it,it+1);
    }
    void splice(const_iterator pos, ImplicitTreap& src) { insert(pos,std::move(src)); }
    template<class Pred>
    friend int erase_if(ImplicitTreap& tr, Pred pred) {
        auto v = tr.to_vector();
        int removed = int(std::erase_if(v,std::move(pred)));
        if (removed) tr.build(v);
        return removed;
    }
    friend int erase(ImplicitTreap& tr, ll x) {
        return erase_if(tr,[x](ll v){ return v == x; });
    }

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
非 const の tr[i], at, front, back, *it は書き込みで和を更新する代理参照。値の保存には ll x=tr[i] または get(i)。
長さ・順序が変わる操作、再構築、交換後はイテレータ・代理参照を取り直す。走査しながら消すときは it=tr.erase(it)。
双方向イテレータ。範囲 for は読み取りが for(ll x:tr)、書き換えが for(auto&& x:tr)。全走査 O(N)、各書き込み期待 O(log N)。
root と Node* 版の split, merge は低水準操作。結果の各木を必ず一つの所有者だけに持たせる。
高さに依存する計算量は乱択優先度での期待値。N は列長、M は相手の列長、K は消す要素数。

使える関数一覧
ImplicitTreap tr(v); tr.build(v);           // 配列から O(N) で構築。再構築時は旧ノードの解放時間も必要
ImplicitTreap tr{1,2,3};                    // 初期化リスト。tr(n,x) は x を n 個、tr(first,last) は範囲から O(N)
tr.begin(); tr.end(); tr.rbegin(); tr.rend(); // 双方向。cbegin/cend/crbegin/crend も可。イテレータの差は O(1)
auto it=tr.begin()+k;                       // 移動先を指定 O(1)。最初の参照と it[d] は期待 O(log N)
tr[i]=x; tr.at(i)+=x; *it=x;                // 代入・複合代入で部分和も更新 各期待 O(log N)
tr.insert(it,x); tr.emplace(it,x);          // 挿入した位置を返す。emplace_front/back(x) は代理参照 各期待 O(log N)
tr.insert(it,first,last); tr.insert(it,n,x); // 複数挿入。insert(it,{1,2}) も可 期待 O(K+log(N+1))
tr.insert_range(it,v); tr.append_range(v); tr.prepend_range(v); // 範囲を指定位置・末尾・先頭に挿入 期待 O(K+log(N+1))
tr.erase(it); tr.erase(first,last);         // 削除直後のイテレータを返す 期待 O(K+log(N+1))
erase(tr,x); erase_if(tr,pred);             // 値・条件で削除して削除数を返す O(N)
tr.assign(n,x); tr.assign(first,last); tr.assign_range(v); // 列を置換 O(N+K)
tr.resize(n,x); tr.swap(t);                 // 長さを変更。追加分の既定値は 0。期待 O(長さの差+log(N+1))。交換 O(1)
tr.reverse(); tr.sort(); tr.sort(greater<>()); // 全反転 O(1)、比較順に整列 O(N log N)
tr.splice(it,t,first,last);                 // t の範囲を it の直前へ移動。t 全体・1 要素の指定も可 期待 O(log(N+M+1))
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
tr.range_sum(first,last);                  // 区間加算・反転・和・切り出し・split・extract はイテレータ指定も可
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
auto it=b.insert(b.begin()+1,10);
*it+=2;
b[0]=1;
assert(b.total_sum()==27);
it=b.erase(it);
assert(*it==7 && accumulate(b.begin(),b.end(),0LL)==15);
*/
