inline ll min_mod_linear(ll n,ll m,ll a,ll b){
    if(n<=0||m<=0)std::abort();
    auto residue=[](ll x,ll mod){x%=mod;return x<0?x+mod:x;};
    a=residue(a,m);b=residue(b,m);
    ll answer=b;
    while(answer!=0&&n>1&&a!=0){
        if(a>m/2){
            b=(static_cast<__int128>(a)*(n-1)+b)%m;
            a=m-a;
            answer=min(answer,b);
        }
        const ll wraps=(static_cast<__int128>(a)*(n-1)+b)/m;
        if(wraps==0)break;
        const ll next_a=residue(-m,a),next_b=residue(b-m,a);
        n=wraps;m=a;a=next_a;b=next_b;
        answer=min(answer,b);
    }
    return answer;
}

/*
細かい注意点
n,mは正のlong long。a,bに負数も指定できる。剰余は[0,m)で扱う。
進行方向を選び直し、剰余が折り返す各位置の候補をより小さい法へ帰着する。
a*x+bの途中計算は__int128を使う。

使える関数一覧
min_mod_linear(n,m,a,b); // ll: 0<=x<nでの(a*x+b) mod mの最小値 O(log(m+1))時間・O(1)領域

基本の関数
assert(min_mod_linear(4,11,-3,7)==1);
*/
