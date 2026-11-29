template<class T>
vl static_range_inversions(const vector<T>& values,const vector<pair<int,int>>& queries){
    if(queries.empty())return {};
    vector<T> sorted=values;
    sort(sorted.begin(),sorted.end());
    sorted.erase(unique(sorted.begin(),sorted.end()),sorted.end());
    vector<int> ranks;
    ranks.reserve(values.size());
    for(const auto& x:values)ranks.push_back(lower_bound(sorted.begin(),sorted.end(),x)-sorted.begin());

    Mo mo(values.size());
    for(auto [l,r]:queries)mo.add_query(l,r);
    atcoder::fenwick_tree<int> bit(sorted.size());
    vector<int> counts(sorted.size(),0);
    int length=0;
    ll inversions=0;
    vl answers(queries.size());
    auto insert=[&](int x){
        bit.add(x,1);++counts[x];++length;
    };
    auto erase=[&](int x){
        bit.add(x,-1);--counts[x];--length;
    };
    mo.run(
        [&](int i){int x=ranks[i];inversions+=bit.sum(0,x);insert(x);},
        [&](int i){int x=ranks[i];inversions+=length-bit.sum(0,x)-counts[x];insert(x);},
        [&](int i){int x=ranks[i];inversions-=bit.sum(0,x);erase(x);},
        [&](int i){int x=ranks[i];inversions-=length-bit.sum(0,x)-counts[x];erase(x);},
        [&](int id){answers[id]=inversions;}
    );
    return answers;
}

/*
細かい注意点
添字は0始まり、区間は[l,r)。A[i]>A[j]を満たすl<=i<j<rの組を数える。同値は数えない。
配列に更新はなく、すべてのクエリを一度に渡す。空区間は0。Tの比較と等値判定は整合させる。
先にSearch/mo.cppを貼る。codecfでは<atcoder/fenwicktree>を追加する。

使える関数一覧
static_range_inversions(a,queries); // vl: 入力順の区間転倒数 O((N sqrt(Q+1)+Q)log(N+2)+Q log(Q+2))

基本の関数
vl a={3,1,1,2};
vector<pair<int,int>> queries={{0,4},{1,4},{2,2}};
auto answers=static_range_inversions(a,queries);
if(answers!=vl{3,0,0})std::abort();
*/
