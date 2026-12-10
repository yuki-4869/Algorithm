template<class Count=mint,class Sequence>
vector<Count> distinct_subsequence_prefix_counts(const Sequence& a,size_t gap=1){
    if(gap==0)std::abort();
    using Key=typename Sequence::value_type;
    vector<Count> dp(a.size()+1);
    dp[0]=Count(1);
    const auto update=[&](size_t i,Count& previous){
        const Count take=dp[i+1>=gap?i+1-gap:0];
        dp[i+1]=dp[i]+take-previous;
        previous=take;
    };
    if constexpr(std::is_integral_v<Key>&&sizeof(Key)==1){
        std::array<Count,1u<<CHAR_BIT> last{};
        for(size_t i=0;i<a.size();++i)update(i,last[static_cast<unsigned char>(a[i])]);
    }else{
        std::unordered_map<Key,Count> last;
        last.reserve(a.size());
        for(size_t i=0;i<a.size();++i)update(i,last.try_emplace(a[i],Count{}).first->second);
    }
    for(auto& count:dp)count-=Count(1);
    return dp;
}

template<class Count=mint,class Sequence>
Count distinct_subsequence_count(const Sequence& a,size_t gap=1){
    if(gap!=1)return distinct_subsequence_prefix_counts<Count>(a,gap).back();
    Count total(1);
    const auto update=[&](Count& previous){
        const Count before=total;
        total=total+before-previous;
        previous=before;
    };
    using Key=typename Sequence::value_type;
    if constexpr(std::is_integral_v<Key>&&sizeof(Key)==1){
        std::array<Count,1u<<CHAR_BIT> last{};
        for(size_t i=0;i<a.size();++i)update(last[static_cast<unsigned char>(a[i])]);
    }else{
        std::unordered_map<Key,Count> last;
        for(size_t i=0;i<a.size();++i)update(last.try_emplace(a[i],Count{}).first->second);
    }
    return total-Count(1);
}

/*
細かい注意点
添字0始まり。vector・string・string_viewなど、要素をハッシュ化できる列を渡す。
空部分列を含めない。同じ要素列を生む選び方は1通りと数える。
gap>=1。選んだ添字の差はgap以上。連続した添字の選択を禁止する場合はgap=2。
Countは加減算と0,1の生成が可能な型。既定はmint。整数型のオーバーフローに注意。
1バイトの整数要素には配列で直前の値を管理する。

使える関数一覧
distinct_subsequence_prefix_counts<Count>(a,gap=1); // vector<Count>: 各接頭辞長の個数
distinct_subsequence_count<Count>(a,gap=1);         // Count: 列全体での個数
いずれも期待O(N)時間。gap=1の全体照会はバイト列で追加領域O(1)、一般の列でO(種類数)。他はO(N)。

基本の関数
string s="aba";
assert(distinct_subsequence_count(s)==6);
assert(distinct_subsequence_count(s,2)==3);
auto count=distinct_subsequence_prefix_counts<ll>(s);
assert((count==vl{0,1,3,6}));
*/
