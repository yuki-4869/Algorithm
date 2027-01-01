class SubsetSumMITM {
    struct Entry { LL sum; ll ways; uint64_t mask; };
    using List=vector<Entry>;
    vector<pair<List,List>> groups_;

    static List merge_one(const List& a,const List& b,ll x,uint64_t bit){
        List res;
        res.reserve(a.size()+b.size());
        size_t i=0,j=0;
        while(i<a.size()||j<b.size()){
            if(j==b.size()||(i<a.size()&&a[i].sum<b[j].sum+x)){
                res.push_back(a[i++]);
            }else if(i==a.size()||a[i].sum>b[j].sum+x){
                res.push_back({b[j].sum+x,b[j].ways,b[j].mask|bit});
                ++j;
            }else{
                res.push_back({a[i].sum,a[i].ways+b[j].ways,a[i].mask});
                ++i;
                ++j;
            }
        }
        return res;
    }
    static vector<List> build(const vl& a,int l,int r,int k){
        vector<List> dp(k<0?1:min(k,r-l)+1);
        dp[0].push_back({0,1,0});
        for(int i=l;i<r;++i){
            uint64_t bit=uint64_t(1)<<i;
            if(k<0){
                dp[0]=merge_one(dp[0],dp[0],a[i],bit);
                continue;
            }
            int used=i-l+1,lo=max(0,k-(int(a.size())-used));
            for(int t=min(k,used);t>=max(1,lo);--t)
                dp[t]=merge_one(dp[t],dp[t-1],a[i],bit);
            if(lo>0)dp[lo-1]=List{};
        }
        return dp;
    }
    template<class F>
    void scan(LL x,bool inclusive,F visit)const{
        for(const auto& [a,b]:groups_){
            size_t j=0;
            ll ways=0;
            for(auto it=a.rbegin();it!=a.rend();++it){
                while(j<b.size()){
                    LL sum=it->sum+b[j].sum;
                    if(sum>x||(!inclusive&&sum==x))break;
                    ways+=b[j++].ways;
                }
                visit(*it,b,j,ways);
            }
        }
    }
    ll prefix(LL x,bool inclusive)const{
        ll ans=0;
        scan(x,inclusive,[&](const Entry& a,const List&,size_t,ll ways){
            ans+=a.ways*ways;
        });
        return ans;
    }
    optional<pair<LL,vl>> best(LL x,bool below,bool exact=false)const{
        optional<LL> ans;
        uint64_t mask=0;
        scan(x,below,[&](const Entry& a,const List& b,size_t j,ll){
            if(below?j==0:j==b.size())return;
            const auto& e=b[below?j-1:j];
            LL sum=a.sum+e.sum;
            if(!ans||(below?sum>*ans:sum<*ans)){
                ans=sum;
                mask=a.mask|e.mask;
            }
        });
        if(!ans||(exact&&*ans!=x))return nullopt;
        vl ids;
        for(;mask;mask&=mask-1)ids.push_back(std::countr_zero(mask));
        return pair{*ans,move(ids)};
    }

public:
    explicit SubsetSumMITM(const vl& a,ll k=-1){
        if(a.size()>62||k< -1||k>ll(a.size()))std::abort();
        int n=int(a.size()),m=n/2,t=int(k);
        auto left=build(a,0,m,t),right=build(a,m,n,t);
        if(t<0)t=0;
        for(int i=max(0,t-(n-m));i<=min(t,m);++i)
            groups_.emplace_back(move(left[i]),move(right[t-i]));
    }
    ll count(LL x)const{
        ll ans=0;
        scan(x,true,[&](const Entry& a,const List& b,size_t j,ll){
            if(j&&a.sum+b[j-1].sum==x)ans+=a.ways*b[j-1].ways;
        });
        return ans;
    }
    ll count_le(LL x)const{return prefix(x,true);}
    ll count_range(LL l,LL r)const{
        if(l>r)std::abort();
        return prefix(r,false)-prefix(l,false);
    }
    optional<pair<LL,vl>> max_le(LL x)const{return best(x,true);}
    optional<pair<LL,vl>> min_ge(LL x)const{return best(x,false);}
    optional<vl> restore(LL x)const{
        auto res=best(x,true,true);
        if(!res)return nullopt;
        return move(res->second);
    }
};

/*
細かい注意点
N=a.size()は0..62。k=-1は個数自由、0<=k<=Nならちょうどk個。各添字は高々1回選ぶ。
値は負数・0を含むll全域。等しい値も添字で区別し、個数自由とk=0では空集合も1通り。
和・境界はLL、通り数は剰余を取らずll。復元は0-indexedの昇順で1解、解なしはnullopt。
M=2^ceil(N/2)、D=左右の列に残る項数の合計。同じ選択条件で同じ和をまとめる。
最悪で指数的な領域を使うためNは40前後が目安。N、k、区間の前提違反は無言で停止。

使える関数一覧
SubsetSumMITM ss(a,k=-1); // vlから構築 O(M)時間・領域
ss.count(x);              // ll: 和がxの通り数 O(D)
ss.count_le(x);           // ll: 和がx以下の通り数 O(D)
ss.count_range(l,r);      // ll: 和が[l,r)に入る通り数、l<=r O(D)
ss.max_le(x);             // optional<pair<LL,vl>>: x以下の最大和と添字列 O(D+K)
ss.min_ge(x);             // optional<pair<LL,vl>>: x以上の最小和と添字列 O(D+K)
ss.restore(x);            // optional<vl>: 和がxの添字列 O(D+K)、Kは復元する個数

基本の関数
vl a={-4,3,3,8};
SubsetSumMITM ss(a,2);
assert(ss.count(-1)==2 && ss.count_le(5)==3);
assert(ss.count_range(-1,6)==3);
auto ans=ss.max_le(5);
assert(ans && ans->first==4 && (ans->second==vl{0,3}));
assert(ss.min_ge(5)->first==6);
assert(!ss.restore(5) && (ss.restore(6)==vl{1,2}));
*/
