vector<int> de_bruijn_sequence(int alphabet,int order){
    if(alphabet<=0||order<=0)std::abort();
    if(alphabet==1)return {0};
    if(order==1){
        vector<int> result(alphabet);
        iota(result.begin(),result.end(),0);
        return result;
    }
    int length=1;
    for(int i=0;i<order;++i){
        if(length>INT_MAX/alphabet)std::abort();
        length*=alphabet;
    }
    const int states=length/alphabet;
    vector<int> outgoing(states),stack={0},result;
    result.reserve(length);
    while(!stack.empty()){
        const int v=stack.back();
        if(outgoing[v]<alphabet){
            const int edge=v*alphabet+outgoing[v]++;
            stack.push_back(edge%states);
        }else{
            if(stack.size()>1)result.push_back(v%alphabet);
            stack.pop_back();
        }
    }
    reverse(result.begin(),result.end());
    return result;
}

/*
細かい注意点
記号は整数0..K-1。巡回列の長さはK^N。K,N>=1、K^N<=INT_MAX。
末尾をまたぐ区間も含め、長さNの全ての列がちょうど1回現れる。
長さNの窓を線形列だけで列挙したい場合は、先頭から巡回してN-1個の記号を付け足す。
返す並びは一例。辞書順最小の保証はない。

使える関数一覧
de_bruijn_sequence(K,N); // vector<int>: K記号、次数Nのde Bruijn列
時間・領域はO(K^N)。K=1なら定数時間・領域。

基本の関数
auto cyclic=de_bruijn_sequence(2,3);
assert(cyclic.size()==8);
set<array<int,3>> windows;
for(int i=0;i<8;++i)windows.insert({cyclic[i],cyclic[(i+1)%8],cyclic[(i+2)%8]});
assert(windows.size()==8);
*/
