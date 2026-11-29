template<class Sequence>
vector<int> z_array(const Sequence& s){
    if(std::size(s)>size_t(INT_MAX))std::abort();
    int n=std::size(s);
    if(n==0)return {};
    vector<int> z(n);
    z[0]=n;
    int l=0,r=0;
    for(int i=1;i<n;++i){
        if(i<r)z[i]=min(r-i,z[i-l]);
        while(z[i]<n-i&&s[z[i]]==s[i+z[i]])++z[i];
        if(i+z[i]>r){l=i;r=i+z[i];}
    }
    return z;
}

/*
細かい注意点
z[i]は列全体と位置iからの接尾列の共通接頭辞長。添字は0始まり。
z[0]=N、空列なら空配列。std::size(s)とs[i]でアクセスでき、要素の等値比較が可能な列を渡す。
文字列リテラルを渡す場合は終端文字を含めないようstring_viewにする。

使える関数一覧
z_array(s); // vector<int>: 各接尾列との共通接頭辞長 O(N)

基本の関数
auto z=z_array(string_view("ababa"));
auto v=z_array(vector<int>{1,2,1});
if(z!=vector<int>{5,0,3,0,1}||v!=vector<int>{3,0,1})std::abort();
*/
