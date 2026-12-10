struct PickLatticePoints {
    LL twice_area,interior,boundary;
};

PickLatticePoints pick_lattice_points(const vp& polygon){
    if(polygon.size()<3||polygon.size()>size_t(INT_MAX))std::abort();
    constexpr ll bound=100000000000000LL;
    LL area=0,boundary=0;
    pll previous=polygon.back();
    for(const auto& current:polygon){
        const auto [x,y]=current;
        if(x<-bound||x>bound||y<-bound||y>bound)std::abort();
    }
    for(const auto& [x,y]:polygon){
        const auto [u,v]=previous;
        area+=LL(u)*y-LL(v)*x;
        boundary+=std::gcd(x-u,y-v);
        previous={x,y};
    }
    if(area<0)area=-area;
    const LL internal_twice=area+2-boundary;
    if(area==0||internal_twice<0||internal_twice%2!=0)std::abort();
    return {area,internal_twice/2,boundary};
}

/*
細かい注意点
穴のない単純な格子多角形を時計回りまたは反時計回りの頂点順で渡す。凸でなくても可。
頂点数3..INT_MAX、座標の絶対値は10^14以下。終点に始点を重ねて渡してもよい。
自己交差や穴は検査しない。面積が0の退化多角形は前提外。すべての返り値はLL。

使える関数一覧
pick_lattice_points(poly); // PickLatticePoints{twice_area,interior,boundary}
時間O(N log(C+2))、追加領域O(1)。Cは座標の絶対値の最大値。

基本の関数
vp rect={{0,0},{3,0},{3,2},{0,2}};
auto [twice_area,interior,boundary]=pick_lattice_points(rect);
assert(twice_area==12&&interior==2&&boundary==10);
*/
