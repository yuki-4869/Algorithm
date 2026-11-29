inline vector<__int128> min_plus_convolution_convex(const vl& a,const vl& b){
    if(a.empty()||b.empty())return {};
    if(a.size()>size_t(INT_MAX)||b.size()>size_t(INT_MAX)||a.size()+b.size()-1>size_t(INT_MAX))std::abort();
    int n=a.size(),m=b.size();
    auto difference=[](const vl& a,int i){return __int128(a[i+1])-a[i];};
    __int128 slope=n>1?difference(a,0):0;
    __int128 previous=slope;
    for(int i=1;i<n-1;++i){
        __int128 next=difference(a,i);
        if(next<previous)std::abort();
        previous=next;
    }

    int length=int(size_t(n)+m-1);
    vector<__int128> result(length);
    auto cost=[&](int k,int j){return __int128(a[k-j])+b[j];};
    if(n==1||m==1){
        for(int k=0;k<length;++k)result[k]=cost(k,n==1?k:0);
        return result;
    }
    bool both_convex=true;
    for(int j=1;j<m-1;++j){
        if(difference(b,j)<difference(b,j-1)){both_convex=false;break;}
    }
    if(both_convex){
        int i=0,j=0;
        result[0]=cost(0,0);
        for(int k=1;k<length;++k){
            if(i+1<n&&(j+1==m||difference(a,i)<=difference(b,j)))++i;
            else ++j;
            result[k]=cost(k,j);
        }
        return result;
    }
    if(previous==slope){
        auto adjusted=[&](int j){return __int128(b[j])-slope*j;};
        vector<int> queue(m);
        int head=0,tail=0;
        for(int k=0;k<length;++k){
            if(k<m){
                __int128 next=adjusted(k);
                while(head<tail&&adjusted(queue[tail-1])>next)--tail;
                queue[tail++]=k;
            }
            if(queue[head]<k-n+1)++head;
            result[k]=cost(k,queue[head]);
        }
        return result;
    }
    if(min(n,m)<=64){
        auto search=[&](auto&& self,int l,int r,int first,int last)->void{
            if(l==r)return;
            int k=l+(r-l)/2;
            int low=max(first,k-n+1),high=min(last,k);
            int best=low;
            __int128 value=cost(k,low);
            for(int j=low+1;j<=high;++j){
                __int128 candidate=cost(k,j);
                if(candidate<value){best=j;value=candidate;}
            }
            result[k]=value;
            self(self,l,k,first,best);
            self(self,k+1,r,best,last);
        };
        search(search,0,length,0,m-1);
        return result;
    }

    auto improves=[&](int k,int col,int previous){
        if(col>k)return false;
        if(k-previous>=n)return true;
        return cost(k,col)<cost(k,previous);
    };
    vector<int> columns(m),best(length);
    iota(columns.begin(),columns.end(),0);
    auto search=[&](auto&& self,size_t first,size_t step,size_t size,const vector<int>& columns)->void{
        vector<int> reduced;
        reduced.reserve(min(size,columns.size()));
        for(int col:columns){
            while(!reduced.empty()&&improves(first+(reduced.size()-1)*step,col,reduced.back())){
                reduced.pop_back();
            }
            if(reduced.size()<size)reduced.push_back(col);
        }
        if(size>1)self(self,first+step,step*2,size/2,reduced);
        size_t pos=0;
        for(size_t i=0;i<size;i+=2){
            int row=first+i*step;
            int last=i+1<size?best[row+step]:reduced.back();
            int col=reduced[pos];
            while(reduced[pos]!=last){
                int next=reduced[++pos];
                if(improves(row,next,col))col=next;
            }
            best[row]=col;
        }
    };
    search(search,0,1,length,columns);
    for(int k=0;k<length;++k)result[k]=cost(k,best[k]);
    return result;
}

/*
細かい注意点
a,bはvl。第1引数aは隣接差分が非減少の凸数列。bは任意。
c[k]=min_{i+j=k}(a[i]+b[j])。加算は__int128で行う。どちらか空なら空配列。
非空の場合、出力長N+M-1はINT_MAX以下。

使える関数一覧
min_plus_convolution_convex(a,b); // vector<__int128>: 片側凸のmin-plus畳み込み。時間・領域O(N+M)

基本の関数
vl a={0,1,4},b={3,-1,2};
auto c=min_plus_convolution_convex(a,b);
if(c!=vector<__int128>{3,-1,0,3,6})std::abort();
vl convex(65),cost(66);
for(int i=0;i<65;++i)convex[i]=i*i;
for(int j=0;j<66;++j)cost[j]=(j%2)*5;
if(min_plus_convolution_convex(convex,cost)[65]!=1)std::abort();
*/
