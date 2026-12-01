optional<uint64_t> primitive_root_prime(uint64_t prime){
    if(!PollardRho::is_prime(prime))return std::nullopt;
    if(prime==2)return 1;
    auto factors=PollardRho::factorize(prime-1);
    factors.erase(std::unique(factors.begin(),factors.end()),factors.end());
    for(uint64_t g=2;g<prime;++g){
        bool primitive=true;
        for(auto factor:factors)if(PollardRho::mod_pow(g,(prime-1)/factor,prime)==1){
            primitive=false;
            break;
        }
        if(primitive)return g;
    }
    return std::nullopt;
}

/*
細かい注意点
miller_rabin_pollard_rho.cppを先に貼る。uint64_tの素数法pの最小の原始根を求める。
p=2では1。pが素数でなければnullopt。
p-1の各相異なる素因数qについてg^((p-1)/q)を調べる。素因数分解は乱択。

使える関数一覧
primitive_root_prime(p); // optional<uint64_t>: 最小原始根またはnullopt
素因数分解に加え、候補G個・相異なる素因数K個でO(GK log p)時間、追加領域O(log p)。

基本の関数
auto g=primitive_root_prime(17);
assert(g&&*g==3&&!primitive_root_prime(15));
*/
