vector<int> prefix_function(string_view s){
    if(s.size()>size_t(INT_MAX))std::abort();
    vector<int> border(s.size());
    for(size_t i=1;i<s.size();++i){
        int length=border[i-1];
        while(length>0&&s[length]!=s[i])length=border[length-1];
        border[i]=length+(s[length]==s[i]);
    }
    return border;
}

vl kmp_search(string_view text,string_view pattern){
    if(text.size()>size_t(INT_MAX))std::abort();
    if(pattern.empty()){
        vl positions(text.size()+1);
        iota(positions.begin(),positions.end(),0LL);
        return positions;
    }
    if(pattern.size()>text.size())return {};
    const auto border=prefix_function(pattern);
    const int m=pattern.size();
    vl positions;
    int length=0;
    for(size_t i=0;i<text.size();++i){
        while(length>0&&pattern[length]!=text[i])length=border[length-1];
        if(pattern[length]==text[i])++length;
        if(length==m){
            positions.push_back(ll(i)+1-m);
            length=border[m-1];
        }
    }
    return positions;
}

/*
細かい注意点
string_viewでbyte単位に比較する。最大入力長はINT_MAX（照会でパターンが本文より長い場合は空を返す）。
border[i]はs[0..i]の最長の真の接頭辞かつ接尾辞の長さ。存在しなければ0。
検索結果は0-indexedの昇順。重複する区間も返す。空パターンは0..text.size()の全位置に現れる。

使える関数一覧
prefix_function(s);        // vector<int>: 各接頭辞のborder O(N)時間・領域
kmp_search(text,pattern);   // vl: 全出現の開始添字 O(N+M)時間、返り値を除く追加領域O(M)

基本の関数
assert((prefix_function("ababa")==vector<int>{0,0,1,2,3}));
assert((kmp_search("ababa","aba")==vl{0,2}));
*/
