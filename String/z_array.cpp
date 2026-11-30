template<class Sequence>
vector<int> z_array(const Sequence& s){
    if(std::size(s)>size_t(INT_MAX))std::abort();
    int n=std::size(s);
    if(n==0)return {};
    vector<int> z(n);
    z[0]=n;
    int l=0,r=0;
    for(int i=1;i<n;++i){
        int matched=0;
        if constexpr(std::is_integral_v<std::remove_cvref_t<decltype(s[0])>>){
            if(!(s[0]==s[i]))continue;
            matched=1;
        }
        if(i<r){
            matched=z[i-l];
            if(matched<r-i){
                z[i]=matched;
                continue;
            }
            matched=r-i;
        }
        while(matched<n-i&&s[matched]==s[i+matched])++matched;
        z[i]=matched;
        if(i+matched>r){l=i;r=i+matched;}
    }
    return z;
}

/*
細かい注意点
z[i]は列全体と位置iからの接尾列の共通接頭辞長。添字は0始まり。
z[0]=N、空列なら空配列。std::size(s)とs[i]でアクセスでき、要素の等値比較が可能な列を渡す。
文字列リテラルを渡す場合は終端文字を含めないようstring_viewにする。
既知の不一致位置で比較を打ち切る。整数型の列では先頭要素との一致を先に調べる。

使える関数一覧
z_array(s); // vector<int>: 各接尾列との共通接頭辞長 O(N)

基本の関数
auto z=z_array(string_view("ababa"));
auto v=z_array(vector<int>{1,2,1});
if(z!=vector<int>{5,0,3,0,1}||v!=vector<int>{3,0,1})std::abort();
*/
