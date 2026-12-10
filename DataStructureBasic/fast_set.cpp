class FastSet {
    int universe_,size_=0;
    vector<vector<uint64_t>> words_;

    void check(int x)const{if(x<0||x>=universe_)std::abort();}
    bool update(int x,bool add){
        check(x);
        const uint64_t initial=uint64_t(1)<<(x%64);
        if(bool(words_[0][x/64]&initial)==add)return false;
        size_+=add?1:-1;
        for(auto& level:words_){
            auto& word=level[x/64];
            const bool occupied=word!=0;
            word^=uint64_t(1)<<(x%64);
            if(occupied==(word!=0))break;
            x/=64;
        }
        return true;
    }
    template<bool Forward>
    int find(int x)const{
        for(size_t h=0;h<words_.size();++h){
            if(x<0||size_t(x/64)>=words_[h].size())break;
            const int block=x/64,offset=x%64;
            const uint64_t word=words_[h][block];
            const uint64_t available=Forward ? (word>>offset)<<offset : word&(UINT64_MAX>>(63-offset));
            if(available==0){
                x=Forward?block+1:block-1;
                continue;
            }
            auto select=[](uint64_t bits){
                if constexpr(Forward)return std::countr_zero(bits);
                else return 63-std::countl_zero(bits);
            };
            x=block*64+select(available);
            while(h>0)x=x*64+select(words_[--h][x]);
            return x;
        }
        return Forward?universe_:-1;
    }

public:
    explicit FastSet(int n=0):universe_(n){
        if(n<0)std::abort();
        for(size_t entries=n;entries;){
            const size_t blocks=(entries+63)/64;
            words_.emplace_back(blocks);
            if(blocks==1)break;
            entries=blocks;
        }
    }
    int universe_size()const{return universe_;}
    int size()const{return size_;}
    bool empty()const{return size_==0;}
    bool contains(int x)const{check(x);return (words_[0][x/64]>>(x%64))&1;}
    bool insert(int x){return update(x,true);}
    bool erase(int x){return update(x,false);}
    int next(int x)const{return x>=universe_?universe_:find<true>(max(x,0));}
    int prev(int x)const{return find<false>(min(x,universe_-1));}
};

/*
細かい注意点
値域は0..N-1の密な整数範囲。Nは非負のint。空集合で初期化する。
contains・insert・eraseは範囲内の値を渡す。next・prevの引数は範囲外でも可。
next・prevはともに指定値を含む。呼び出し計算量のD=1+log_64(N+1)。

使える関数一覧
FastSet s(N=0);       // 初期化 O(1+N/64)時間・64ビットワード
s.universe_size();   // int: 値域の大きさ O(1)
s.size(); s.empty(); // int: 要素数、bool: 空か O(1)
s.contains(x);       // bool: xが存在するか O(1)
s.insert(x);         // bool: 新規挿入したか O(D)
s.erase(x);          // bool: 実際に削除したか O(D)
s.next(x);           // int: x以上の最小要素、なければN O(D)
s.prev(x);           // int: x以下の最大要素、なければ-1 O(D)

基本の関数
FastSet s(200);
assert(s.insert(2)&&s.insert(120)&&!s.insert(2));
assert(s.next(3)==120&&s.prev(119)==2);
assert(s.erase(120)&&s.next(3)==200&&s.size()==1);
*/
