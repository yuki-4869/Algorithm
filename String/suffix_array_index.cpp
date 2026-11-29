class SuffixArrayIndex {
    vector<int> text,sa_,rank_,adjacent_lcp_,minimum;
    int n=0,base=1;

public:
    explicit SuffixArrayIndex(string_view s){
        if(s.size()>size_t(1<<29))std::abort();
        n=s.size();
        text.assign(s.begin(),s.end());
        for(auto& c:text)c=static_cast<unsigned char>(c);
        sa_=atcoder::suffix_array(text,255);
        rank_.resize(n);
        for(int i=0;i<n;++i)rank_[sa_[i]]=i;
        if(n>0)adjacent_lcp_=atcoder::lcp_array(text,sa_);
        while(base<int(adjacent_lcp_.size()))base*=2;
        minimum.assign(base*2,n);
        copy(adjacent_lcp_.begin(),adjacent_lcp_.end(),minimum.begin()+base);
        for(int k=base-1;k>0;--k)minimum[k]=min(minimum[2*k],minimum[2*k+1]);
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
        int result=n;
        for(l+=base,r+=base;l<r;l>>=1,r>>=1){
            if(l&1)result=min(result,minimum[l++]);
            if(r&1)result=min(result,minimum[--r]);
        }
        return result;
    }
    int compare(int l1,int r1,int l2,int r2)const{
        if(l1<0||l1>r1||r1>n||l2<0||l2>r2||r2>n)std::abort();
        int n1=r1-l1,n2=r2-l2;
        int common=min({lcp(l1,l2),n1,n2});
        if(common==min(n1,n2))return (n1>n2)-(n1<n2);
        return (text[l1+common]>text[l2+common])-(text[l1+common]<text[l2+common]);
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
index.lcp(i,j);                   // int: 位置i,jの接尾辞の共通接頭辞長 O(log(N+2))
index.compare(l1,r1,l2,r2);       // int: 2部分文字列の辞書順比較。-1,0,1 O(log(N+2))

基本の関数
SuffixArrayIndex index("banana");
if(index.sa()!=vector<int>{5,3,1,0,4,2})std::abort();
if(index.lcp(1,3)!=3||index.compare(1,4,3,6)!=0)std::abort();
*/
