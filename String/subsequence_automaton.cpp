class SubsequenceAutomaton{
    int n_;
    string alphabet_;
    array<int,256> slot_;
    vector<int> next_;
    vl ways_;
    vector<unsigned char> choice_;

    size_t offset(int i)const{return size_t(i)*alphabet_.size();}
    int slot(char c)const{return slot_[static_cast<unsigned char>(c)];}
    void check_pos(int i)const{if(i<0||i>n_)std::abort();}

public:
    explicit SubsequenceAutomaton(string_view s,string_view alphabet="abcdefghijklmnopqrstuvwxyz"){
        if(s.size()>=size_t(INT_MAX)||alphabet.empty()||alphabet.size()>256)std::abort();
        if(s.size()+1>next_.max_size()/alphabet.size())std::abort();
        n_=int(s.size());
        alphabet_=alphabet;
        slot_.fill(-1);
        const int sigma=int(alphabet.size());
        for(int c=0;c<sigma;++c){
            int& id=slot_[static_cast<unsigned char>(alphabet[c])];
            if(id!=-1)std::abort();
            id=c;
        }
        next_.assign(offset(n_+1),-1);
        ways_.resize(n_+1);
        choice_.resize(n_+1);
        vector<int> length(n_+1,1);
        for(int i=n_-1;i>=0;--i){
            const int id=slot(s[i]);
            if(id<0)std::abort();
            int* row=next_.data()+offset(i);
            copy_n(row+sigma,sigma,row);
            row[id]=i;
            LL total=0;
            int best=INT_MAX;
            for(int c=0;c<sigma;++c){
                const int j=row[c];
                if(j>=0)total+=LL(1)+ways_[j+1];
                const int len=j<0?1:1+length[j+1];
                if(len<best){
                    best=len;
                    choice_[i]=static_cast<unsigned char>(c);
                }
            }
            ways_[i]=ll(min<LL>(total,LLONG_MAX));
            length[i]=best;
        }
    }
    int size()const{return n_;}
    int next_pos(int i,char c)const{
        check_pos(i);
        const int id=slot(c);
        return id<0?-1:next_[offset(i)+id];
    }
    int match_end(string_view t,int start=0)const{
        check_pos(start);
        if(t.size()>size_t(n_-start))return -1;
        for(char c:t){
            const int j=next_pos(start,c);
            if(j<0)return -1;
            start=j+1;
        }
        return start;
    }
    bool contains(string_view t)const{return match_end(t)>=0;}
    bool contains(int l,int r,string_view t)const{
        if(l<0||l>r||r>n_)std::abort();
        if(t.size()>size_t(r-l))return false;
        const int end=match_end(t,l);
        return end>=0&&end<=r;
    }
    optional<string> kth_subsequence(ll k)const{
        if(k<0)return nullopt;
        string ans;
        int i=0;
        while(true){
            const int* row=next_.data()+offset(i);
            int c=0;
            for(;c<int(alphabet_.size());++c){
                const int j=row[c];
                if(j<0)continue;
                if(k<=ways_[j+1])break;
                k-=ways_[j+1]+1;
            }
            if(c==int(alphabet_.size()))return nullopt;
            ans+=alphabet_[c];
            if(k==0)return ans;
            --k;
            i=row[c]+1;
        }
    }
    string shortest_absent()const{
        string ans;
        int i=0;
        while(true){
            const int c=choice_[i];
            ans+=alphabet_[c];
            const int j=next_[offset(i)+c];
            if(j<0)return ans;
            i=j+1;
        }
    }
};

/*
細かい注意点
文字はバイト単位。alphabetは重複のない非空の文字集合で、並び順が辞書順。既定は英小文字a..z。
N=s.size()<INT_MAX。sの全文字をalphabetに含める。照会での集合外の文字は不一致。
位置・順位は0-indexed、区間は半開区間[l,r)。同じ文字列になる選び方は1通り。
空文字列はどの区間でも照合できる。辞書順の列挙では空文字列を除く。
S=alphabet.size()、M=t.size()、Lは返す文字列の長さ。基本テンプレートのll,LL,vlを使う。

使える関数一覧
SubsequenceAutomaton a(s,alphabet); // 次の出現位置と復元用DPを構築 O((N+1)S)時間・領域
a.size();                      // int: 元の文字列の長さ O(1)
a.next_pos(i,c);               // int: i以降で最初のcの添字、なければ-1 O(1)
a.match_end(t,start=0);        // int: [start,r)でtを作れる最小のr、無理なら-1 O(M+1)
a.contains(t);                 // bool: 全体でtを部分列にできるか O(M+1)
a.contains(l,r,t);             // bool: [l,r)でtを部分列にできるか O(M+1)
a.kth_subsequence(k);          // optional<string>: 辞書順k番目の異なる非空部分列 O(LS)、範囲外はnullopt O(S)
a.shortest_absent();           // string: 部分列にない最短の文字列のうち辞書順最小のもの O(L)

基本の関数
SubsequenceAutomaton a("aba","ab");
assert(a.size()==3 && a.next_pos(1,'a')==2);
assert(a.match_end("aa")==3 && a.match_end("aa",1)==-1);
assert(a.contains("aa") && !a.contains(0,2,"aa"));
assert(a.kth_subsequence(3)=="aba" && !a.kth_subsequence(6));
assert(a.shortest_absent()=="bb");
*/
