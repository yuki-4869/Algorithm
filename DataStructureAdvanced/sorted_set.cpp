template<class T=long long, class Compare=std::less<>>
class SortedSet {
    template<class, class> friend class SortedSet;
    static constexpr int fan = 16;
    static constexpr int cap = std::clamp(int(1024 / sizeof(T)), 16, 256);
    static constexpr bool cache = std::is_arithmetic_v<T>;
    using Fence = std::conditional_t<cache, T, const T*>;
    struct Item {
        T key;
        Item(const T& x) : key(x) {}
        Item(T&& x) : key(std::move(x)) {}
    };
    struct Node {
        int height;
        explicit Node(int h) : height(h) {}
        virtual ~Node() = default;
    };
    using Ptr = std::unique_ptr<Node>;
    struct Leaf : Node {
        vector<Item> items;
        Leaf *prev = nullptr, *next = nullptr;
        Leaf() : Node(0) {}
    };
    struct Branch : Node {
        Fence last[fan+1];
        int pref[fan+2]{};
        vector<Ptr> child;
        explicit Branch(int h) : Node(h) { child.reserve(fan+1); }
        int degree() const { return int(child.size()); }
        const T& key(int i) const {
            if constexpr (cache) return last[i];
            else return *last[i];
        }
    };
    struct Step { Branch* node; int index; };
    using Path = std::array<Step, std::numeric_limits<int>::digits / 3 + 1>;
    [[no_unique_address]] Compare cmp_;
    Ptr root_;
    Leaf *first_ = nullptr, *last_ = nullptr;
    int n_ = 0;

