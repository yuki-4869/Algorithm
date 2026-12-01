namespace run_enumerate_detail {
class Lce {
public:
    explicit Lce(const std::vector<int>& text, std::vector<int>* opposite = nullptr) : rank_(text.size()) {
        if (text.empty()) return;
        const auto suffix = atcoder::suffix_array(text,255);
        for (int i = 0; i < static_cast<int>(suffix.size()); ++i) rank_[suffix[i]] = i;
        adjacent_=atcoder::lcp_array(text,suffix);
        if(opposite!=nullptr){
            const int n=static_cast<int>(suffix.size());
            opposite->resize(n);
            std::vector<int> prefixes;
            auto close=[&](int next){
                const int prefix=prefixes.back();
                prefixes.pop_back();
                (*opposite)[suffix[prefix]]-=next-prefix-1;
            };
            for(int i=0;i<n;++i){
                while(!prefixes.empty()&&n-suffix[prefixes.back()]>adjacent_[i-1])close(i);
                (*opposite)[suffix[i]]=n-1-i+static_cast<int>(prefixes.size());
                if(i<n-1&&adjacent_[i]==n-suffix[i])prefixes.push_back(i);
            }
            while(!prefixes.empty())close(n);
        }
        const int m=static_cast<int>(adjacent_.size());
        const unsigned width=std::bit_ceil(static_cast<unsigned>(std::bit_width(static_cast<unsigned>(m))));
        block_shift_=std::countr_zero(width);
        block_mask_=width-1;
        masks_.resize(m);
        std::uint32_t candidates=0;
        std::vector<int> minima;
        minima.reserve((static_cast<std::size_t>(m)+block_mask_)/width);
        for(int i=0;i<m;++i){
            const int pos=i&block_mask_,start=i-pos;
            if(pos==0)candidates=0;
            while(candidates!=0){
                const int last=std::bit_width(candidates)-1;
                if(adjacent_[start+last]<adjacent_[i])break;
                candidates^=std::uint32_t{1}<<last;
            }
            masks_[i]=candidates|=std::uint32_t{1}<<pos;
            if(pos==block_mask_||i+1==m)minima.push_back(within_block(start,i));
        }
        const int blocks=static_cast<int>(minima.size());
        if(blocks==0)return;
        table_.push_back(std::move(minima));
        for (int half = 1; half <= blocks/2; half *= 2) {
            const auto& prev = table_.back();
            std::vector<int> row(blocks-2*half+1);
            for (int i = 0; i < static_cast<int>(row.size()); ++i) {
                row[i] = std::min(prev[i],prev[i+half]);
            }
            table_.push_back(std::move(row));
        }
    }

    const std::vector<int>& ranks() const { return rank_; }

    int get(int i, int j) const {
        const int n = static_cast<int>(rank_.size());
        if (i == n || j == n) return 0;
        if (i == j) return n-i;
        auto [lo,hi] = std::minmax(rank_[i],rank_[j]);
        const int end=hi-1,left=lo>>block_shift_,right=end>>block_shift_;
        if(left==right)return within_block(lo,end);
        int value=std::min(within_block(lo,((left+1)<<block_shift_)-1),
                           within_block(right<<block_shift_,end));
        if(right-left>1){
            const int level=std::bit_width(static_cast<unsigned>(right-left-1))-1;
            value=std::min({value,table_[level][left+1],table_[level][right-(1<<level)]});
        }
        return value;
    }

private:
    int block_shift_=0,block_mask_=0;
    std::vector<int> rank_,adjacent_;
    std::vector<std::uint32_t> masks_;
    std::vector<std::vector<int>> table_;
    int within_block(int l,int r)const{
        const auto candidates=masks_[r]&(~std::uint32_t{0}<<(l&block_mask_));
        return adjacent_[(r&~block_mask_)+std::countr_zero(candidates)];
    }
};
}

std::vector<std::tuple<int,int,int>> enumerate_runs(std::string_view s) {
    if (s.size() >= static_cast<std::size_t>(INT_MAX)) std::abort();
    const int n = static_cast<int>(s.size());
    if (n < 2) return {};
    if(std::all_of(s.begin()+1,s.end(),[&](char ch){return ch==s.front();}))return {{1,0,n}};
    auto text=[&](bool reverse){
        std::vector<int> keys;
        keys.reserve(n);
        if(reverse)for(auto it=s.rbegin();it!=s.rend();++it)keys.push_back(static_cast<unsigned char>(*it));
        else for(unsigned char c:s)keys.push_back(c);
        return keys;
    };
    const run_enumerate_detail::Lce backward(text(true));
    std::vector<int> opposite;
    const run_enumerate_detail::Lce forward(text(false),&opposite);

    std::vector<std::tuple<int,int,int>> result;
    std::vector<int> stack;
    stack.reserve(n);
    constexpr int probe=3;
    auto collect = [&](const std::vector<int>& order) {
        stack.clear();
        for (int i = n-1; i >= 0; --i) {
            while (!stack.empty() && order[stack.back()] > order[i]) stack.pop_back();
            if (!stack.empty()) {
                const int j = stack.back(), period = j-i;
                const int left_limit=std::min(i,probe),right_limit=std::min(n-j,probe);
                int left=0,right=0;
                while(left<left_limit&&s[i-1-left]==s[j-1-left])++left;
                if(left==probe)left+=backward.get(n-i+left,n-j+left);
                while(right<right_limit&&s[i+right]==s[j+right])++right;
                if(right==probe)right+=forward.get(i+right,j+right);
                if (left+right >= period) result.emplace_back(period,i-left,j+right);
            }
            stack.push_back(i);
        }
    };
    collect(forward.ranks());
    collect(opposite);
    std::sort(result.begin(),result.end());
    result.erase(std::unique(result.begin(),result.end()),result.end());
    return result;
}

/*
細かい注意点
区間は0-indexedの[l,r)。最小周期tを持ち、長さが2t以上で、周期tを保ったまま延長できない区間を返す。
バイト列として扱い、空文字列にも対応。長さはINT_MAX未満。
codecfではatcoder/stringを追加で読む。
逆の文字順の接尾辞順位を、正方向の接尾辞配列と隣接LCPから復元する。

使える関数一覧
enumerate_runs(s); // vector<tuple<int,int,int>>: (最小周期,左端,右端) の辞書順 O(N log(N+1)) 時間・O(N) 領域

基本の関数
auto result=enumerate_runs("ababab");
if(result!=std::vector<std::tuple<int,int,int>>{{2,0,6}})std::abort();
*/
