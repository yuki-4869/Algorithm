template<class T>
vl static_range_inversions(const vector<T>& values,const vector<pair<int,int>>& queries){
    if(queries.empty())return {};
    if(values.size()>size_t(INT_MAX)||queries.size()>size_t(INT_MAX))std::abort();
    int n=values.size();
    vector<int> ranks(n);
    size_t key_count=0;
    if constexpr(std::integral<T>&&sizeof(T)<=sizeof(uint64_t)){
        if(n>0){
            const auto [lo,hi]=minmax_element(values.begin(),values.end());
            const auto base=static_cast<uint64_t>(*lo);
            const auto span=static_cast<uint64_t>(*hi)-base;
            if(span<static_cast<uint64_t>(n)){
                vector<int> index(span+1,-1);
                for(T x:values)index[static_cast<uint64_t>(x)-base]=0;
                for(auto& key:index)if(key==0)key=key_count++;
                for(int i=0;i<n;++i)ranks[i]=index[static_cast<uint64_t>(values[i])-base];
            }
        }
    }
    if(n>0&&key_count==0){
        vector<T> sorted=values;
        sort(sorted.begin(),sorted.end());
        sorted.erase(unique(sorted.begin(),sorted.end()),sorted.end());
        key_count=sorted.size();
        for(int i=0;i<n;++i)ranks[i]=lower_bound(sorted.begin(),sorted.end(),values[i])-sorted.begin();
    }

    Mo mo(n);
    for(auto [l,r]:queries)mo.add_query(l,r);
    if(queries.size()<=16){
        atcoder::fenwick_tree<int> frequency(key_count);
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
        int l,r,id;
        unsigned next;
        signed char sign;
        bool left;
    };
    constexpr unsigned none=UINT_MAX;
    vector<unsigned> by_prefix(size_t(n)+1,none);
    vector<Movement> movements;
    movements.reserve(2*queries.size());
    auto schedule=[&](int prefix,int l,int r,int id,int sign,bool left){
        auto& head=by_prefix[prefix];
        movements.push_back({l,r,id,head,static_cast<signed char>(sign),left});
        head=static_cast<unsigned>(movements.size()-1);
    };
    int l=0,r=0;
    for(int id:mo.order){
        auto [next_l,next_r]=queries[id];
        if(next_l<l)schedule(r,next_l,l,id,1,true);
        if(next_l>l)schedule(next_r,l,next_l,id,-1,true);
        int fixed_l=min(l,next_l);
        if(next_r>r)schedule(fixed_l,r,next_r,id,-1,false);
        if(next_r<r)schedule(fixed_l,next_r,r,id,1,false);
        l=next_l;
        r=next_r;
    }

    int shift=std::bit_width(key_count)/2;
    size_t bucket_size=size_t(1)<<shift;
    vector<int> before_bucket((key_count>>shift)+1,0);
    vector<int> within_bucket(key_count+1,0);
    auto less_count=[&](int x){
        return before_bucket[x>>shift]+within_bucket[x];
    };
    vl prefix_less(size_t(n)+1),prefix_greater(size_t(n)+1),answers(queries.size());
    for(int t=0;;++t){
        for(unsigned i=by_prefix[t];i!=none;i=movements[i].next){
            const auto& move=movements[i];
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
値の幅が配列長未満の整数列は直接参照で順位を作る。端点移動は1本の配列に格納する。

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
