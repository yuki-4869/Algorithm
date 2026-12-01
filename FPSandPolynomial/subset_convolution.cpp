namespace subset_convolution_detail {
    template<class T>
    optional<std::vector<T>> sparse_product(const std::vector<T>& f,const std::vector<T>& g,int bits){
        const std::size_t size=f.size();
        const auto cutoff=std::min<std::size_t>(64,std::size_t(bits+1)*std::size_t(bits+1)/4+1);
        const std::vector<T>* sparse=&f;
        const std::vector<T>* dense=&g;
        std::vector<std::size_t> nonzero;
        nonzero.reserve(cutoff+1);
        const auto collect=[&](const std::vector<T>& values){
            nonzero.clear();
            for(std::size_t i=0;i<size;++i){
                if(values[i]==T(0))continue;
                nonzero.push_back(i);
                if(nonzero.size()>cutoff)break;
            }
            return nonzero.size()<=cutoff;
        };
        bool use_direct=collect(*sparse);
        if(!use_direct){
            std::swap(sparse,dense);
            use_direct=collect(*sparse);
        }
        if(use_direct){
            std::vector<T> polynomial(size);
            const auto full=size-1;
            for(auto mask:nonzero){
                const auto available=full^mask;
                auto sub=available;
                while(true){
                    polynomial[mask|sub]+=(*sparse)[mask]*(*dense)[sub];
                    if(sub==0)break;
                    sub=(sub-1)&available;
                }
            }
            return polynomial;
        }
        return nullopt;
    }
}

template<class T>
std::vector<T> subset_convolution(const std::vector<T>& f, const std::vector<T>& g) {
    const std::size_t size = f.size();
    if (g.size() != size || !std::has_single_bit(size)) std::abort();
    const int bits = std::bit_width(size)-1;
    if constexpr(atcoder::internal::is_static_modint<T>::value){
        auto sparse=subset_convolution_detail::sparse_product(f,g,bits);
        if(sparse)return std::move(*sparse);
    }
    const std::size_t rows = bits+1;
    if (size > f.max_size()/rows) std::abort();
    std::vector<T> left(size*rows,T(0)), right(size*rows,T(0));
    std::vector<unsigned char> weight(size);
    for (std::size_t mask = 0; mask < size; ++mask) {
        weight[mask] = std::popcount(mask);
        const auto index = size*weight[mask]+mask;
        left[index] = f[mask];
        right[index] = g[mask];
    }
    std::fill_n(left.begin(),size,f[0]);
    std::fill_n(right.begin(),size,g[0]);

    for (std::size_t step = 1; step < size; step *= 2) {
        for (int rank = 1; rank < bits; ++rank) {
            auto* a = left.data()+rank*size;
            auto* b = right.data()+rank*size;
            for (std::size_t offset = 0; offset < size; offset += 2*step) {
                for (std::size_t i = offset; i < offset+step; ++i) {
                    a[i+step] += a[i];
                    b[i+step] += b[i];
                }
            }
        }
    }
    std::vector<T> result(size), layer(size);
    constexpr bool batched=atcoder::internal::is_static_modint<T>::value;
    std::vector<std::uint64_t> sums(batched?size:0);
    for (int degree = 0; degree <= bits; ++degree) {
        if constexpr(batched){
            constexpr auto modulus=std::uint64_t(T::mod());
            constexpr auto max_product=(modulus-1)*(modulus-1);
            constexpr auto batch=max_product==0?UINT64_MAX:(UINT64_MAX-(modulus-1))/max_product;
            std::fill(sums.begin(),sums.end(),0);
            std::uint64_t terms=0;
            for(int rank=0;rank<=degree;++rank){
                const auto* a=left.data()+rank*size;
                const auto* b=right.data()+(degree-rank)*size;
                for(std::size_t mask=0;mask<size;++mask)
                    sums[mask]+=std::uint64_t(a[mask].val())*b[mask].val();
                if(++terms==batch&&rank<degree){
                    for(auto& sum:sums)sum%=modulus;
                    terms=0;
                }
            }
            for(std::size_t mask=0;mask<size;++mask)layer[mask]=T::raw(sums[mask]%modulus);
        }else{
            std::fill(layer.begin(),layer.end(),T(0));
            for (int rank = 0; rank <= degree; ++rank) {
                const auto* a = left.data()+rank*size;
                const auto* b = right.data()+(degree-rank)*size;
                for (std::size_t mask = 0; mask < size; ++mask) layer[mask] += a[mask]*b[mask];
            }
        }
        for (std::size_t step = 1; step < size; step *= 2) {
            for (std::size_t offset = 0; offset < size; offset += 2*step) {
                for (std::size_t i = offset; i < offset+step; ++i) layer[i+step] -= layer[i];
            }
        }
        for (std::size_t mask = 0; mask < size; ++mask) {
            if (weight[mask] == degree) result[mask] = layer[mask];
        }
    }
    return result;
}

/*
細かい注意点
配列長は両方とも2^N。添字は部分集合のビットマスク。
加算・減算・乗算を使う。整数型では途中の値も型に収まること。modintを使える。
T=boolの代わりに、必要な環の演算を持つ型を使う。
static_modintで一方の非零項が少なければ、互いに素になる相手マスクを直接走査する。

使える関数一覧
subset_convolution(f,g); // vector<T>: h[S]=sum_{A subset S} f[A]*g[S xor A]
                         // 時間O((N+1)^2*2^N)、追加領域O((N+1)*2^N)

基本の関数
std::vector<mint> f={1,2,3,4},g={5,6,7,8};
auto h=subset_convolution(f,g);
if(h[3]!=60)std::abort();
*/