    static Fence high(Node* t) {
        if (t->height) {
            auto* a = static_cast<Branch*>(t);
            return a->last[a->degree()-1];
        }
        const auto& x = static_cast<Leaf*>(t)->items.back().key;
        if constexpr (cache) return x;
        else return std::addressof(x);
    }
    static int weight(Node* t) {
        if (!t->height) return int(static_cast<Leaf*>(t)->items.size());
        auto* a = static_cast<Branch*>(t);
        return a->pref[a->degree()];
    }
    static void rebuild(Branch* a) {
        std::fill_n(a->pref, fan+2, 0);
        for (int i = 0; i < a->degree(); ++i) {
            Node* t = a->child[i].get();
            a->pref[i+1] = a->pref[i] + weight(t);
            a->last[i] = high(t);
        }
    }
    void adjust(const Path& path, Node* t, int delta) {
        while (t != root_.get()) {
            auto [a, i] = path[t->height];
            a->last[i] = high(t);
            for (int j = 1; j <= fan; ++j) a->pref[j] += (j > i) * delta;
            t = a;
        }
    }
    template<class V>
    static void move_tail(V& a, int i, V& b) {
        b.insert(b.end(), std::make_move_iterator(a.begin()+i), std::make_move_iterator(a.end()));
        a.erase(a.begin()+i, a.end());
    }
    void link_after(Leaf* left, Leaf* right) {
        right->prev = left;
        right->next = left ? left->next : nullptr;
        if (left) left->next = right;
        else first_ = right;
        if (right->next) right->next->prev = right;
        else last_ = right;
    }
    void grow(const Path& path, Node* t, Ptr right) {
        while (t != root_.get()) {
            auto [a, i] = path[t->height];
            a->child.insert(a->child.begin()+i+1, std::move(right));
            if (a->degree() <= fan) {
                rebuild(a);
                adjust(path, a, 1);
                return;
            }
            auto b = std::make_unique<Branch>(a->height);
            move_tail(a->child, fan/2, b->child);
            rebuild(a);
            rebuild(b.get());
            right = std::move(b);
            t = a;
        }
        auto top = std::make_unique<Branch>(t->height+1);
        top->child.push_back(std::move(root_));
        top->child.push_back(std::move(right));
        rebuild(top.get());
        root_ = std::move(top);
    }
    template<class V>
    static bool balance(V& a, V& b, int limit) {
        int n = int(a.size()), m = int(b.size());
        if (n+m <= limit) {
            move_tail(b, 0, a);
            return true;
        }
        int k = (n+m)/2;
        if (n < k) {
            a.insert(a.end(), std::make_move_iterator(b.begin()), std::make_move_iterator(b.begin()+k-n));
            b.erase(b.begin(), b.begin()+k-n);
        } else {
            b.insert(b.begin(), std::make_move_iterator(a.begin()+k), std::make_move_iterator(a.end()));
            a.erase(a.begin()+k, a.end());
        }
        return false;
    }
    void shrink(const Path& path, Node* t, int delta) {
        while (t != root_.get()) {
            auto [a, i] = path[t->height];
            int j = i > 0 ? i-1 : 0;
            Node *x = a->child[j].get(), *y = a->child[j+1].get();
            bool joined;
            if (t->height == 0) {
                auto *l = static_cast<Leaf*>(x), *r = static_cast<Leaf*>(y);
                joined = balance(l->items, r->items, cap);
                if (joined) {
                    l->next = r->next;
                    if (l->next) l->next->prev = l;
                    else last_ = l;
                }
            } else {
                auto *l = static_cast<Branch*>(x), *r = static_cast<Branch*>(y);
                joined = balance(l->child, r->child, fan);
                rebuild(l);
                if (!joined) rebuild(r);
            }
            if (joined) a->child.erase(a->child.begin()+j+1);
            rebuild(a);
            if (a->degree() >= fan/2) {
                adjust(path, a, delta);
                return;
            }
            t = a;
        }
        auto* top = static_cast<Branch*>(t);
        if (top->degree() == 1) {
            Ptr only = std::move(top->child[0]);
            root_ = std::move(only);
        }
    }
    void pack_from(size_t len, auto fill_leaf) {
        if (len > INT_MAX) std::abort();
        clear();
        n_ = int(len);
        if (!n_) return;
        vector<Ptr> level;
        int blocks = 1 + (n_-1)/cap;
        level.reserve(blocks);
        for (int i=0; i<blocks; ++i) {
            auto leaf = std::make_unique<Leaf>();
            int l = int(1LL*n_*i/blocks), r = int(1LL*n_*(i+1)/blocks);
            fill_leaf(leaf->items,l,r);
            link_after(last_, leaf.get());
            level.push_back(std::move(leaf));
        }
        while (level.size() > 1) {
            int n = int(level.size()), groups = 1+(n-1)/fan;
            for (int i=0; i<groups; ++i) {
                int l = int(1LL*n*i/groups), r = int(1LL*n*(i+1)/groups);
                auto b = std::make_unique<Branch>(level[l]->height+1);
                for (int j=l; j<r; ++j) b->child.push_back(std::move(level[j]));
                rebuild(b.get());
                level[i] = std::move(b);
            }
            level.resize(groups);
        }
        root_ = std::move(level[0]);
    }
    void pack(vector<Item>& v) {
        pack_from(v.size(), [&](vector<Item>& dest, int l, int r) {
            if (v.capacity() <= cap) dest.swap(v);
            else {
                dest.reserve(std::min(cap,n_));
                dest.insert(dest.end(), std::make_move_iterator(v.begin()+l),
                            std::make_move_iterator(v.begin()+r));
            }
        });
    }

public:
    using key_type = T;
    using value_type = T;
    using key_compare = Compare;
    using value_compare = Compare;
    using size_type = int;
    using difference_type = int;

