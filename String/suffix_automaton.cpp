class SuffixAutomaton{
    struct State{
        int length=0,link=-1;
        int occurrences=0;
    };
    vector<State> states_;
    vector<int> transitions_;
    array<int,26> slot_;
    int alphabet_=0;
    ll distinct_=0;

    static int letter(char c){
        if(c<'a'||c>'z')std::abort();
        return c-'a';
    }
    size_t offset(int v)const{return static_cast<size_t>(v)*alphabet_;}
    int& transition(int v,int c){return transitions_[offset(v)+c];}
    int transition(int v,int c)const{return transitions_[offset(v)+c];}
    void add_state(State state){
        states_.push_back(state);
        transitions_.resize(states_.size()*alphabet_);
    }
    int extend(int last,int c){
        const int current=static_cast<int>(states_.size());
        add_state({states_[last].length+1,-1,1});
        int v=last;
        while(v>=0&&transition(v,c)==0){
            transition(v,c)=current;
            v=states_[v].link;
        }
        if(v<0){
            states_[current].link=0;
            return current;
        }
        const int q=transition(v,c);
        if(states_[v].length+1==states_[q].length){
            states_[current].link=q;
            return current;
        }
        const int clone=static_cast<int>(states_.size());
        add_state({states_[v].length+1,states_[q].link,0});
        std::copy_n(transitions_.data()+offset(q),alphabet_,transitions_.data()+offset(clone));
        while(v>=0&&transition(v,c)==q){
            transition(v,c)=clone;
            v=states_[v].link;
        }
        states_[q].link=states_[current].link=clone;
        return current;
    }
public:
    explicit SuffixAutomaton(const string& s){
        if(s.size()>static_cast<size_t>(INT_MAX/2))std::abort();
        unsigned present=0;
        for(char c:s)present|=1u<<letter(c);
        slot_.fill(-1);
        for(;present;present&=present-1)slot_[std::countr_zero(present)]=alphabet_++;
        const size_t capacity=max<size_t>(1,2*s.size());
        if(alphabet_!=0&&capacity>transitions_.max_size()/alphabet_)std::abort();
        states_.reserve(capacity);
        transitions_.reserve(capacity*alphabet_);
        add_state({});
        int last=0;
        for(char c:s)last=extend(last,slot_[c-'a']);

        vector<int> ends(s.size()+1),order(states_.size());
        for(const auto& state:states_)++ends[state.length];
        partial_sum(ends.begin(),ends.end(),ends.begin());
        for(int v=0;v<static_cast<int>(states_.size());++v)
            order[--ends[states_[v].length]]=v;
        for(size_t i=order.size();i>1;--i){
            const int v=order[i-1],link=states_[v].link;
            states_[link].occurrences+=states_[v].occurrences;
            distinct_+=states_[v].length-states_[link].length;
        }
    }
    ll count(const string& pattern)const{
        if(pattern.empty())return states_[0].occurrences+1;
        int v=0;
        for(char c:pattern){
            const int index=slot_[letter(c)];
            if(v<0)continue;
            const int next=index<0?0:transition(v,index);
            v=next==0?-1:next;
        }
        return v<0?0:states_[v].occurrences;
    }
    ll distinct_count()const{return distinct_;}
    ll longest_common_substring_length(const string& t)const{
        int v=0,length=0,best=0;
        for(char c:t){
            const int index=slot_[letter(c)];
            if(index<0){v=length=0;continue;}
            int next=transition(v,index);
            while(v!=0&&next==0){
                v=states_[v].link;
                length=states_[v].length;
                next=transition(v,index);
            }
            if(next!=0){
                v=next;
                best=max(best,++length);
            }
        }
        return best;
    }
};

/*
細かい注意点
構築文字列・クエリ文字列ともに英小文字a..zのみ。N=s.size()はINT_MAX/2以下。
不正文字や構築時の長さ超過はNDEBUGでもメッセージなしで停止する。
構築後はsへの参照を保持しない。出現回数は重なりを含め、空文字列はN+1回出現とする。
distinct_countは空文字列を含めない。最長共通部分文字列は連続する区間の長さを返す。
各状態にintの遷移表26要素を持つ。N>0なら最大2N状態分を確保する。
llは基本テンプレートの型エイリアス。追加include・ACLの機能は不要。

使える関数一覧
SuffixAutomaton sam(s);                    // sを前処理 O(N)時間・領域
sam.count(pattern);                        // ll: patternの出現回数 O(pattern.size())時間・追加O(1)領域
sam.distinct_count();                      // ll: 異なる非空部分文字列の数 O(1)時間・追加領域
sam.longest_common_substring_length(t);    // ll: s,tの最長共通部分文字列の長さ O(t.size())時間・追加O(1)領域

基本の関数
SuffixAutomaton sam("ababa");
assert(sam.count("aba")==2);
assert(sam.count("ac")==0 && sam.count("")==6);
assert(sam.distinct_count()==9);
assert(sam.longest_common_substring_length("zzbabb")==3); // "bab"
*/
