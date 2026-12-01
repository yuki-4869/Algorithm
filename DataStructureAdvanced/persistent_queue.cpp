template<class T>
class PersistentQueue {
public:
    class Version {
        friend class PersistentQueue;
        int tail_ = -1;
        int length_ = 0;
        Version(int tail, int length) : tail_(tail), length_(length) {}
    public:
        Version() = default;
    };

    explicit PersistentQueue(int max_pushes)
        : capacity_(max_pushes) {
        if (capacity_ < 0) std::abort();
        values_.reserve(capacity_);
        offsets_.reserve(capacity_);
    }

    int size(Version version) const { return version.length_; }
    bool empty(Version version) const { return version.length_ == 0; }

    Version push(Version version, T value) {
        const int last = static_cast<int>(values_.size());
        if (last == capacity_) std::abort();
        if (last==linear_prefix_ && version.tail_==last-1 && version.length_==last) {
            values_.push_back(std::move(value));
            ++linear_prefix_;
            return Version(last,last+1);
        }
        const int levels=std::bit_width(static_cast<unsigned>(version.length_));
        const auto start=ancestors_.size();
        if (static_cast<std::size_t>(levels)>ancestors_.max_size()-start)std::abort();
        const auto needed=start+levels;
        if(needed>ancestors_.capacity()){
            const auto growth=2*std::min(ancestors_.capacity(),ancestors_.max_size()/2);
            ancestors_.reserve(std::max(needed,growth));
        }
        values_.push_back(std::move(value));
        offsets_.push_back(start);
        int parent = version.tail_;
        for (int k=0;k<levels;++k){
            ancestors_.push_back(parent);
            if(k+1<levels)parent=ancestor(parent,k);
        }
        return Version(last,version.length_+1);
    }

    Version pop(Version version) const {
        if (empty(version)) std::abort();
        if (version.length_ == 1) return {};
        return Version(version.tail_,version.length_-1);
    }

    T front(Version version) const {
        if (empty(version)) std::abort();
        int node=version.tail_;
        if (node<linear_prefix_) return values_[node-version.length_+1];
        for(unsigned distance=version.length_-1;distance;distance&=distance-1){
            node=ancestor(node,std::countr_zero(distance));
        }
        return values_[node];
    }

private:
    int ancestor(int node, int k) const {
        if (node<linear_prefix_) return node-(1<<k);
        return ancestors_[offsets_[node-linear_prefix_]+k];
    }

    int capacity_;
    int linear_prefix_ = 0;
    std::vector<T> values_;
    std::vector<std::size_t> offsets_;
    std::vector<int> ancestors_;
};

/*
細かい注意点
Version{}は空の版。push・popの返り値は新しい版で、元の版は再利用できる。
空版を除き、同じPersistentQueueが発行した版を渡す。Pは全版を通したpush回数の上限。
front・popは空版に使えない。frontはTをコピーして返す。計算量はTの操作をO(1)とした場合。
pushは追加前、frontは照会時の長さをLとする。最新の版に追加だけを続ける間は祖先表を使わずO(1)。
それ以降のpushはbit_width(L)個の祖先を保存し、累計でO(実行したpush回数+sum(bit_width(L)))。

使える関数一覧
PersistentQueue<T> q(P); // P要素とP個の祖先表オフセットの記憶域を予約する
PersistentQueue<T>::Version v{}; // 空版 O(1)
q.push(v,x);             // Version: xを末尾に追加した版 償却O(1+bit_width(L))
q.front(v);              // T: 先頭要素 O(1+popcount(L-1))
q.pop(v);                // Version: 先頭を取り除いた版 O(1)
q.size(v);               // int: 要素数 O(1)
q.empty(v);              // bool: 空かどうか O(1)

基本の関数
PersistentQueue<int> q(3);
PersistentQueue<int>::Version empty;
auto a=q.push(empty,10);
auto b=q.push(a,20);
auto c=q.pop(b);
if(q.front(a)!=10 || q.front(b)!=10 || q.front(c)!=20)std::abort();
*/