    class iterator {
        friend class SortedSet;
        const SortedSet* owner_ = nullptr;
        Leaf* leaf_ = nullptr;
        int pos_ = 0, rank_ = 0;
        iterator(const SortedSet* s, Leaf* b, int j, int k) : owner_(s), leaf_(b), pos_(j), rank_(k) {}
    public:
        using value_type = T;
        using difference_type = int;
        using reference = const T&;
        using pointer = const T*;
        using iterator_category = std::bidirectional_iterator_tag;
        iterator() = default;
        reference operator*() const { return leaf_->items[pos_].key; }
        pointer operator->() const { return std::addressof(**this); }
        bool operator==(const iterator& b) const { return owner_ == b.owner_ && rank_ == b.rank_; }
        auto operator<=>(const iterator& b) const { return rank_ <=> b.rank_; }
        int operator-(const iterator& b) const { return rank_ - b.rank_; }
        iterator& operator++() {
            ++rank_;
            if (++pos_ == int(leaf_->items.size())) {
                leaf_ = leaf_->next;
                pos_ = 0;
            }
            return *this;
        }
        iterator& operator--() {
            --rank_;
            if (pos_ == 0) {
                leaf_ = leaf_ ? leaf_->prev : owner_->last_;
                pos_ = int(leaf_->items.size());
            }
            --pos_;
            return *this;
        }
        iterator operator++(int) { auto old = *this; ++*this; return old; }
        iterator operator--(int) { auto old = *this; --*this; return old; }
        iterator& operator+=(int d) {
            if (d < -rank_ || d > owner_->n_ - rank_) std::abort();
            if (leaf_ && d >= -pos_ && d < int(leaf_->items.size())-pos_) {
                pos_ += d;
                rank_ += d;
            } else *this = owner_->nth(rank_+d);
            return *this;
        }
        iterator& operator-=(int d) {
            if (d == INT_MIN) std::abort();
            return *this += -d;
        }
        iterator operator+(int d) const { auto t = *this; return t += d; }
        iterator operator-(int d) const { auto t = *this; return t -= d; }
        friend iterator operator+(int d, iterator t) { return t += d; }
        reference operator[](int d) const { return *(*this+d); }
    };
    using const_iterator = iterator;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = reverse_iterator;

private:
    static int boundary(int len, auto pred) {
        int i = 0;
        while (len > 1) {
            int k = len/2;
            if (pred(i+k-1)) i += k;
            len -= k;
        }
        return i + (len && pred(i));
    }
    template<class Pred>
    iterator search(Pred pred, Path* path = nullptr) const {
        if (!root_) return end();
        Node* t = root_.get();
        int rank = 0;
        while (t->height) {
            auto* a = static_cast<Branch*>(t);
            int i = boundary(a->degree()-1, [&](int j){ return pred(a->key(j)); });
            if (path) (*path)[a->height-1] = {a,i};
            rank += a->pref[i];
            t = a->child[i].get();
        }
        auto* b = static_cast<Leaf*>(t);
        int j = boundary(int(b->items.size()), [&](int i){ return pred(b->items[i].key); });
        if (j == int(b->items.size())) return end();
        return {this, b, j, rank+j};
    }
    void edge_path(Path& path, bool right) const {
        Node* t = root_.get();
        while (t->height) {
            auto* a = static_cast<Branch*>(t);
            int i = right ? a->degree()-1 : 0;
            path[a->height-1] = {a,i};
            t = a->child[i].get();
        }
    }
    iterator locate(int k, Path* path) const {
        Node* t = root_.get();
        int j = k;
        while (t->height) {
            auto* a = static_cast<Branch*>(t);
            int i = boundary(a->degree()-1, [&](int x){ return a->pref[x+1] <= j; });
            if (path) (*path)[a->height-1] = {a,i};
            j -= a->pref[i];
            t = a->child[i].get();
        }
        return {this, static_cast<Leaf*>(t), j, k};
    }
    iterator put(iterator it, const Path& path, T&& x) {
        if (n_ == INT_MAX) std::abort();
        if (!root_) {
            auto leaf = std::make_unique<Leaf>();
            link_after(nullptr, leaf.get());
            root_ = std::move(leaf);
        }
        auto* b = it.leaf_ ? it.leaf_ : last_;
        int j = it.leaf_ ? it.pos_ : int(b->items.size());
        ++n_;
        if (int(b->items.size()) < cap) {
            b->items.insert(b->items.begin()+j, Item{std::move(x)});
            adjust(path, b, 1);
            return {this, b, j, it.rank_};
        }
        auto right = std::make_unique<Leaf>();
        right->items.reserve(cap);
        int pivot = j == cap ? cap - cap/4 : (j == 0 ? cap/4 : cap/2);
        move_tail(b->items, pivot, right->items);
        link_after(b, right.get());
        Leaf* target = b;
        if (j >= pivot) {
            target = right.get();
            j -= pivot;
        }
        target->items.insert(target->items.begin()+j, Item{std::move(x)});
        grow(path, b, std::move(right));
        return {this, target, j, it.rank_};
    }
    void cut(iterator it, const Path& path, int m) {
        auto* b = it.leaf_;
        auto from = b->items.begin() + it.pos_;
        b->items.erase(from, from+m);
        n_ -= m;
        if (!n_) clear();
        else if (b != root_.get() && int(b->items.size()) < cap/4) shrink(path, b, -m);
        else adjust(path, b, -m);
    }
    void check(iterator it, bool allow_end) const {
        if (it.owner_ != this || it.rank_ < 0 || it.rank_ > n_ || (!allow_end && it.rank_ == n_)) std::abort();
    }
    void swap_data(SortedSet& b) noexcept {
        root_.swap(b.root_);
        std::swap(first_,b.first_);
        std::swap(last_,b.last_);
        std::swap(n_,b.n_);
    }
    template<std::input_iterator I, std::sentinel_for<I> S>
    void init(I first, S last) {
        if constexpr (std::contiguous_iterator<I> && std::same_as<I,S> &&
                      std::same_as<T,std::iter_value_t<I>> && std::is_trivially_copyable_v<T> && std::is_copy_constructible_v<T>) {
            if (std::adjacent_find(first,last,std::not_fn(std::cref(cmp_))) == last) {
                pack_from(last-first, [&](vector<Item>& dest, int l, int r) {
                    dest.reserve(std::min(cap,n_));
                    dest.insert(dest.end(),first+l,first+r);
                });
                return;
            }
        }
        vector<Item> v;
        if constexpr (std::sized_sentinel_for<S,I>) v.reserve(last-first);
        for (; first != last; ++first) v.push_back({T(*first)});
        auto less_item = [&](const Item& x, const Item& y){ return cmp_(x.key,y.key); };
        if (!std::is_sorted(v.begin(),v.end(),less_item)) std::sort(v.begin(),v.end(),less_item);
        auto eq = [&](const Item& x, const Item& y){ return !cmp_(x.key,y.key) && !cmp_(y.key,x.key); };
        v.erase(std::unique(v.begin(),v.end(),eq),v.end());
        pack(v);
    }

public:
    SortedSet() : cmp_() {}
    explicit SortedSet(Compare cmp) : cmp_(std::move(cmp)) {}
    template<std::input_iterator I, std::sentinel_for<I> S>
    SortedSet(I first, S last, Compare cmp = {}) : cmp_(std::move(cmp)) { init(first,last); }
    template<std::ranges::input_range R>
        requires (!std::same_as<std::remove_cvref_t<R>, SortedSet>)
    explicit SortedSet(R&& r, Compare cmp = {}) : cmp_(std::move(cmp)) {
        init(std::ranges::begin(r), std::ranges::end(r));
    }
    SortedSet(std::initializer_list<T> v, Compare cmp = {}) : SortedSet(v.begin(), v.end(), std::move(cmp)) {}
    SortedSet(const SortedSet& b) : SortedSet(b.begin(), b.end(), b.cmp_) {}
    SortedSet(SortedSet&& b) noexcept(std::is_nothrow_move_constructible_v<Compare>)
        : cmp_(std::move(b.cmp_)) { swap_data(b); }
    SortedSet& operator=(SortedSet b) noexcept(std::is_nothrow_swappable_v<Compare>) {
        swap(b);
        return *this;
    }
    void swap(SortedSet& b) noexcept(std::is_nothrow_swappable_v<Compare>) {
        using std::swap;
        swap(cmp_, b.cmp_);
        swap_data(b);
    }
    friend void swap(SortedSet& a, SortedSet& b) noexcept(noexcept(a.swap(b))) { a.swap(b); }
    int size() const { return n_; }
    bool empty() const { return n_ == 0; }
    void clear() {
        root_.reset();
        first_ = last_ = nullptr;
        n_ = 0;
    }
    Compare key_comp() const { return cmp_; }
    Compare value_comp() const { return cmp_; }
    iterator begin() const { return {this,first_,0,0}; }
    iterator end() const { return {this,nullptr,0,n_}; }
    iterator cbegin() const { return begin(); }
    iterator cend() const { return end(); }
    reverse_iterator rbegin() const { return reverse_iterator(end()); }
    reverse_iterator rend() const { return reverse_iterator(begin()); }
    reverse_iterator crbegin() const { return rbegin(); }
    reverse_iterator crend() const { return rend(); }
    bool operator==(const SortedSet& b) const {
        return size() == b.size() && std::equal(begin(),end(),b.begin());
    }
    const T& front() const {
        if (empty()) std::abort();
        return first_->items.front().key;
    }
    const T& back() const {
        if (empty()) std::abort();
        return last_->items.back().key;
    }
    iterator nth(int k) const {
        if (k < 0 || k > n_) std::abort();
        return k == n_ ? end() : locate(k, nullptr);
    }
    const T& operator[](int k) const {
        if (k < 0 || k >= n_) std::abort();
        return *locate(k,nullptr);
    }
    const T& kth(int k) const { return (*this)[k]; }
    iterator partition_point(auto pred) const { return search(std::move(pred)); }
    iterator lower_bound(const T& x) const {
        return search([&](const T& e){ return cmp_(e,x); });
    }
    iterator upper_bound(const T& x) const {
        return search([&](const T& e){ return !cmp_(x,e); });
    }
    pair<iterator,iterator> equal_range(const T& x) const {
        auto l = lower_bound(x), r = l;
        if (r != end() && !cmp_(x,*r)) ++r;
        return {l,r};
    }
    iterator find(const T& x) const {
        auto it = lower_bound(x);
        return it != end() && !cmp_(x,*it) ? it : end();
    }
    bool contains(const T& x) const { return find(x) != end(); }
    int count(const T& x) const { return int(contains(x)); }
    int count_less(const T& x) const { return lower_bound(x).rank_; }
    int count_leq(const T& x) const { return upper_bound(x).rank_; }
    int order_of_key(const T& x) const { return count_less(x); }
    int count_geq(const T& x) const { return n_ - count_less(x); }
    int count_greater(const T& x) const { return n_ - count_leq(x); }

