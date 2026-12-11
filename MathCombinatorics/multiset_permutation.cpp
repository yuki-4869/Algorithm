template<class T>
class MultisetPermutation{
    vector<T> values_;
    vector<int> counts_;
    int n_;
    LL total_;

    static LL factorial(int n){
        LL result=1;
        for(int i=2;i<=n;++i)result*=i;
        return result;
    }

public:
    explicit MultisetPermutation(const vector<T>& values){
        if(values.size()>33)std::abort();
        n_=values.size();
        auto sorted=values;
        sort(sorted.begin(),sorted.end());
        for(const auto& value:sorted){
            if(values_.empty()||values_.back()<value){
                values_.push_back(value);
                counts_.push_back(0);
            }
            ++counts_.back();
        }
        total_=factorial(n_);
        for(int count:counts_)total_/=factorial(count);
    }

    LL count() const{return total_;}

    optional<LL> rank(const vector<T>& order) const{
        if(order.size()!=size_t(n_))return nullopt;
        auto counts=counts_;
        LL ways=total_,result=0;
        int remaining=n_;
        for(const auto& value:order){
            auto it=lower_bound(values_.begin(),values_.end(),value);
            if(it==values_.end()||value<*it)return nullopt;
            const int index=it-values_.begin();
            if(counts[index]==0)return nullopt;
            for(int i=0;i<index;++i)result+=ways*counts[i]/remaining;
            ways=ways*counts[index]/remaining;
            --counts[index];
            --remaining;
        }
        return result;
    }

    optional<vector<T>> kth(LL rank) const{
        if(rank<0||rank>=total_)return nullopt;
        auto counts=counts_;
        LL ways=total_;
        vector<T> result;
        result.reserve(n_);
        for(int remaining=n_;remaining>0;--remaining){
            for(int i=0;i<(int)values_.size();++i){
                const LL block=ways*counts[i]/remaining;
                if(rank<block){
                    result.push_back(values_[i]);
                    ways=block;
                    --counts[i];
                    break;
                }
                rank-=block;
            }
        }
        return result;
    }
};

/*
細かい注意点
長さNは0以上33以下。LLは基本テンプレートの符号付き128ビット整数。
順位は0-indexed。Tのoperator<で比較し、順序上同値の要素は同じ値として扱う。
空列から作れる順列は空列1通り。Uは順序上異なる値の個数。

使える関数一覧
MultisetPermutation<T> perm(values); // vector<T>から構築 O(N log(N+1))
perm.count(); // LL: 異なる順列の総数 O(1)
perm.rank(order); // optional<LL>: orderの辞書順順位。多重集合が違えばnullopt O(NU)
perm.kth(k); // optional<vector<T>>: 順位kの順列。kが範囲外ならnullopt O(NU)

基本の関数
MultisetPermutation<char> perm({'a','a','b'});
assert(perm.count()==3);
assert(perm.kth(1).value()==vector<char>({'a','b','a'}));
assert(perm.rank({'b','a','a'})==2);
*/
