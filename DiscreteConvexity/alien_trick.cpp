template<class Solve>
LL alien_trick_min(ll k,ll low,ll high,Solve&& solve){
    if(k<0||low>high)std::abort();
    auto evaluate=[&](ll penalty)->pair<LL,ll>{
        auto [cost,count]=solve(penalty);
        if(count<0)std::abort();
        return {cost,count};
    };
    auto [low_cost,low_count]=evaluate(low);
    if(low_count==k)return low_cost-LL(low)*k;
    if(low_count<k||low==high)std::abort();
    auto [high_cost,high_count]=evaluate(high);
    if(high_count==k)return high_cost-LL(high)*k;
    if(high_count>k)std::abort();
    while(LL(high)-low>1){
        const ll mid=std::midpoint(low,high);
        auto [cost,count]=evaluate(mid);
        if(count==k)return cost-LL(mid)*k;
        if(count>k){
            low=mid;
            low_cost=cost;
        }else high=mid;
    }
    return low_cost-LL(low)*k;
}

/*
細かい注意点
回数cごとの最小費用f(c)は整数値で、連続した非負整数区間上で有限かつ離散凸。
solve(lambda)は pair<LL,ll>{min_c(f(c)+lambda*c),最適なcの最大値}を返す。
low<=high、lowでの回数>=k>=highでの回数が必要。kと回数は非負。
solve内の計算と復元後の答えはLLに収まること。罰金と回数の積はLLに拡張する。
基本テンプレートのllとLLを使う。追加includeやACLは不要。

使える関数一覧
LL ans=alien_trick_min(k,low,high,solve); // ちょうどk回の最小費用。罰金幅D=high-lowとしてO(log(D+2))回のsolve、追加O(1)領域

基本の関数
vl a={4,-3,6,-2,5};
auto solve=[&](ll penalty)->pair<LL,ll>{
    pair<LL,ll> prev{},best{};
    for(ll x:a){
        auto take=pair<LL,ll>{prev.first+LL(x)+penalty,prev.second-1};
        prev=best;
        best=min(best,take);
    }
    return {best.first,-best.second};
};
assert(alien_trick_min(2,-100,100,solve)==-5);
*/
