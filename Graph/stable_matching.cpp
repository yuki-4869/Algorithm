struct StableMatchingEdge {
    int left,right;
    ll left_score,right_score;
};

vp stable_matching(int left_size,int right_size,const vector<StableMatchingEdge>& edges){
    if(left_size<0||right_size<0)std::abort();
    vector<vector<size_t>> preference(left_size);
    for(size_t i=0;i<edges.size();++i){
        const auto& edge=edges[i];
        if(edge.left<0||edge.left>=left_size||edge.right<0||edge.right>=right_size)std::abort();
        preference[edge.left].push_back(i);
    }
    vector<int> seen(right_size,-1);
    for(int v=0;v<left_size;++v){
        auto& list=preference[v];
        for(size_t id:list){
            const int to=edges[id].right;
            if(seen[to]==v)std::abort();
            seen[to]=v;
        }
        sort(list.begin(),list.end(),[&](size_t i,size_t j){
            const auto& a=edges[i];
            const auto& b=edges[j];
            if(a.left_score!=b.left_score)return a.left_score>b.left_score;
            return a.right<b.right;
        });
    }
    const size_t absent=edges.size();
    vector<size_t> held(right_size,absent),next(left_size);
    for(int start=0;start<left_size;++start){
        int v=start;
        while(next[v]<preference[v].size()){
            const size_t id=preference[v][next[v]++];
            const auto& candidate=edges[id];
            auto& match=held[candidate.right];
            if(match==absent){match=id;break;}
            const auto& current=edges[match];
            if(candidate.right_score>current.right_score||
                (candidate.right_score==current.right_score&&v<current.left)){
                v=current.left;
                match=id;
            }
        }
    }
    vl partner(left_size,-1);
    for(size_t id:held)if(id!=absent)partner[edges[id].left]=edges[id].right;
    vp result;
    for(int v=0;v<left_size;++v)if(partner[v]!=-1)result.emplace_back(v,partner[v]);
    return result;
}

/*
細かい注意点
左右の頂点番号はそれぞれ0-indexed。辺で両者が許容する組を登録する。同じ組の重複不可。
各人は自分のscoreが大きい候補を優先し、同値なら相手番号が小さい方を優先する。
全ての許容候補を未マッチより優先する。結果は左側にとって最適な安定マッチング。

使える関数一覧
stable_matching(L,R,edges); // vp: 左番号順の{左,右}。未マッチは省略
時間O(L+R+Σ_v deg(v) log(deg(v)+2))、領域O(L+R+M)。

基本の関数
vector<StableMatchingEdge> es={{0,0,10,3},{0,1,5,2},{1,0,7,8}};
assert((stable_matching(2,2,es)==vp{{0,1},{1,0}}));
*/
