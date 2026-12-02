template<class T,class Compare=std::less<T>>
class DoubleEndedPriorityQueue {
    vector<T> values_;
    Compare compare_;
    bool better(size_t a,size_t b,bool minimum)const{
        return minimum?compare_(values_[a],values_[b]):compare_(values_[b],values_[a]);
    }
    static bool min_level(size_t i){return (std::bit_width(i+1)&1)!=0;}
    size_t largest()const{
        if(values_.size()==1)return 0;
        if(values_.size()==2)return 1;
        return compare_(values_[1],values_[2])?2:1;
    }
    void climb(size_t i,bool minimum){
        while(i>=3){
            size_t ancestor=(i-3)/4;
            if(!better(i,ancestor,minimum))break;
            swap(values_[i],values_[ancestor]);
            i=ancestor;
        }
    }
    void descend(size_t i,bool minimum){
        const size_t n=values_.size();
        while(i<n/2){
            const size_t left=2*i+1,right=left+1;
            size_t best;
            if(right<(n-1)/2){
                const size_t a=2*left+1,b=2*right+1;
                const size_t x=better(a+1,a,minimum)?a+1:a;
                const size_t y=better(b+1,b,minimum)?b+1:b;
                best=better(y,x,minimum)?y:x;
            }else{
                best=left;
                if(right<n&&better(right,best,minimum))best=right;
                for(size_t child=left;child<=right&&child<n/2;++child){
                    const size_t begin=2*child+1,end=std::min(n,begin+2);
                    for(size_t j=begin;j<end;++j)if(better(j,best,minimum))best=j;
                }
            }
            if(!better(best,i,minimum))break;
            swap(values_[best],values_[i]);
            if(best<=right)break;
            const size_t parent=(best-1)/2;
            if(better(parent,best,minimum))swap(values_[parent],values_[best]);
            i=best;
        }
    }
    T remove(size_t i,bool minimum){
        T result=std::move(values_[i]);
        if(i+1==values_.size())values_.pop_back();
        else{
            values_[i]=std::move(values_.back());
            values_.pop_back();
            descend(i,minimum);
        }
        return result;
    }
public:
    explicit DoubleEndedPriorityQueue(vector<T> values={},Compare compare=Compare{})
        :values_(std::move(values)),compare_(std::move(compare)){
        for(size_t i=values_.size()/2;i>0;--i)descend(i-1,min_level(i-1));
    }
    size_t size()const{return values_.size();}
    bool empty()const{return values_.empty();}
    const T& min()const{if(empty())std::abort();return values_.front();}
    const T& max()const{if(empty())std::abort();return values_[largest()];}
    void push(T value){
        size_t i=values_.size();
        values_.push_back(std::move(value));
        if(i==0)return;
        bool minimum=min_level(i);
        const size_t parent=(i-1)/2;
        if(better(i,parent,!minimum)){
            swap(values_[i],values_[parent]);
            i=parent;
            minimum=!minimum;
        }
        climb(i,minimum);
    }
    T pop_min(){if(empty())std::abort();return remove(0,true);}
    T pop_max(){if(empty())std::abort();return remove(largest(),values_.size()==1);}
};

/*
細かい注意点
順序はCompareで定める。デフォルトは昇順。等しい要素を複数登録できる。
空のキューの参照・削除は不可。min/maxの参照はpush/popをまたいで保持しない。
要素の比較・コピー・移動をO(1)として計算量を記載する。
下へ移すとき、4個の孫がそろう段では孫から候補を選ぶ。

使える関数一覧
DoubleEndedPriorityQueue<T,Compare> q(v={},compare={}); // vから構築 O(N)
q.size(), q.empty();                  // 個数・空判定 O(1)
q.push(x);                            // xを追加 償却O(log(N+2))
q.min(), q.max();                     // const T&: 両端の値 O(1)
q.pop_min(), q.pop_max();             // T: 両端の値を削除して返す O(log(N+2))

基本の関数
DoubleEndedPriorityQueue<ll> q({3,1,3});
q.push(8);
assert(q.pop_min()==1 && q.pop_max()==8 && q.size()==2);
*/
