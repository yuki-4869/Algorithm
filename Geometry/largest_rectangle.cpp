struct HistogramRectangleResult{
    LL area;
    int l,r;
    ll height;
};

HistogramRectangleResult largest_histogram_rectangle(const vl& heights){
    if(heights.size()>static_cast<size_t>(INT_MAX))std::abort();
    const int n=static_cast<int>(heights.size());
    HistogramRectangleResult best{};
    vector<pair<int,ll>> bars;
    bars.reserve(n);
    for(int i=0;;++i){
        const ll height=i==n?0:heights[i];
        if(height<0)std::abort();
        int l=i;
        while(!bars.empty()&&bars.back().second>height){
            const auto [start,h]=bars.back();
            bars.pop_back();
            const LL area=static_cast<LL>(h)*(i-start);
            if(area>best.area)best={area,start,i,h};
            l=start;
        }
        if(i==n)break;
        if(height>0&&(bars.empty()||bars.back().second<height))bars.emplace_back(l,height);
    }
    return best;
}

struct GridRectangleResult{
    LL area;
    int top,bottom,left,right;
};

GridRectangleResult largest_grid_rectangle(const vvb& usable){
    if(usable.empty())return {};
    if(usable.size()>static_cast<size_t>(INT_MAX)||usable.front().size()>static_cast<size_t>(INT_MAX))std::abort();
    const int h=static_cast<int>(usable.size()),w=static_cast<int>(usable.front().size());
    GridRectangleResult best{};
    vl heights(w);
    for(int y=0;y<h;++y){
        if(usable[y].size()!=static_cast<size_t>(w))std::abort();
        for(int x=0;x<w;++x)heights[x]=usable[y][x]?heights[x]+1:0;
        const auto rect=largest_histogram_rectangle(heights);
        if(rect.area>best.area)best={rect.area,y+1-static_cast<int>(rect.height),y+1,rect.l,rect.r};
    }
    return best;
}

/*
細かい注意点
添字は0-indexed、範囲は半開区間。最大面積が同じ場合はいずれか1つを返す。
棒の高さは非負、棒の幅は1。usable[y][x]がtrueのマスだけを使う。全行の幅は等しい。
棒の本数・行数・列数はINT_MAX以下。面積が0なら全フィールドが0。

使える関数一覧
largest_histogram_rectangle(heights); // HistogramRectangleResult{area,l,r,height}: 棒の下の最大長方形。O(N)時間・追加領域
largest_grid_rectangle(usable); // GridRectangleResult{area,top,bottom,left,right}: trueのマスからなる最大長方形。O(H+HW)時間・O(W)追加領域

基本の関数
vl heights={2,1,5,6,2,3};
auto a=largest_histogram_rectangle(heights);
assert(a.area==10&&a.l==2&&a.r==4&&a.height==5);
vvb usable={{false,true,true,false},{true,true,true,true},{false,true,true,false}};
auto b=largest_grid_rectangle(usable);
assert(b.area==6&&b.top==0&&b.bottom==3&&b.left==1&&b.right==3);
*/
