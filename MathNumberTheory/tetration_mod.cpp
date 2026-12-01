namespace tetration_mod_detail {
    using U=std::uint64_t;
    U capped(U base,U height,U cap){
        if(cap<=1)return cap;
        if(height==0)return 1;
        U exponent=0,value=1;
        while(value<cap){
            ++exponent;
            if(value>(cap-1)/base)break;
            value*=base;
        }
        const U e=capped(base,height-1,exponent);
        if(e>=exponent)return cap;
        U result=1;
        for(U i=0;i<e;++i)result*=base;
        return result;
    }
    U solve(U base,U height,U mod){
        if(mod==1)return 0;
        if(height==0)return 1;
        if(height==1)return base%mod;
        U phi=mod;
        for(const auto& [prime,count]:PollardRho::factorize_count(mod))phi-=phi/prime;
        const U e=solve(base,height-1,phi);
        U result=PollardRho::mod_pow(base%mod,e,mod);
        if(capped(base,height-1,phi)==phi){
            result=PollardRho::mod_mul(result,PollardRho::mod_pow(base%mod,phi,mod),mod);
        }
        return result;
    }
}

inline std::uint64_t tetration_mod(std::uint64_t base,std::uint64_t height,std::uint64_t mod){
    if(mod==0)std::abort();
    if(base==0)return (height%2==0)%mod;
    if(base==1)return 1%mod;
    return tetration_mod_detail::solve(base,height,mod);
}

/*
細かい注意点
miller_rabin_pollard_rho.cppを先に貼る。引数はuint64_tで、法Mは正。
高さ0の冪塔は1。0^0=1とし、底0では高さが偶数なら1、奇数なら0。
底と法が互いに素でない場合にも対応。フェルマーの小定理を直接適用せず、指数の大きさを判定する。
時間はEulerのφで法を縮める各段の素因数分解時間の和とO(log^2(M+1))。追加領域O(log(M+1))。

使える関数一覧
tetration_mod(a,h,m); // uint64_t: a ↑↑ h のmでの剰余

基本の関数
assert(tetration_mod(2,4,1000)==536);
assert(tetration_mod(0,2,8)==1);
*/
