namespace SternBrocot {
using Fraction = std::pair<long long,long long>;
using Path = std::vector<std::pair<char,long long>>;

namespace detail {
struct Steps {
    long long num,den;
    explicit Steps(Fraction value):num(value.first),den(value.second){
        if(num<=0||den<=0)std::abort();
    }
    bool empty()const{return num==den;}
    std::pair<char,long long> take(){
        if (num < den) {
            const long long count = (den-1)/num;
            den -= count*num;
            return {'L',count};
        }
        const long long count=(num-1)/den;
        num-=count*den;
        return {'R',count};
    }
};

long long narrow(__int128 value) {
    if (value > LLONG_MAX) std::abort();
    return static_cast<long long>(value);
}

struct Bounds {
    Fraction lower{0,1},upper{1,0};
    void add(char dir,long long count){
        auto& bound=dir=='L'?upper:lower;
        const auto& other=dir=='L'?lower:upper;
        bound={narrow(bound.first+static_cast<__int128>(count)*other.first),
               narrow(bound.second+static_cast<__int128>(count)*other.second)};
    }
    Fraction mediant()const{
        return {narrow(static_cast<__int128>(lower.first)+upper.first),
                narrow(static_cast<__int128>(lower.second)+upper.second)};
    }
};

std::pair<Fraction,Fraction> boundaries(const Path& path) {
    Bounds bounds;
    for (auto [dir,count] : path) {
        if (count <= 0 || (dir != 'L' && dir != 'R')) std::abort();
        bounds.add(dir,count);
    }
    return {bounds.lower,bounds.upper};
}
}

Path encode(Fraction fraction){
    detail::Steps steps(fraction);
    Path path;
    while(!steps.empty())path.push_back(steps.take());
    return path;
}

Fraction decode(const Path& path) {
    const auto [lo,hi] = detail::boundaries(path);
    return {detail::narrow(static_cast<__int128>(lo.first)+hi.first),
            detail::narrow(static_cast<__int128>(lo.second)+hi.second)};
}

Fraction lca(Fraction a, Fraction b) {
    detail::Steps first(a),second(b);
    detail::Bounds bounds;
    while(!first.empty()&&!second.empty()){
        const auto [dir,count]=first.take();
        const auto [other,length]=second.take();
        if(dir!=other)break;
        bounds.add(dir,std::min(count,length));
        if(count!=length)break;
    }
    return bounds.mediant();
}

std::optional<Fraction> ancestor(Fraction fraction, long long depth) {
    if (depth < 0) std::abort();
    detail::Steps steps(fraction);
    detail::Bounds bounds;
    while(depth!=0&&!steps.empty()){
        const auto [dir,count]=steps.take();
        const long long used = std::min(depth,count);
        bounds.add(dir,used);
        depth -= used;
    }
    if (depth != 0) return std::nullopt;
    return bounds.mediant();
}

std::pair<Fraction,Fraction> range(Fraction fraction) {
    detail::Steps steps(fraction);
    detail::Bounds bounds;
    while(!steps.empty()){
        const auto [dir,count]=steps.take();
        bounds.add(dir,count);
    }
    return {bounds.lower,bounds.upper};
}
}

/*
細かい注意点
分数は{分子,分母}。入力は両方正のlong longで、約分前でも可。復元結果は既約分数。
根は1/1で深さ0。経路は{方向,連続回数}の列。方向はL・R、連続回数は正。
decodeの復元結果がlong longに収まること。rangeは開区間の両端で、0は{0,1}、+∞は{1,0}。
Kは連長圧縮後の経路の長さ。encodeで得るKは分子・分母の最大値の対数以下のオーダー。

使える関数一覧
SternBrocot::encode(f);        // Path: 根からの圧縮経路 O(K)
SternBrocot::decode(path);     // Fraction: 経路の終点 O(K)
SternBrocot::lca(f,g);        // Fraction: 最近共通祖先 O(1+min(K_f,K_g))、追加領域O(1)
SternBrocot::ancestor(f,d);   // optional<Fraction>: 深さdの祖先。深すぎればnullopt O(K)
SternBrocot::range(f);        // pair<Fraction,Fraction>: 部分木の開区間 O(K)

基本の関数
SternBrocot::Fraction f{5,3};
auto path=SternBrocot::encode(f);
if(SternBrocot::decode(path)!=f)std::abort();
if(SternBrocot::lca(f,{3,2})!=SternBrocot::Fraction{3,2})std::abort();
*/
