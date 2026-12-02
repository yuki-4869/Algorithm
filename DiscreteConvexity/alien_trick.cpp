namespace alien_trick_detail {
template<bool Maximize,class Solve>
LL exact_count(ll k,ll low,ll high,Solve&& solve){
    if(k<0||low>high)std::abort();
    auto evaluate=[&](ll penalty)->pair<LL,ll> {
        auto [cost,count]=solve(penalty);
        if(count<0)std::abort();
        return {cost,count};
    };
    auto recover=[k](LL value,ll penalty)->LL {
        if constexpr(Maximize)return value+LL(penalty)*k;
        else return value-LL(penalty)*k;
    };
    auto [low_cost,low_count]=evaluate(low);
    if(low_count==k)return recover(low_cost,low);
    if(low_count<k||low==high)std::abort();
    auto [high_cost,high_count]=evaluate(high);
    if(high_count==k)return recover(high_cost,high);
    if(high_count>k)std::abort();
    while(LL(high)-low>1){
        const ll mid=std::midpoint(low,high);
        auto [cost,count]=evaluate(mid);
        if(count==k)return recover(cost,mid);
        if(count>k){
            low=mid;
            low_cost=cost;
        }else high=mid;
    }
    return recover(low_cost,low);
}
}

template<class Solve>
LL alien_trick_min(ll k,ll low,ll high,Solve&& solve){
    return alien_trick_detail::exact_count<false>(k,low,high,std::forward<Solve>(solve));
}

template<class Solve>
LL alien_trick_max(ll k,ll low,ll high,Solve&& solve){
    return alien_trick_detail::exact_count<true>(k,low,high,std::forward<Solve>(solve));
}

/*
細かい注意点
実現可能な回数cは連続した非負整数区間。回数別の最適値f(c)は整数。
最小化ではfが離散凸で、solve(lambda)は{min_c(f(c)+lambda*c),最適なcの最大値}。
最大化ではfが離散凹で、solve(lambda)は{max_c(f(c)-lambda*c),最適なcの最大値}。
solveの返り値はpair<LL,ll>。どちらも罰金が増えると最適回数は増えない。
low<=high、lowでの回数>=k>=highでの回数が必要。kと回数は非負。
solve内の計算と復元後の答えはLLに収まること。罰金と回数の積はLLに拡張する。
基本テンプレートのllとLLを使う。追加includeやACLは不要。

使える関数一覧
LL ans=alien_trick_min(k,low,high,solve); // ちょうどk回の最小費用。罰金幅D=high-lowとしてO(log(D+2))回のsolve、追加O(1)領域
LL ans=alien_trick_max(k,low,high,solve); // ちょうどk回の最大得点。同じ計算量

基本の関数
vl a={4,-3,6,-2,5};
auto solve_min=[&](ll penalty)->pair<LL,ll>{
    pair<LL,ll> prev{},best{};
    for(ll x:a){
        auto take=pair<LL,ll>{prev.first+LL(x)+penalty,prev.second-1};
        prev=best;
        best=min(best,take);
    }
    return {best.first,-best.second};
};
assert(alien_trick_min(2,-100,100,solve_min)==-5);
auto solve_max=[&](ll penalty)->pair<LL,ll>{
    pair<LL,ll> prev{},best{};
    for(ll x:a){
        auto take=pair<LL,ll>{prev.first+LL(x)-penalty,prev.second+1};
        prev=best;
        best=max(best,take);
    }
    return best;
};
assert(alien_trick_max(2,-100,100,solve_max)==11);
*/
