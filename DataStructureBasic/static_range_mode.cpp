class StaticRangeMode {
    struct Best { int key=-1,count=0; };
    int n_,width_,blocks_;
    vl keys_;
    vector<int> id_,rank_;
    vector<vector<int>> positions_;
    vector<vector<Best>> complete_;

    static int length(size_t n){if(n>size_t(INT_MAX)-1)std::abort();return static_cast<int>(n);}
public:
    explicit StaticRangeMode(const vl& a)
        :n_(length(a.size())),width_(std::max(1,static_cast<int>(sqrt(n_)))),blocks_(n_/width_),
         keys_(a),id_(n_),rank_(n_),complete_(blocks_,vector<Best>(blocks_)){
        sort(keys_.begin(),keys_.end());keys_.erase(unique(keys_.begin(),keys_.end()),keys_.end());
        positions_.resize(keys_.size());
        for(int i=0;i<n_;++i){
            id_[i]=lower_bound(keys_.begin(),keys_.end(),a[i])-keys_.begin();
            auto& p=positions_[id_[i]];
            rank_[i]=p.size();
            p.push_back(i);
        }
        vector<int> count(keys_.size());
        for(int l=0;l<blocks_;++l){
            fill(count.begin(),count.end(),0);
            Best best;
            for(int r=l;r<blocks_;++r){
                for(int i=r*width_;i<(r+1)*width_;++i){
                    const int key=id_[i],freq=++count[key];
                    if(best.count<freq)best={key,freq};
                }
                complete_[l][r]=best;
            }
        }
    }
    int size()const{return n_;}
    optional<pair<ll,int>> mode(int l,int r)const{
        if(l<0||l>r||r>n_)std::abort();
        if(l==r)return nullopt;
        const int begin=l/width_+(l%width_!=0),end=r/width_;
        Best best=begin<end?complete_[begin][end-1]:Best{};
        const int first_end=static_cast<int>(min<ll>(r,static_cast<ll>(begin)*width_));
        for(int i=l;i<first_end;++i){
            const int key=id_[i],j=rank_[i];
            const auto& p=positions_[key];
            if(j>0&&p[j-1]>=l)continue;
            int frequency=best.count;
            while(frequency<static_cast<int>(p.size())-j&&p[j+frequency]<r)++frequency;
            if(frequency>best.count)best={key,frequency};
        }
        for(int i=r-1;i>=max(first_end,end*width_);--i){
            const int key=id_[i],j=rank_[i];
            const auto& p=positions_[key];
            if(j+1<static_cast<int>(p.size())&&p[j+1]<r)continue;
            int frequency=best.count;
            while(frequency<=j&&p[j-frequency]>=l)++frequency;
            if(frequency>best.count)best={key,frequency};
        }
        return pair{keys_[best.key],best.count};
    }
};

/*
細かい注意点
配列を固定して使う。添字は0始まり、区間は半開。
最頻値が複数ある場合はそのうち1つを返す。空区間はnullopt。
完全に含まれるブロック列の最頻値と位置列を前計算する。

使える関数一覧
StaticRangeMode rm(a);   // vlから構築 O(N sqrt(N+1))時間、O(N+1)領域
rm.size();               // int: 長さ O(1)
rm.mode(l,r);            // optional<pair<ll,int>>: 最頻値と頻度 O(sqrt(N+1))

基本の関数
StaticRangeMode rm({4,1,4,3});
auto answer=rm.mode(0,4);
assert(answer && answer->first==4 && answer->second==2);
*/
