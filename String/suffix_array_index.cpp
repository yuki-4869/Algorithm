class SuffixArrayIndex {
    string text;
    vector<int> sa_,rank_,adjacent_lcp_;
    vector<uint32_t> masks;
    vector<vector<int>> minimum;
    int n=0,block_shift=0,block_size=1;

    int within_block(int l,int r)const{
        uint32_t possible=masks[r]&(~uint32_t(0)<<(l&(block_size-1)));
        return adjacent_lcp_[(r&~(block_size-1))+std::countr_zero(possible)];
    }
    int range_minimum(int l,int r)const{
        int left=l>>block_shift,right=r>>block_shift;
        if(left==right)return within_block(l,r);
        int value=min(within_block(l,((left+1)<<block_shift)-1),
                      within_block(right<<block_shift,r));
        int blocks=right-left-1;
        if(blocks>0){
            int level=std::bit_width(unsigned(blocks))-1;
            value=min({value,minimum[level][left+1],minimum[level][right-(1<<level)]});
        }
        return value;
    }
public:
    explicit SuffixArrayIndex(string_view s){
        if(s.size()>size_t(1<<29))std::abort();
        n=s.size();
        text=s;
        {
            vector<int> bytes;
            bytes.reserve(n);
            for(unsigned char c:text)bytes.push_back(c);
            sa_=atcoder::suffix_array(bytes,255);
        }
        rank_.resize(n);
        for(int i=0;i<n;++i)rank_[sa_[i]]=i;
        adjacent_lcp_.resize(max(0,n-1));
        int common=0;
        for(int i=0;i<n;++i){
            if(common>0)--common;
            int position=rank_[i];
            if(position==0)continue;
            int before=sa_[position-1];
            while(max(i,before)+common<n&&text[i+common]==text[before+common])++common;
            adjacent_lcp_[position-1]=common;
        }
        block_size=std::bit_ceil(unsigned(std::bit_width(unsigned(n))));
        block_shift=std::countr_zero(unsigned(block_size));
        int size=adjacent_lcp_.size();
        masks.resize(size);
        uint32_t stack=0;
        vector<int> bases;
        for(int i=0;i<size;++i){
            int offset=i&(block_size-1),base=i-offset;
            if(offset==0)stack=0;
            while(stack!=0){
                int top=std::bit_width(stack)-1;
                if(adjacent_lcp_[base+top]<adjacent_lcp_[i])break;
                stack^=uint32_t(1)<<top;
            }
            stack|=uint32_t(1)<<offset;
            masks[i]=stack;
            if(offset==block_size-1||i+1==size)bases.push_back(within_block(base,i));
        }
        if(bases.empty())return;
        int blocks=bases.size();
        minimum.push_back(std::move(bases));
        for(int span=2;span<=blocks;span*=2){
            const auto& previous=minimum.back();
            vector<int> next(blocks-span+1);
            for(int i=0;i<int(next.size());++i)next[i]=min(previous[i],previous[i+span/2]);
            minimum.push_back(std::move(next));
        }
    }
    const vector<int>& sa()const{return sa_;}
    const vector<int>& adjacent_lcp()const{return adjacent_lcp_;}
    int rank(int i)const{
        if(i<0||i>=n)std::abort();
        return rank_[i];
    }
    int lcp(int i,int j)const{
        if(i<0||i>n||j<0||j>n)std::abort();
        if(i==j)return n-i;
        if(i==n||j==n)return 0;
        int l=rank_[i],r=rank_[j];
        if(l>r)swap(l,r);
        return range_minimum(l,r-1);
    }
    int compare(int l1,int r1,int l2,int r2)const{
        if(l1<0||l1>r1||r1>n||l2<0||l2>r2||r2>n)std::abort();
        int n1=r1-l1,n2=r2-l2;
        int shortest=min(n1,n2);
        int common=min(lcp(l1,l2),shortest);
        if(common==shortest)return (n1>n2)-(n1<n2);
        unsigned char a=text[l1+common],b=text[l2+common];
        return (a>b)-(a<b);
    }
};

/*
細かい注意点
添字は0始まり、部分文字列は[l,r)。文字を符号なしの1バイトとして比較する。文字列長は2^29以下。
saとrankは空接尾辞を含まない。lcpでは位置Nを空接尾辞として指定できる。空文字列にも対応。
codecfでは<atcoder/string>を追加する。

使える関数一覧
SuffixArrayIndex index(s);        // string_viewから構築 O(N+256)
index.sa();                       // const vector<int>&: 辞書順の接尾辞開始位置 O(1)
index.adjacent_lcp();             // const vector<int>&: sa[i],sa[i+1]のLCP O(1)
index.rank(i);                    // int: 位置iの接尾辞の辞書順順位 O(1)
index.lcp(i,j);                   // int: 位置i,jの接尾辞の共通接頭辞長 O(1)
index.compare(l1,r1,l2,r2);       // int: 2部分文字列の辞書順比較。-1,0,1 O(1)

基本の関数
SuffixArrayIndex index("banana");
if(index.sa()!=vector<int>{5,3,1,0,4,2})std::abort();
if(index.lcp(1,3)!=3||index.compare(1,4,3,6)!=0)std::abort();
SuffixArrayIndex repeated(string(96,'a'));
if(repeated.lcp(2,61)!=35)std::abort();
*/
