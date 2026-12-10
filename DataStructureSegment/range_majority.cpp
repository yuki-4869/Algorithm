class RangeMajority {
    struct Vote { ll value=0; int count=0; };
    struct Node { int left=-1,right=-1,size=1; std::uint64_t priority=0; };
    int n_,base_=1;
    vl values_;
    vector<Vote> votes_;
    vector<Node> nodes_;
    std::map<ll,int> roots_;

    static int length(size_t n){if(n>(1u<<29))std::abort();return static_cast<int>(n);}
    static Vote combine(Vote a,Vote b){
        if(a.value==b.value)return {a.value,a.count+b.count};
        if(a.count>=b.count)return {a.value,a.count-b.count};
        return {b.value,b.count-a.count};
    }
    int size_of(int x)const{return x<0?0:nodes_[x].size;}
    void pull(int x){nodes_[x].size=1+size_of(nodes_[x].left)+size_of(nodes_[x].right);}
    pair<int,int> split(int x,int limit){
        if(x<0)return {-1,-1};
        if(x<limit){
            auto [a,b]=split(nodes_[x].right,limit);
            nodes_[x].right=a;pull(x);
            return {x,b};
        }
        auto [a,b]=split(nodes_[x].left,limit);
        nodes_[x].left=b;pull(x);
        return {a,x};
    }
    int join(int x,int y){
        if(x<0||y<0)return x<0?y:x;
        if(nodes_[x].priority>nodes_[y].priority){
            nodes_[x].right=join(nodes_[x].right,y);pull(x);return x;
        }
        nodes_[y].left=join(x,nodes_[y].left);pull(y);return y;
    }
    void insert(int x,int& root){
        auto [a,b]=split(root,x);
        root=join(join(a,x),b);
    }
    void erase(int x,ll key){
        auto it=roots_.find(key);
        auto [a,b]=split(it->second,x);
        auto [removed,c]=split(b,x+1);
        it->second=join(a,c);
        if(it->second<0)roots_.erase(it);
    }
    int rank(int root,int i)const{
        int count=0;
        while(root>=0){
            const auto& node=nodes_[root];
            if(root<i){count+=1+size_of(node.left);root=node.right;}
            else root=node.left;
        }
        return count;
    }
    void check(int i)const{if(i<0||i>=n_)std::abort();}
public:
    explicit RangeMajority(const vl& values):n_(length(values.size())),values_(values),nodes_(n_){
        while(base_<n_)base_*=2;
        votes_.resize(2*base_);
        std::mt19937_64 rng(static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count()));
        for(int i=0;i<n_;++i){
            nodes_[i].priority=rng();
            auto& root=roots_.try_emplace(values_[i],-1).first->second;
            root=join(root,i);
            votes_[base_+i]={values_[i],1};
        }
        for(int i=base_-1;i>0;--i)votes_[i]=combine(votes_[2*i],votes_[2*i+1]);
    }
    int size()const{return n_;}
    ll get(int i)const{check(i);return values_[i];}
    void set(int i,ll value){
        check(i);
        if(values_[i]==value)return;
        auto& root=roots_.try_emplace(value,-1).first->second;
        erase(i,values_[i]);
        values_[i]=value;insert(i,root);
        int j=base_+i;
        votes_[j]={value,1};
        while((j/=2)>0)votes_[j]=combine(votes_[2*j],votes_[2*j+1]);
    }
    optional<ll> majority(int l,int r)const{
        if(l<0||l>r||r>n_)std::abort();
        const int length=r-l;
        if(length==0)return nullopt;
        Vote a,b;
        for(int i=l+base_,j=r+base_;i<j;i/=2,j/=2){
            if(i&1)a=combine(a,votes_[i++]);
            if(j&1)b=combine(votes_[--j],b);
        }
        const auto candidate=combine(a,b);
        if(candidate.count==0)return nullopt;
        if(candidate.count>length/2)return candidate.value;
        const int root=roots_.find(candidate.value)->second;
        if(rank(root,r)-rank(root,l)>length/2)return candidate.value;
        return nullopt;
    }
};

/*
細かい注意点
添字は0始まり、区間は半開。過半数は出現回数が長さの半分を厳密に超える値。
候補をセグ木で求め、値ごとのTreapで実際の出現回数を確認する。空区間はnullopt。
Nは2^29以下。更新値の事前登録は不要。Treapの時間計算量は期待値。
相殺後に残った候補数が過半数なら、出現位置の照会を省く。

使える関数一覧
RangeMajority rm(a);     // vlから構築 期待O(N log(N+2))、領域O(N+1)
rm.size();               // int: 長さ O(1)
rm.get(i);               // ll: a[i] O(1)
rm.set(i,x);             // 1点を代入 期待O(log(N+2))
rm.majority(l,r);        // optional<ll>: 過半数の値、なければnullopt 期待O(log(N+2))

基本の関数
RangeMajority rm({4,1,4,3});
assert(rm.majority(0,3)==4);
rm.set(2,1);
assert(!rm.majority(0,4));
*/
