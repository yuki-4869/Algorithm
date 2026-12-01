vector<LL> bounded_knapsack(ll capacity,const vector<tu>& items){
    if(capacity<0||capacity>INT_MAX)std::abort();
    vector<LL> best(capacity+1,0);
    vector<pair<ll,LL>> candidates;
    for(auto [weight,value,count]:items){
        if(weight<=0||count<0)std::abort();
        if(weight>capacity||count==0||value<=0)continue;
        if(count==1){
            for(ll x=capacity;x>=weight;--x)best[x]=max(best[x],best[x-weight]+value);
            continue;
        }
        if(count>=capacity/weight){
            for(ll x=weight;x<=capacity;++x)best[x]=max(best[x],best[x-weight]+value);
            continue;
        }
        if(count<=3){
            for(ll x=capacity;x>=weight;--x)best[x]=max(best[x],best[x-weight]+value);
            const ll other_weight=(count-1)*weight;
            const LL other_value=LL(count-1)*value;
            for(ll x=capacity;x>=other_weight;--x)best[x]=max(best[x],best[x-other_weight]+other_value);
            continue;
        }
        for(ll residue=0;residue<weight;++residue){
            candidates.clear();
            size_t head=0;
            for(ll x=residue,t=0;x<=capacity;x+=weight,++t){
                while(head<candidates.size()&&candidates[head].first<t-count)++head;
                const LL offset=LL(t)*value;
                const LL score=best[x]-offset;
                while(candidates.size()>head&&candidates.back().second<=score)candidates.pop_back();
                candidates.emplace_back(t,score);
                best[x]=candidates[head].second+offset;
            }
        }
    }
    return best;
}

/*
細かい注意点
itemsの各要素はtu{重量,価値,上限個数}。重量は正、上限個数は非負、価値はllの全範囲。
0<=capacity<=INT_MAX。重量・上限個数・容量が範囲外ならメッセージなしで停止。
容量は上限。重量をぴったり使う必要はなく、何も選ばない価値0を許す。
返り値best[c]は総重量がc以下となる最大価値。添字cは0からcapacityまで。
中間値と答えはLLで計算。基本テンプレートのll、LL、tuを使用し、追加のincludeは不要。
1個だけの品物は降順、容量から選べる最大個数以上ある品物は昇順にDPを更新する。
上限2個・3個では品物を二つの0-1更新に分ける。

使える関数一覧
auto best=bounded_knapsack(capacity,items); // vector<LL>、全容量の最大価値、O((N+1)(capacity+1))時間・O(capacity+1)領域
best[c];                                   // LL: 容量c以下での最大価値、参照O(1)時間

基本の関数
vector<tu> items={{2,3,2},{3,5,1},{1,-4,5}};
auto best=bounded_knapsack(7,items);
assert(best[0]==0 && best[4]==6 && best[6]==8 && best[7]==11);
*/
