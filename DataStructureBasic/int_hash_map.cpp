template<std::integral Key,class T>
class IntHashMap{
    static_assert(sizeof(Key)<=sizeof(std::uint64_t));
    static_assert(std::is_nothrow_move_constructible_v<T>);
    using Entry=std::pair<Key,T>;
    using Slot=std::optional<Entry>;
    std::vector<Slot> slots_;
    std::size_t size_=0;
    std::uint64_t seed_;

    static std::uint64_t mix(std::uint64_t x){
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    std::size_t position(Key key,std::size_t mask)const{
        return mix(static_cast<std::uint64_t>(key)+seed_)&mask;
    }
    std::size_t locate(Key key)const{
        const auto mask=slots_.size()-1;
        auto i=position(key,mask);
        while(slots_[i]&&slots_[i]->first!=key)i=(i+1)&mask;
        return i;
    }

public:
    explicit IntHashMap(std::size_t expected=0,
        std::uint64_t seed=std::chrono::steady_clock::now().time_since_epoch().count())
        :slots_(8),seed_(seed){reserve(expected);}

    std::size_t size()const{return size_;}
    bool empty()const{return size_==0;}

    void reserve(std::size_t expected){
        auto capacity=slots_.size();
        while(capacity/2<expected){
            if(capacity>slots_.max_size()/2)std::abort();
            capacity*=2;
        }
        if(capacity==slots_.size())return;
        std::vector<Slot> next(capacity);
        for(auto& cell:slots_)if(cell){
            const auto mask=capacity-1;
            auto i=position(cell->first,mask);
            while(next[i])i=(i+1)&mask;
            next[i].emplace(std::move(*cell));
        }
        slots_.swap(next);
    }
    void clear(){
        for(auto& slot:slots_)slot.reset();
        size_=0;
    }

    const T* find(Key key)const{
        const auto& slot=slots_[locate(key)];
        return slot?&slot->second:nullptr;
    }
    T* find(Key key){
        auto& slot=slots_[locate(key)];
        return slot?&slot->second:nullptr;
    }
    bool contains(Key key)const{return find(key)!=nullptr;}
    T& operator[](Key key) requires std::default_initializable<T>{
        auto i=locate(key);
        if(!slots_[i]){
            if(size_==slots_.size()/2){
                reserve(size_+1);
                i=locate(key);
            }
            slots_[i].emplace(std::piecewise_construct,std::forward_as_tuple(key),std::tuple<>{});
            ++size_;
        }
        return slots_[i]->second;
    }
    bool insert_or_assign(Key key,T value){
        auto i=locate(key);
        if(slots_[i]){
            slots_[i]->second=std::move(value);
            return false;
        }
        if(size_==slots_.size()/2){
            reserve(size_+1);
            i=locate(key);
        }
        slots_[i].emplace(key,std::move(value));
        ++size_;
        return true;
    }
    bool erase(Key key){
        auto hole=locate(key);
        if(!slots_[hole])return false;
        const auto mask=slots_.size()-1;
        slots_[hole].reset();
        for(auto i=(hole+1)&mask;slots_[i];i=(i+1)&mask){
            const auto start=position(slots_[i]->first,mask);
            if(((i-start)&mask)<=((hole-start)&mask))continue;
            slots_[hole].emplace(std::move(*slots_[i]));
            slots_[i].reset();
            hole=i;
        }
        --size_;
        return true;
    }
};

/*
細かい注意点
Keyは64ビット以下の整数型。Tは例外を投げずにムーブ構築できる型。operator[]にはTの既定構築も必要。
空のスロットを用いるため、Keyの全ての値を登録できる。欠けたキーを挿入せずに調べる場合はfindを使う。
findとoperator[]で得たアドレスや参照は、再配置・削除・clearで無効になることがある。
ハッシュが十分に分散するときの期待・償却計算量を記載。偏りの大きい入力では1回O(N)になり得る。
容量を拡張した挿入でだけ、キーの位置を探し直す。

使える関数一覧
IntHashMap<Key,T> mp(expected=0,seed省略可);  // 事前確保して構築 O(expected+1)
mp.size();                   // size_t: 登録数 O(1)
mp.empty();                  // bool: 空か O(1)
mp.reserve(expected);        // expected件まで保持できる容量を確保。再配置時O(expected+N+1)
mp.clear();                  // 全件削除。容量分の走査
mp.find(key);                // T* / const T*: 未登録ならnullptr 期待O(1)
mp.contains(key);            // bool: 登録済みか 期待O(1)
mp[key];                     // T&: 未登録ならT{}を入れる 期待償却O(1)
mp.insert_or_assign(key,v);  // bool: 新規追加ならtrue 期待償却O(1)
mp.erase(key);               // bool: 削除できたらtrue 期待O(1)

基本の関数
IntHashMap<ll,ll> frequency(100);
++frequency[-5];
++frequency[-5];
const ll* count=frequency.find(-5);
if(!count||*count!=2||frequency.contains(0))std::abort();
*/