    pair<iterator,bool> insert(T&& x) {
        Path path;
        if (last_ && cmp_(back(),x)) {
            edge_path(path,true);
            return {put(end(),path,std::move(x)),true};
        }
        if (first_ && cmp_(x,front())) {
            edge_path(path,false);
            return {put(begin(),path,std::move(x)),true};
        }
        auto it = search([&](const T& e){ return cmp_(e,x); }, &path);
        if (it != end() && !cmp_(x,*it)) return {it,false};
        return {put(it,path,std::move(x)),true};
    }
    pair<iterator,bool> insert(const T& x) { return insert(T(x)); }
    iterator insert(iterator hint, T x) {
        check(hint,true);
        if (hint != end() && !cmp_(x,*hint)) {
            if (!cmp_(*hint,x)) return hint;
            return insert(std::move(x)).first;
        }
        if (hint != begin()) {
            auto before = std::prev(hint);
            if (!cmp_(*before,x)) {
                if (!cmp_(x,*before)) return before;
                return insert(std::move(x)).first;
            }
        }
        Path path;
        if (n_) {
            if (hint == end() || hint == begin()) edge_path(path, hint == end());
            else locate(hint.rank_,&path);
        }
        return put(hint,path,std::move(x));
    }
    auto emplace(auto&&... args) { return insert(T(std::forward<decltype(args)>(args)...)); }
    iterator emplace_hint(iterator hint, auto&&... args) {
        return insert(hint, T(std::forward<decltype(args)>(args)...));
    }
    template<std::input_iterator I, std::sentinel_for<I> S>
    void insert(I first, S last) {
        for (; first != last; ++first) insert(*first);
    }
    void insert_range(std::ranges::input_range auto&& r) {
        insert(std::ranges::begin(r),std::ranges::end(r));
    }
    void insert(std::initializer_list<T> v) { insert(v.begin(),v.end()); }

