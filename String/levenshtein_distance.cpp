namespace levenshtein_detail {
    inline std::size_t byte_distance(std::string_view a,std::string_view b){
        constexpr std::size_t chunk=sizeof(std::uint64_t);
        while(a.size()>=chunk&&b.size()>=chunk&&std::memcmp(a.data(),b.data(),chunk)==0){
            a.remove_prefix(chunk);
            b.remove_prefix(chunk);
        }
        while(!a.empty()&&!b.empty()&&a.front()==b.front()){
            a.remove_prefix(1);
            b.remove_prefix(1);
        }
        while(a.size()>=chunk&&b.size()>=chunk&&
              std::memcmp(a.data()+a.size()-chunk,b.data()+b.size()-chunk,chunk)==0){
            a.remove_suffix(chunk);
            b.remove_suffix(chunk);
        }
        while(!a.empty()&&!b.empty()&&a.back()==b.back()){
            a.remove_suffix(1);
            b.remove_suffix(1);
        }
        if(a.size()<b.size())std::swap(a,b);
        if(b.empty())return a.size();

        using Word=std::uint64_t;
        constexpr std::size_t width=64;
        Word last=Word(1)<<((b.size()-1)%width);
        std::size_t score=b.size();
        if(b.size()<=width){
            std::array<Word,256> masks{};
            for(std::size_t j=0;j<b.size();++j)masks[static_cast<unsigned char>(b[j])]|=Word(1)<<j;
            Word positive=~Word(0),negative=0;
            for(unsigned char c:a){
                Word equal=masks[c];
                Word vertical=equal|negative;
                Word horizontal=(((equal&positive)+positive)^positive)|equal;
                Word gain=negative|~(horizontal|positive),loss=positive&horizontal;
                if(gain&last)++score;
                if(loss&last)--score;
                gain=(gain<<1)|1;
                loss<<=1;
                positive=loss|~(vertical|gain);
                negative=gain&vertical;
            }
            return score;
        }

        std::size_t blocks=(b.size()-1)/width+1;
        std::vector<Word> masks(256*blocks,0);
        for(std::size_t j=0;j<b.size();++j){
            auto c=static_cast<unsigned char>(b[j]);
            masks[c*blocks+j/width]|=Word(1)<<(j%width);
        }
        struct Block {Word positive=~Word(0),negative=0;};
        std::vector<Block> state(blocks);
        for(unsigned char c:a){
            const Word* matches=masks.data()+c*blocks;
            Word carry=0,gain_carry=1,loss_carry=0,gain=0,loss=0;
            for(std::size_t i=0;i<blocks;++i){
                auto& [positive,negative]=state[i];
                Word equal=matches[i],vertical=equal|negative;
                const __uint128_t sum=__uint128_t(equal&positive)+positive+carry;
                carry=Word(sum>>width);
                Word horizontal=(Word(sum)^positive)|equal;
                gain=negative|~(horizontal|positive);
                loss=positive&horizontal;
                Word shifted_gain=(gain<<1)|gain_carry;
                Word shifted_loss=(loss<<1)|loss_carry;
                gain_carry=gain>>(width-1);
                loss_carry=loss>>(width-1);
                positive=shifted_loss|~(vertical|shifted_gain);
                negative=shifted_gain&vertical;
            }
            if(gain&last)++score;
            if(loss&last)--score;
        }
        return score;
    }

    template<class T>
    inline constexpr bool is_byte_string=std::is_same_v<T,std::string>||std::is_same_v<T,std::string_view>;
}

inline std::size_t levenshtein_distance(std::string_view a,std::string_view b){
    return levenshtein_detail::byte_distance(a,b);
}

template <class SeqA, class SeqB>
auto levenshtein_distance(const SeqA& a, const SeqB& b)
    -> decltype(a.size(), b.size(), std::size_t{}) {
    if constexpr(levenshtein_detail::is_byte_string<SeqA>&&levenshtein_detail::is_byte_string<SeqB>){
        return levenshtein_detail::byte_distance(a,b);
    }else{
        if(a.size()<b.size())return ::levenshtein_distance(b,a);
        const std::size_t n=a.size(),m=b.size();
        if(m==0)return n;
        std::vector<std::size_t> dp(m+1);
        for(std::size_t j=0;j<=m;++j)dp[j]=j;
        for(std::size_t i=0;i<n;++i){
            std::size_t diagonal=dp[0];
            dp[0]=i+1;
            for(std::size_t j=1;j<=m;++j){
                const std::size_t above=dp[j];
                const std::size_t substitution=diagonal+(a[i]==b[j-1]?0:1);
                dp[j]=std::min({above+1,dp[j-1]+1,substitution});
                diagonal=above;
            }
        }
        return dp[m];
    }
}

/*
細かい注意点
挿入・削除・置換のコストは各1。空の列も渡せる。
string・string_viewはバイト単位。共通の両端を省き、残った短い方を64ビットずつ処理する。
その他の列は要素単位。長さN,Mに対し時間O(NM)、追加領域O(min(N,M))のDPを使う。
文字列の共通部分は8バイトずつ照合し、ブロック間の加算の桁上がりは128ビットで計算する。

使える関数一覧
levenshtein_distance(a,b); // size_t: 2列の編集距離
levenshtein_distance(string_view a,string_view b); // size_t: 文字列の編集距離。元の長さN,M、残り長n>=mで時間O(N+M+n ceil(m/64))、領域O(1+256 ceil(m/64))

基本の関数
assert(levenshtein_distance("kitten", "sitting") == 3);
string x(65,'a'),y(65,'b');
assert(levenshtein_distance(x,y)==65);
vl a = {1, 2, 3}, b = {1, 4, 3, 5};
assert(levenshtein_distance(a, b) == 2);
*/
