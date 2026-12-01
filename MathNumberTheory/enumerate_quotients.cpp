template<class F>
void enumerate_quotients(uint64_t n,F&& visit){
    auto emit=[&](uint64_t left,uint64_t right,uint64_t quotient){visit(left,right,quotient);};
    for(uint64_t l=1;l<=n;++l){
        uint64_t quotient=n/l;
        if(quotient>=l){
            emit(l,l,quotient);
            continue;
        }
        for(;quotient>1;--quotient){
            const uint64_t r=n/quotient;
            emit(l,r,quotient);
            l=r+1;
        }
        emit(l,n,1);
        return;
    }
}

/*
細かい注意点
1<=i<=nでn/iが等しい最大区間を、lの昇順で処理する。各区間は両端を含む[l,r]。
n=0ならコールバックを呼ばない。n・l・r・商はいずれもuint64_t。

使える関数一覧
enumerate_quotients(n,visit); // void: 各区間でvisit(l,r,quotient)を呼ぶ O(sqrt(n+1))

基本の関数
vector<uint64_t> quotients;
enumerate_quotients(10,[&](uint64_t l,uint64_t r,uint64_t q){
    quotients.push_back(q);
});
if(quotients!=vector<uint64_t>{10,5,3,2,1})std::abort();
*/