    int erase(const T& x) {
        Path path;
        if (first_ && !cmp_(front(),x)) {
            if (cmp_(x,front())) return 0;
            edge_path(path,false);
            cut(begin(),path,1);
            return 1;
        }
        if (last_ && !cmp_(x,back())) {
            if (cmp_(back(),x)) return 0;
            edge_path(path,true);
            cut(std::prev(end()),path,1);
            return 1;
        }
        auto it = search([&](const T& e){ return cmp_(e,x); }, &path);
        if (it == end() || cmp_(x,*it)) return 0;
        cut(it,path,1);
        return 1;
    }
    iterator erase(iterator pos) {
        check(pos,false);
        Path path;
        locate(pos.rank_,&path);
        cut(pos,path,1);
        return nth(pos.rank_);
    }
    iterator erase(iterator first, iterator last) {
        check(first,true);
        check(last,true);
        if (first > last) std::abort();
        int k = first.rank_, len = last-first;
        if (len == n_) {
            clear();
            return end();
        }
        while (len) {
            Path path;
            auto it = locate(k,&path);
            int m = std::min(len,int(it.leaf_->items.size())-it.pos_);
            cut(it,path,m);
            len -= m;
        }
        return nth(k);
    }
    T erase_kth(int k) {
        if (k < 0 || k >= n_) std::abort();
        Path path;
        auto it = locate(k,&path);
        T x = std::move(it.leaf_->items[it.pos_].key);
        cut(it,path,1);
        return x;
    }
    void erase_at(int k) { (void)erase_kth(k); }
    T extract(iterator pos) {
        check(pos,false);
        return erase_kth(pos.rank_);
    }
    template<class Pred>
    friend int erase_if(SortedSet& s, Pred pred) {
        int old = s.n_;
        vector<Item> keep;
        for (Leaf* b = s.first_; b; b = b->next) {
            for (auto& e : b->items)
                if (!std::invoke(pred,std::as_const(e.key))) keep.push_back(std::move(e));
        }
        s.pack(keep);
        return old-s.n_;
    }

