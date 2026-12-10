struct PrefixSubstringLCSQuery { int prefix,left,right; };

vector<int> prefix_substring_lcs(std::string_view a,std::string_view b,
    const vector<PrefixSubstringLCSQuery>& queries){
    if(a.size()>=size_t(INT_MAX)||b.size()>=size_t(INT_MAX)||queries.size()>=size_t(INT_MAX))std::abort();
    const int n=a.size(),q=queries.size();
    vector<int> first(n+1,-1),next(q),answer(q);
    int last_row=0,m=0;
    for(int i=0;i<q;++i){
        auto [prefix,left,right]=queries[i];
        if(prefix<0||prefix>n||left<0||left>right||right>static_cast<int>(b.size()))std::abort();
        if(!prefix||left==right)continue;
        next[i]=first[prefix];
        first[prefix]=i;
        last_row=max(last_row,prefix);
        m=max(m,right);
    }
    vector<int> top(m),position(m),bit(m+1),bucket(m,-1);
    std::iota(top.begin(),top.end(),0);
    for(int row=1;row<=last_row;++row){
        int left=-row;
        for(int j=0;j<m;++j)if(a[row-1]==b[j]||left>top[j])std::swap(left,top[j]);
        if(first[row]==-1)continue;
        ll total_width=0;
        for(int id=first[row];id!=-1&&total_width<=m;id=next[id])total_width+=queries[id].right-queries[id].left;
        if(total_width<=m){
            for(int id=first[row];id!=-1;id=next[id]){
                const auto [prefix,l,r]=queries[id];
                answer[id]=std::count_if(top.begin()+l,top.begin()+r,[l](int x){return x<l;});
            }
            continue;
        }
        std::fill(position.begin(),position.end(),-1);
        std::fill(bit.begin(),bit.end(),0);
        for(int j=0;j<m;++j)if(top[j]>=0)position[top[j]]=j;
        for(int id=first[row];id!=-1;){
            int previous=next[id],l=queries[id].left;
            next[id]=bucket[l];
            bucket[l]=id;
            id=previous;
        }
        for(int l=m-1;l>=0;--l){
            if(position[l]>=0)for(unsigned j=position[l]+1;j<=unsigned(m);j+=j&-j)++bit[j];
            for(int id=bucket[l];id!=-1;id=next[id]){
                const int r=queries[id].right;
                int excess=0;
                for(int j=r;j>0;j-=j&-j)excess+=bit[j];
                answer[id]=r-l-excess;
            }
            bucket[l]=-1;
        }
    }
    return answer;
}

string longest_common_subsequence(std::string_view a,std::string_view b){
    if(a.size()>=size_t(INT_MAX)||b.size()>=size_t(INT_MAX))std::abort();
    if(a.empty()||b.empty())return {};
    size_t suffix=0;
    while(suffix<a.size()&&suffix<b.size()&&a[a.size()-1-suffix]==b[b.size()-1-suffix])++suffix;
    const auto common=a.substr(a.size()-suffix);
    a.remove_suffix(suffix);
    b.remove_suffix(suffix);
    if(a.empty()||b.empty())return string(common);
    const int n=a.size(),m=b.size();
    const size_t words=(size_t(m)+63)/64;
    vector<uint64_t> traceback(size_t(n)*words);
    vector<int> dp(size_t(m)+1);
    for(int i=0;i<n;++i){
        int diagonal=0,left=0,j=0;
        const auto character=a[i];
        for(size_t block=0;block<words;++block){
            uint64_t from_above=0;
            const int width=min(64,m-j);
            for(int offset=0;offset<width;++offset,++j){
                const int above=dp[j+1];
                from_above|=uint64_t(above>=left)<<offset;
                left=character==b[j]?diagonal+1:max(above,left);
                dp[j+1]=left;
                diagonal=above;
            }
            traceback[size_t(i)*words+block]=from_above;
        }
    }
    string result;
    result.reserve(dp.back()+suffix);
    int i=n,j=m;
    while(i&&j){
        if(a[i-1]==b[j-1]){result.push_back(a[i-1]);--i;--j;}
        else if((traceback[size_t(i-1)*words+(j-1)/64]>>((j-1)%64))&1)--i;
        else --j;
    }
    std::reverse(result.begin(),result.end());
    result.append(common);
    return result;
}

/*
細かい注意点
先頭からprefix文字のaと、bの0始まり半開区間[left,right)の最長共通部分列を扱う。
長さクエリはSeaweed法でまとめて処理し、入力順に返す。空列・空区間の長さは0。
復元関数は文字列全体同士について、解のうち1つを返す。比較単位はchar。
LCSの復元ではDPの1行と戻り方向のビット列を保持する。どちらかの文字列が空なら空を返す。

使える関数一覧
PrefixSubstringLCSQuery{prefix,left,right}; // 1クエリの指定
prefix_substring_lcs(a,b,queries);           // vector<int>: 各LCS長
longest_common_subsequence(a,b);            // string: LCS自体を1つ O(NM)時間、O(M+N ceil(M/64))領域
N=|a|, M=|b|, Q=クエリ数。有効なクエリの最大prefixをP、最大rightをB、prefixの種類数をRとする。
長さの一括処理は時間O(N+Q+PB+(RB+Q)log(B+2))、領域O(N+B+Q+1)。

基本の関数
auto lengths=prefix_substring_lcs("abc","bacb",{{3,0,3},{2,1,4},{0,0,4}});
assert((lengths==vector<int>{2,2,0}));
assert(longest_common_subsequence("abc","ac")=="ac");
*/
