template<class Reset,class Apply,class Check>
vector<int> parallel_binary_search(int m,int q,Reset&& reset,Apply&& apply,Check&& check){
    if(m<0||m==INT_MAX||q<0)std::abort();
    if(q==0)return {};
    vector<int> low(q),high(q,m+1),head(m+1,-1),next(q);
    while(true){
        int last=-1;
        for(int id=0;id<q;++id){
            if(low[id]==high[id])continue;
            const int mid=std::midpoint(low[id],high[id]);
            next[id]=head[mid];
            head[mid]=id;
            last=max(last,mid);
        }
        if(last<0)break;
        reset();
        for(int t=0;t<=last;++t){
            if(t>0)apply(t-1);
            for(int id=head[t];id!=-1;id=next[id]){
                if(check(id))high[id]=t;
                else low[id]=t+1;
            }
            head[t]=-1;
        }
    }
    for(int& t:low)if(t==m+1)t=-1;
    return low;
}

/*
細かい注意点
0<=m<INT_MAX、0<=q。更新とクエリの添字は0-indexed。時刻tは先頭t個の更新を適用した状態。
各判定は時刻に関してfalseからtrueへ単調。初めから成立なら0、最後まで不成立なら-1。
各周でreset()した後、必要な時刻まで更新を順に適用する。終了時の状態は保証しない。

使える関数一覧
parallel_binary_search(m,q,reset,apply,check); // vector<int>: 各クエリの最初の成立時刻をID順に返す
reset();   // 初期状態に戻す。各周1回
apply(i);  // 更新iを適用する。各周で各iにつき高々1回
check(id); // bool: 現在の状態でクエリidが成立するか。各周で各idにつき高々1回
各操作がO(1)ならO((m+q)log(m+2))時間、追加O(m+q)領域。q=0なら操作を呼ばず空列を返す。

基本の関数
vl add={2,0,3},target={0,2,3,6};
ll sum=0;
auto ans=parallel_binary_search(3,4,
    [&](){sum=0;},
    [&](int i){sum+=add[i];},
    [&](int id){return sum>=target[id];});
assert((ans==vector<int>{0,1,3,-1}));
*/
