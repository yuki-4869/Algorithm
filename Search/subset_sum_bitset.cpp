class SubsetSumBitset {
    struct Step { int item, previous; };
    vector<Step> steps_;
    ll unit_=1;

public:
    SubsetSumBitset(const vl& weights,ll limit){
        if(limit<0||limit>INT_MAX||weights.size()>static_cast<size_t>(INT_MAX))std::abort();
        ll cap=0,divisor=0;
        for(ll weight:weights){
            if(weight<0)std::abort();
            if(weight<=limit){
                cap=min(limit,cap+weight);
                if(divisor!=1)divisor=std::gcd(divisor,weight);
            }
        }
        unit_=max(1LL,divisor);
        cap/=unit_;
        steps_.assign(static_cast<size_t>(cap)+1,Step{-1,0});
        if(cap==0)return;

        constexpr ll word_bits=64;
        const ll last_word=cap/word_bits;
        const uint64_t last_mask=UINT64_MAX>>(word_bits-1-cap%word_bits);
        vector<uint64_t> reachable(static_cast<size_t>(last_word)+1,0);
        reachable[0]=1;
        ll upper=0,first_incomplete=0;
        for(int i=0;i<static_cast<int>(weights.size());++i){
            if(weights[i]==0||weights[i]>limit)continue;
            const ll weight=unit_==1?weights[i]:weights[i]/unit_;
            upper=min(cap,upper+weight);
            const ll offset=weight/word_bits;
            const ll shift=weight%word_bits;
            const ll lower=max(offset,first_incomplete);
            for(ll word=upper/word_bits;word>=lower;--word){
                const ll src=word-offset;
                uint64_t shifted=reachable[src]<<shift;
                if(shift!=0&&src>0)shifted|=reachable[src-1]>>(word_bits-shift);
                if(word==last_word)shifted&=last_mask;
                uint64_t fresh=shifted&~reachable[word];
                reachable[word]|=shifted;
                while(fresh!=0){
                    const ll sum=word*word_bits+std::countr_zero(fresh);
                    steps_[sum]={i,static_cast<int>(sum-weight)};
                    fresh&=fresh-1;
                }
            }
            while(first_incomplete<last_word&&reachable[first_incomplete]==UINT64_MAX)++first_incomplete;
            if(first_incomplete==last_word&&reachable[last_word]==last_mask)break;
        }
    }

    bool contains(ll target) const{
        if(target<0)return false;
        if(unit_!=1){
            if(target%unit_!=0)return false;
            target/=unit_;
        }
        return target<static_cast<ll>(steps_.size())&&(target==0||steps_[target].item>=0);
    }

    optional<vl> restore(ll target) const{
        if(!contains(target))return nullopt;
        target/=unit_;
        vl indices;
        while(target!=0){
            const auto [item,previous]=steps_[target];
            indices.push_back(item);
            target=previous;
        }
        reverse(indices.begin(),indices.end());
        return indices;
    }
};

/*
細かい注意点
weightsは非負整数列、各添字は高々1回使用。同じ値でも添字が異なれば別要素。
0<=limit<=INT_MAX、入力長<=INT_MAX。前提外の入力はメッセージなしで停止。
0の要素は復元から省く。和0は空集合。limitを超える和や負の和は照会すると到達不可。
Nは入力長、Dはlimitと対象の重みの総和の小さい方を、対象の正の重みの最大公約数（なければ1）で割った商。追加includeやACLへの依存はない。

使える関数一覧
SubsetSumBitset dp(weights,limit); // 0..limitの部分集合和を前計算、時間O(N+D+N*D/64)、領域O(D)
dp.contains(target);              // bool: 和targetを作れるか、O(1)時間・領域
dp.restore(target);               // optional<vl>: 成功時は昇順の0-indexed添字、失敗時はnullopt。K個復元にO(K)時間・領域、失敗や和0はO(1)

基本の関数
vl weights={0,3,3,8};
SubsetSumBitset dp(weights,12);
assert(dp.contains(6) && !dp.contains(7));
assert((dp.restore(11)==vl{1,3}));
assert(dp.restore(0)->empty() && !dp.restore(7));
*/
