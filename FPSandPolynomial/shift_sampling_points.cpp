inline vector<FPS::value_type> shift_sampling_points(const vector<FPS::value_type>& values,FPS::value_type start,int count){
    using C=FPS::value_type;
    const int mod=C::mod();
    fps_detail::require(values.size()<=static_cast<size_t>(mod)&&0<=count&&count<=mod);
    const int n=values.size();
    if(n<=1)return vector<C>(count,n==0?C(0):values.front());
    vector<C> answer(count);
    if(count==0)return answer;
    FPS weights;
    int index=start.val(),written=0;
    while(written<count){
        if(index<n){
            const int length=min(count-written,n-index);
            copy_n(values.begin()+index,length,answer.begin()+written);
            written+=length;index+=length;
        }else{
            const int length=min(count-written,mod-index);
            if(weights.empty()){
                const auto& tables=fps_detail::factorials(n-1);
                weights.resize(n);
                for(int i=0;i<n;++i){
                    weights[i]=values[i]*tables.ifac[i]*tables.ifac[n-1-i];
                    if((n-1-i)&1)weights[i]=-weights[i];
                }
            }
            const int first=index-n+1,last=index+length-1;
            FPS inverse(last-first+1);
            C product=1,falling=1;
            for(int i=first;i<=last;++i){
                inverse[i-first]=product;
                product*=i;
                if(i<=index)falling*=i;
            }
            C reciprocal=product.inv();
            for(int i=last;i>=first;--i){inverse[i-first]*=reciprocal;reciprocal*=i;}
            FPS result;
            int offset=0;
            if(length<=4){
                result.resize(length);
                for(int j=0;j<length;++j){
                    for(int i=0;i<n;++i)result[j]+=weights[i]*inverse[n-1+j-i];
                }
            }else{
                result=weights*inverse;
                offset=n-1;
            }
            for(int j=0;j<length;++j){
                answer[written+j]=result[offset+j]*falling;
                if(j+1<length)falling*=C(index+j+1)*inverse[j];
            }
            written+=length;index+=length;
        }
        if(index==mod)index=0;
    }
    return answer;
}

/*
細かい注意点
fps.cppまたはfps_mod1000000007.cppを先に貼る。codecfでは<atcoder/convolution>を有効にする。
values[i]=f(i)で、fの次数はvalues.size()未満。空配列は零多項式として扱う。
0<=values.size(),count<=mod。startから順に1ずつ加え、法の境界をまたげる。
既知の標本点は直接返す。未知点の連続区間が4点以下なら必要な畳み込み係数だけを求める。
使用するFPSのNTT長制限内で使う。N=values.size()、Q=count。

使える関数一覧
shift_sampling_points(values,start,count); // vector<FPS::value_type>: f(start),...,f(start+count-1)
時間O(M(N+Q)+N+Q+log mod)、追加領域O(N+Q+1)。

基本の関数
using C=FPS::value_type;
auto values=shift_sampling_points(vector<C>{0,1,4},C(-1),5);
assert((values==vector<C>{1,0,1,4,9}));
*/
