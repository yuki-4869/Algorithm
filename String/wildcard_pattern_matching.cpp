std::vector<bool> wildcard_pattern_matching(std::string_view text,std::string_view pattern){
    if(pattern.size()>text.size())return {};
    if(pattern.empty())return vector<bool>(text.size()+1,true);
    using Value=atcoder::modint998244353;
    constexpr size_t max_transform=1u<<23;
    if(text.size()>max_transform||pattern.size()>(Value::mod()-1)/625||
       text.size()+pattern.size()-1>max_transform)std::abort();

    auto has_wildcard=[](string_view s){
        bool found=false;
        for(char c:s){
            if(c=='*')found=true;
            else if(c<'a'||c>'z')std::abort();
        }
        return found;
    };
    bool wild_text=has_wildcard(text),wild_pattern=has_wildcard(pattern);
    int n=text.size(),m=pattern.size(),starts=n-m+1;
    if((wild_text&&text.find_first_not_of('*')==string_view::npos)||
       (wild_pattern&&pattern.find_first_not_of('*')==string_view::npos))return vector<bool>(starts,true);
    vector<bool> result(starts);
    if(!wild_text&&!wild_pattern){
        vector<int> border(m);
        for(int i=1,j=0;i<m;++i){
            while(j&&pattern[i]!=pattern[j])j=border[j-1];
            if(pattern[i]==pattern[j])++j;
            border[i]=j;
        }
        for(int i=0,j=0;i<n;++i){
            while(j&&text[i]!=pattern[j])j=border[j-1];
            if(text[i]==pattern[j])++j;
            if(j==m){result[i-m+1]=true;j=border[j-1];}
        }
        return result;
    }
    if(m<=64){
        array<std::uint64_t,256> matches{};
        std::uint64_t wild=0;
        for(int j=0;j<m;++j){
            const auto bit=std::uint64_t(1)<<j;
            const auto c=static_cast<unsigned char>(pattern[j]);
            if(c=='*')wild|=bit;
            else matches[c]|=bit;
        }
        for(int c='a';c<='z';++c)matches[c]|=wild;
        matches['*']=UINT64_MAX;
        const auto accept=std::uint64_t(1)<<(m-1);
        std::uint64_t state=0;
        for(int i=0;i<n;++i){
            state=((state<<1)|1)&matches[static_cast<unsigned char>(text[i])];
            if(i>=m-1)result[i-m+1]=(state&accept)!=0;
        }
        return result;
    }

    unsigned length=std::bit_ceil(unsigned(n+m-1));
    vector<Value> frequency(length),a(length),b(length);
    auto sum_term=[&](const array<int,256>& x,const array<int,256>& y,Value scale){
        fill(a.begin()+n,a.end(),Value(0));
        fill(b.begin()+m,b.end(),Value(0));
        for(int i=0;i<n;++i)a[i]=Value::raw(x[static_cast<unsigned char>(text[i])]);
        for(int j=0;j<m;++j)b[m-1-j]=Value::raw(y[static_cast<unsigned char>(pattern[j])]);
        atcoder::internal::butterfly(a);
        atcoder::internal::butterfly(b);
        for(unsigned i=0;i<length;++i)frequency[i]+=scale*a[i]*b[i];
    };
    array<int,256> active{},linear{},square{};
    for(int c='a';c<='z';++c){
        active[c]=1;linear[c]=c-'a';square[c]=linear[c]*linear[c];
    }
    if(wild_pattern)sum_term(square,active,1);
    sum_term(linear,linear,-2);
    if(wild_text)sum_term(active,square,1);
    atcoder::internal::butterfly_inv(frequency);
    if(wild_text&&wild_pattern){
        for(int i=0;i<starts;++i)result[i]=frequency[i+m-1]==Value(0);
        return result;
    }

    Value normalizer=length;
    if(!wild_text){
        Value total=0;
        for(unsigned char c:pattern)total+=Value::raw(square[c]);
        for(int i=0;i<starts;++i)result[i]=frequency[i+m-1]+normalizer*total==Value(0);
    }else{
        Value total=0;
        for(int i=0;i<m;++i)total+=Value::raw(square[static_cast<unsigned char>(text[i])]);
        for(int i=0;i<starts;++i){
            result[i]=frequency[i+m-1]+normalizer*total==Value(0);
            if(i+1<starts)total+=Value::raw(square[static_cast<unsigned char>(text[i+m])])
                                 -Value::raw(square[static_cast<unsigned char>(text[i])]);
        }
    }
    return result;
}

/*
細かい注意点
英小文字と*。両側にある*が任意の1文字に一致する。返り値添字iは開始位置。
パターンが空なら全境界が一致、テキストより長いなら空配列。
0<|T|<=|S|の場合、|S|+|T|-1<=2^23、625|T|<998244353。codecfではatcoder/convolutionを追加。
ワイルドカードがありパターン長64以下なら、64 bitのビット並列で照合する。

使える関数一覧
wildcard_pattern_matching(text,pattern); // vector<bool>: 開始位置ごとの一致判定
                                         // 時間O((N+M)log(N+M+2))、パターン長64以下はO(N+M)、領域O(N+M)

基本の関数
auto match=wildcard_pattern_matching("a*ca","a*");
if(match!=std::vector<bool>{true,true,false})std::abort();
string text(90,'a'),pattern(65,'a');
text[8]=pattern[5]='*';
if(wildcard_pattern_matching(text,pattern)!=vector<bool>(26,true))std::abort();
*/
