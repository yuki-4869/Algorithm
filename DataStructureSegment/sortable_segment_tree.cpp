template<class S,auto op,auto e>
class SortableSegmentTree{
    using Key=std::uint64_t;
    struct Node{
        int left=0,right=0,size=0;
        S forward,backward;
    };
    struct Block{int root;bool descending;};
    std::vector<Node> nodes_;
    std::vector<int> available_;
    std::map<int,Block> blocks_;
    atcoder::segtree<S,op,e> products_;
    int n_,bits_;

    static int length(std::size_t n){
        if(n>static_cast<std::size_t>(1<<28))std::abort();
        return n;
    }
    int make(Node node){
        if(!available_.empty()){
            const int v=available_.back();available_.pop_back();
            nodes_[v]=std::move(node);
            return v;
        }
        if(nodes_.size()>=INT_MAX)std::abort();
        nodes_.push_back(std::move(node));
        return nodes_.size()-1;
    }
    Node combined(int l,int r)const{
        return {l,r,nodes_[l].size+nodes_[r].size,
            op(nodes_[l].forward,nodes_[r].forward),op(nodes_[r].backward,nodes_[l].backward)};
    }
    int singleton(Key key,const S& value){
        if(bits_<64&&(key>>bits_))std::abort();
        int v=make({0,0,1,value,value});
        for(int b=0;b<bits_;++b)
            v=make((key>>b)&1?combined(0,v):combined(v,0));
        return v;
    }
    void release(int v){
        while(v){
            if(nodes_[v].size!=1)std::abort();
            available_.push_back(v);
            v=nodes_[v].left?nodes_[v].left:nodes_[v].right;
        }
    }
    std::pair<int,int> split(int v,int k){
        if(k==0)return {0,v};
        if(k==nodes_[v].size)return {v,0};
        const int l=nodes_[v].left,r=nodes_[v].right,t=nodes_[l].size;
        if(k<=t){
            const auto [a,b]=split(l,k);
            nodes_[v]=combined(a,0);
            return {v,make(combined(b,r))};
        }
        const auto [a,b]=split(r,k-t);
        nodes_[v]=combined(l,a);
        return {v,make(combined(0,b))};
    }
    int unite(int a,int b){
        if(!a||!b)return a|b;
        if(!nodes_[a].left&&!nodes_[a].right)std::abort();
        const int l=unite(nodes_[a].left,nodes_[b].left),r=unite(nodes_[a].right,nodes_[b].right);
        nodes_[a]=combined(l,r);
        available_.push_back(b);
        return a;
    }
    S product(const Block& block)const{
        const auto& node=nodes_[block.root];
        return block.descending?node.backward:node.forward;
    }
    using Iterator=typename std::map<int,Block>::iterator;
    Iterator split_block(Iterator first,int pos){
        const int k=pos-first->first;
        if(k==0)return first;
        auto& block=first->second;
        const int front=block.descending?nodes_[block.root].size-k:k;
        auto [l,r]=split(block.root,front);
        if(block.descending)std::swap(l,r);
        block.root=l;
        auto it=blocks_.emplace_hint(std::next(first),pos,Block{r,block.descending});
        products_.set(first->first,product(block));
        products_.set(pos,product(it->second));
        return it;
    }
    Iterator boundary(int pos){
        if(pos==n_)return blocks_.end();
        return split_block(std::prev(blocks_.upper_bound(pos)),pos);
    }
    void check(int l,int r)const{if(l<0||l>r||r>n_)std::abort();}

public:
    explicit SortableSegmentTree(const std::vector<std::pair<Key,S>>& values,int bits=31)
        :nodes_{{0,0,0,e(),e()}},n_(length(values.size())),bits_(bits){
        if(bits_<0||bits_>64)std::abort();
        std::vector<S> flat;
        flat.reserve(n_);
        nodes_.reserve(std::size_t(n_)*(bits_+1)+1);
        for(int i=0;i<n_;++i){
            const auto& [key,value]=values[i];
            blocks_.emplace_hint(blocks_.end(),i,Block{singleton(key,value),false});
            flat.push_back(value);
        }
        products_=atcoder::segtree<S,op,e>(flat);
    }
    int size()const{return n_;}
    S all_prod()const{return products_.all_prod();}
    std::pair<Key,S> get(int i)const{
        if(i<0||i>=n_)std::abort();
        const auto it=std::prev(blocks_.upper_bound(i));
        int v=it->second.root,k=i-it->first;
        if(it->second.descending)k=nodes_[v].size-1-k;
        Key key=0;
        for(int b=bits_-1;b>=0;--b){
            const int l=nodes_[v].left,t=nodes_[l].size;
            if(k<t)v=l;
            else{k-=t;v=nodes_[v].right;key|=Key(1)<<b;}
        }
        return {key,nodes_[v].forward};
    }
    void set(int i,Key key,const S& value){
        if(i<0||i>=n_)std::abort();
        auto it=boundary(i);
        boundary(i+1);
        release(it->second.root);
        it->second={singleton(key,value),false};
        products_.set(i,value);
    }
    S prod(int l,int r){
        check(l,r);
        if(l==r)return e();
        boundary(l);boundary(r);
        return products_.prod(l,r);
    }
    void sort(int l,int r,bool descending=false){
        check(l,r);
        if(r-l<=1)return;
        const auto block=std::prev(blocks_.upper_bound(l));
        if(block->second.descending==descending&&r-block->first<=nodes_[block->second.root].size)return;
        auto first=split_block(block,l),last=boundary(r);
        for(auto it=std::next(first);it!=last;){
            first->second.root=unite(first->second.root,it->second.root);
            products_.set(it->first,e());
            it=blocks_.erase(it);
        }
        first->second.descending=descending;
        products_.set(l,product(first->second));
    }
};

/*
細かい注意点
0-indexed、区間は[l,r)。キーと値を組にして並べ替える。現在のキーは全て相異なること。
キーの有効範囲は0以上2^bits未満。bitsは0..64。opは結合的、eは単位元。
区間積は位置の昇順にopを適用する。非可換も可。prodは区間の境界で内部のブロックを分ける。
codecfではatcoder/segtreeを有効にする。Nは長さ、Bはbits、Qは操作数。
構築O(N(B+1))、領域O(N(B+1)+1)。get・set・prodはO(B+log(N+2)+1)。
sortを含めたQ操作と構築は合計O((N+Q)(B+log(N+2)+1))。1回のsortは複数ブロックを併合する。

使える関数一覧
SortableSegmentTree<S,op,e> seg(values,bits=31); // vector<pair<uint64_t,S>>を順に並べる
seg.size();                           // int: 長さ O(1)
seg.get(i);                           // pair<uint64_t,S>: 位置iのキーと値
seg.set(i,key,value);                 // キーと値を代入
seg.prod(l,r);                        // S: 位置順の区間積
seg.all_prod();                       // S: 全体の積 O(1)
seg.sort(l,r,descending=false);       // キーで昇順。trueなら降順

基本の関数
auto join=[](string a,string b){return a+b;};
auto unit=[](){return string{};};
SortableSegmentTree<string,join,unit> seg({{4,"a"},{1,"b"},{3,"c"}},4);
seg.sort(0,3);
if(seg.all_prod()!="bca"||seg.get(1).first!=3)std::abort();
seg.sort(1,3,true);
if(seg.prod(1,3)!="ac")std::abort();
*/