    template<class C>
    void merge(SortedSet<T,C>& src) {
        if (src.empty()) return;
        bool exchanged = false;
        if constexpr (std::same_as<C,Compare>) {
            if (this == &src) return;
            if constexpr (std::is_empty_v<C>) {
                if (empty()) { swap_data(src); return; }
                if (n_ <= src.n_ / int(std::bit_width(unsigned(src.n_))+1)) {
                    swap_data(src);
                    exchanged = true;
                }
            }
        }
        using OtherItem = typename SortedSet<T,C>::Item;
        vector<OtherItem> keep;
        bool bulk = src.size() > n_ / int(std::bit_width(unsigned(n_))+1);
        if constexpr (!std::same_as<C,Compare> || !std::is_empty_v<C>) {
            if (bulk) {
                auto bad = [&](const T& a, const T& b){ return !cmp_(a,b); };
                bulk = std::adjacent_find(src.begin(),src.end(),bad) == src.end();
            }
        }
        if (!bulk) {
            for (auto* b = src.first_; b; b = b->next) {
                for (auto& e : b->items) {
                    auto [it,added] = insert(std::move(e.key));
                    if (added) continue;
                    if (exchanged) {
                        keep.push_back({extract(it)});
                        insert(std::move(e.key));
                    } else keep.push_back(std::move(e));
                }
            }
        } else {
            vector<Item> merged;
            merged.reserve(size_t(n_) + src.size());
            auto it = begin();
            auto advance_one = [&]{
                merged.push_back(std::move(it.leaf_->items[it.pos_]));
                ++it;
            };
            for (auto* b = src.first_; b; b = b->next) {
                for (auto& e : b->items) {
                    while (it != end() && cmp_(*it,e.key)) advance_one();
                    if (it != end() && !cmp_(e.key,*it)) keep.push_back(std::move(e));
                    else merged.push_back({std::move(e.key)});
                }
            }
            while (it != end()) advance_one();
            pack(merged);
        }
        src.pack(keep);
    }
    template<class C> void merge(SortedSet<T,C>&& src) { merge(src); }
    vector<T> to_vector() const { return vector<T>(begin(),end()); }
};
template<std::ranges::input_range R, class C=std::less<>>
    requires std::indirect_strict_weak_order<C, std::ranges::iterator_t<R>>
