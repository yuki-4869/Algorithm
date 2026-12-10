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
        const U residue=base%mod;
        if(height==1||residue<=1)return residue;
        if(height==2)return PollardRho::mod_pow(residue,base,mod);
        U phi=mod;
        if(std::has_single_bit(mod))phi>>=1;
        else for(const auto& [prime,count]:PollardRho::factorize_count(mod))phi-=phi/prime;
        const U e=solve(base,height-1,phi);
        if(std::gcd(residue,mod)==1||capped(base,height-1,phi)<phi)
            return PollardRho::mod_pow(residue,e,mod);
        if(e<=UINT64_MAX-phi)return PollardRho::mod_pow(residue,e+phi,mod);
        return PollardRho::mod_mul(PollardRho::mod_pow(residue,e,mod),
                                  PollardRho::mod_pow(residue,phi,mod),mod);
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
法が2冪ならφを直接求める。補正後の指数がuint64_tに収まるときは1回の冪乗で計算する。

使える関数一覧
tetration_mod(a,h,m); // uint64_t: a ↑↑ h のmでの剰余

基本の関数
assert(tetration_mod(2,4,1000)==536);
assert(tetration_mod(0,2,8)==1);
*/
