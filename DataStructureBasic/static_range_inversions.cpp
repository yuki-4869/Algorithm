template<class T>
vl static_range_inversions(const vector<T>& values,const vector<pair<int,int>>& queries){
    if(queries.empty())return {};
    if(values.size()>size_t(INT_MAX)||queries.size()>size_t(INT_MAX))std::abort();
    int n=values.size();
    vector<T> sorted=values;
    sort(sorted.begin(),sorted.end());
    sorted.erase(unique(sorted.begin(),sorted.end()),sorted.end());
    vector<int> ranks;
    ranks.reserve(n);
    for(const auto& x:values)ranks.push_back(lower_bound(sorted.begin(),sorted.end(),x)-sorted.begin());

    Mo mo(n);
    for(auto [l,r]:queries)mo.add_query(l,r);
    if(queries.size()<=16){
        atcoder::fenwick_tree<int> frequency(sorted.size());
        vl answers(queries.size());
        int length=0;
        ll total=0;
        auto left=[&](int i,int sign){
            int x=ranks[i];
            total+=ll(sign)*frequency.sum(0,x);
            frequency.add(x,sign);
            length+=sign;
        };
        auto right=[&](int i,int sign){
            int x=ranks[i];
            total+=ll(sign)*(length-frequency.sum(0,x+1));
            frequency.add(x,sign);
            length+=sign;
        };
        mo.run([&](int i){left(i,1);},[&](int i){right(i,1);},
               [&](int i){left(i,-1);},[&](int i){right(i,-1);},
               [&](int id){answers[id]=total;});
        return answers;
    }
    mo.build();

    struct Movement {
        int l,r,id,sign;
        bool left;
    };
    vector<vector<Movement>> by_prefix(size_t(n)+1);
    int l=0,r=0;
    for(int id:mo.order){
        auto [next_l,next_r]=queries[id];
        if(next_l<l)by_prefix[r].push_back({next_l,l,id,1,true});
        if(next_l>l)by_prefix[next_r].push_back({l,next_l,id,-1,true});
        int fixed_l=min(l,next_l);
        if(next_r>r)by_prefix[fixed_l].push_back({r,next_r,id,-1,false});
        if(next_r<r)by_prefix[fixed_l].push_back({next_r,r,id,1,false});
        l=next_l;
        r=next_r;
    }

    int shift=std::bit_width(sorted.size())/2;
    size_t bucket_size=size_t(1)<<shift;
    vector<int> before_bucket((sorted.size()>>shift)+1,0);
    vector<int> within_bucket(sorted.size()+1,0);
    auto less_count=[&](int x){
        return before_bucket[x>>shift]+within_bucket[x];
    };
    vl prefix_less(size_t(n)+1),prefix_greater(size_t(n)+1),answers(queries.size());
    for(int t=0;;++t){
        for(const auto& move:by_prefix[t]){
            ll count=0;
            if(move.left){
                for(int i=move.l;i<move.r;++i)count+=less_count(ranks[i]);
            }else{
                for(int i=move.l;i<move.r;++i)count+=less_count(ranks[i]+1);
                count=ll(t)*(move.r-move.l)-count;
            }
            answers[move.id]+=move.sign*count;
        }
        if(t==n)break;
        int x=ranks[t];
        prefix_less[t+1]=prefix_less[t]+less_count(x);
        prefix_greater[t+1]=prefix_greater[t]+t-less_count(x+1);
        size_t bucket=x>>shift;
        size_t end=min((bucket+1)*bucket_size,within_bucket.size());
        for(size_t j=size_t(x)+1;j<end;++j)++within_bucket[j];
        for(size_t j=bucket+1;j<before_bucket.size();++j)++before_bucket[j];
    }
    l=r=0;
    ll total=0;
    for(int id:mo.order){
        auto [next_l,next_r]=queries[id];
        total+=answers[id]+prefix_less[next_l]-prefix_less[l]+prefix_greater[next_r]-prefix_greater[r];
        answers[id]=total;
        l=next_l;
        r=next_r;
    }
    return answers;
}

/*
細かい注意点
添字は0始まり、区間は[l,r)。A[i]>A[j]を満たすl<=i<j<rの組を数える。同値は数えない。
配列に更新はなく、すべてのクエリを一度に渡す。空区間は0。Tの比較と等値判定は整合させる。
先にSearch/mo.cppを貼る。codecfでは<atcoder/fenwicktree>を追加する。配列長Nとクエリ数Qはintの範囲。σは異なる値の数。

使える関数一覧
static_range_inversions(a,queries); // vl: 入力順の区間転倒数。時間O(N log(N+2)+Q log(Q+2)+N sqrt(σ+1)+N sqrt(Q+1)+Q)、領域O(N+Q)

基本の関数
vl a={3,1,1,2};
vector<pair<int,int>> queries={{0,4},{1,4},{2,2}};
auto answers=static_range_inversions(a,queries);
if(answers!=vl{3,0,0})std::abort();
queries.resize(17,{0,4});
if(static_range_inversions(a,queries).back()!=3)std::abort();
*/