SortedSet(R&&, C = {}) -> SortedSet<std::ranges::range_value_t<R>, C>;
template<std::input_iterator I, std::sentinel_for<I> S, class C=std::less<>>
SortedSet(I, S, C = {}) -> SortedSet<std::iter_value_t<I>, C>;

/*
細かい注意点
tatyam さんの C++ 版 SortedSet の API とバケット管理を参考にした B+ 木。重複なし、順位は 0-indexed。
参考 https://github.com/tatyam-prime/SortedSet/blob/main/cpp/README.md
Compare は狭義弱順序。どちらも先に来ない 2 値を同一視。count_less なども Compare 順で数える。
要素数は INT_MAX 以下。kth は 0<=k<size()、nth は k==size() も可。front/back は非空で使用。
更新・併合・交換後は全イテレータと参照を取り直す。削除中の走査は it=s.erase(it) とする。
比較・移動等を O(1) とし、N は要素数、M は相手の要素数、K は操作対象の個数。

使える関数一覧
SortedSet<T,Compare> s;                     // 既定は long long と less<>。s(cmp) で比較関数を指定
SortedSet s(v); SortedSet s(first,last);    // 範囲から構築。整列済み O(N)、未整列 O(N log N)
s.size(); s.empty();                       // int: 要素数、bool: 空か O(1)
s.front(); s.back();                       // const T&: 比較順の先頭・末尾 O(1)
s[k]; s.kth(k); s.nth(k);                  // const T&: k 番目の値、nth は iterator O(log N)
s.begin(); s.end(); s.rbegin(); s.rend();  // 双方向。++、--、差は O(1)、it+k、it-k は O(log N)
s.lower_bound(x); s.upper_bound(x);        // iterator: 昇順では x 以上、x より大の先頭 O(log N)
s.equal_range(x);                          // pair<iterator,iterator>: 同値な範囲 O(log N)
s.find(x); s.contains(x); s.count(x);      // iterator または end、bool: 存在、int: 0 か 1 各 O(log N)
s.count_less(x); s.order_of_key(x);        // int: x より前の個数 O(log N)
s.count_leq(x); s.count_geq(x); s.count_greater(x); // int: 昇順では <=、>=、> の個数 O(log N)
s.partition_point(pred);                   // iterator: true が先頭に連続する条件で最初の false O(log N)
s.insert(x); s.emplace(args...);           // pair<iterator,bool>: 位置と新規挿入の成否 O(log N)
s.insert(hint,x); s.emplace_hint(hint,args...); // iterator: ヒント付き挿入 O(log N)
s.insert_range(v); s.insert(first,last);   // K 個を順に挿入 O(K log(N+K+1))
s.erase(x);                                // int: 削除数 0 または 1 O(log N)
s.erase(it); s.erase(first,last);          // iterator: 削除直後の位置。単体 O(log N)、範囲 O((K+1)log(N+1))
s.extract(it); s.erase_kth(k); s.erase_at(k); // T: 削除した値。erase_at は void O(log N)
erase_if(s,pred);                          // int: pred が真の値を全削除し、削除数を返す O(N)
s.merge(t);                                // t から移せる要素を併合。同値は t に残す。同じ無状態比較型で O(N+M)
s.to_vector(); s.clear();                  // vector<T> に変換、全削除 O(N)
s.swap(t); s.key_comp(); s.value_comp();   // 交換、比較関数の取得 O(1)

基本の関数
SortedSet<pll> ranking;
ranking.insert({-80,1});
ranking.insert({-95,2});
ranking.emplace(-80,3);
assert(ranking.kth(0).second==2);
assert(ranking.count_less({-80,3})==2);
SortedSet<ll> s{1,3,3,7}, t{2,3};
s.merge(t);
assert(s.size()==4 && t.size()==1 && t.front()==3);
assert(s.upper_bound(3)-s.begin()==3);
auto removed=s.erase_kth(1);
assert(removed==2 && s[1]==3);
*/
