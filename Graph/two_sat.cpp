class TwoSAT {
    int n;
    vector<pair<int,int>> clauses;
    vector<bool> assignment;
    optional<bool> cached;

public:
    explicit TwoSAT(int n):n(n){
        if(n<0||n>INT_MAX/2)std::abort();
    }
    void add_clause(int i,bool f,int j,bool g){
        if(i<0||i>=n||j<0||j>=n||clauses.size()>=size_t(INT_MAX/2))std::abort();
        clauses.emplace_back(2*i+f,2*j+g);
        cached.reset();
    }
    void implies(int i,bool f,int j,bool g){add_clause(i,!f,j,g);}
    void force(int i,bool f){add_clause(i,f,i,f);}
    bool satisfiable(){
        if(cached.has_value())return *cached;
        int vertices=2*n;
        vector<int> first(size_t(vertices)+1,0);
        auto edges=std::make_unique_for_overwrite<int[]>(2*clauses.size());
        for(auto [a,b]:clauses){
            ++first[(a^1)+1];
            ++first[(b^1)+1];
        }
        partial_sum(first.begin(),first.end(),first.begin());
        for(auto [a,b]:clauses){
            edges[--first[(a^1)+1]]=b;
            edges[--first[(b^1)+1]]=a;
        }
        move(first.begin()+1,first.end(),first.begin());
        first.back()=int(2*clauses.size());

        vector<char> used(vertices,0);
        vector<int> order;
        order.reserve(vertices);
        vector<pair<int,int>> dfs;
        for(int s=0;s<vertices;++s){
            if(used[s])continue;
            used[s]=1;
            dfs.emplace_back(s,first[s]);
            while(!dfs.empty()){
                auto& [v,next]=dfs.back();
                if(next==first[v+1]){
                    order.push_back(v);
                    dfs.pop_back();
                    continue;
                }
                int to=edges[next++];
                if(!used[to]){
                    used[to]=1;
                    dfs.emplace_back(to,first[to]);
                }
            }
        }
        vector<int> component(vertices,-1),stack;
        int id=0;
        for(auto it=order.rbegin();it!=order.rend();++it){
            int s=*it;
            if(component[s]!=-1)continue;
            component[s]=id;
            stack.push_back(s);
            while(!stack.empty()){
                int v=stack.back();stack.pop_back();
                int opposite=v^1;
                for(int e=first[opposite];e<first[opposite+1];++e){
                    int to=edges[e]^1;
                    if(component[to]!=-1)continue;
                    component[to]=id;
                    stack.push_back(to);
                }
            }
            ++id;
        }
        assignment.resize(n);
        for(int i=0;i<n;++i){
            if(component[2*i]==component[2*i+1]){
                cached=false;
                return false;
            }
            assignment[i]=component[2*i]<component[2*i+1];
        }
        cached=true;
        return true;
    }
    vector<bool> answer()const{
        if(cached!=true)std::abort();
        return assignment;
    }
};

/*
細かい注意点
変数は0始まり。リテラル(i,f)はx[i]==f。節はすべてANDでつなぐ。変数が0個なら充足可能。
answerは最後の節追加以降にsatisfiableがtrueを返した場合のみ使える。解が複数ある場合はその一つ。
節数はINT_MAX/2以下。反復DFSなので深い含意グラフでもコールスタックを使わない。

使える関数一覧
TwoSAT sat(n);                // n変数で構築 O(1)
sat.add_clause(i,f,j,g);      // void: (x[i]==f) OR (x[j]==g) を追加 償却O(1)
sat.implies(i,f,j,g);         // void: (x[i]==f) ならば (x[j]==g) を追加 償却O(1)
sat.force(i,f);               // void: x[i]==f を追加 償却O(1)
sat.satisfiable();            // bool: 充足可能か O(N+M)、節の追加がなければ前回結果をO(1)で返す
sat.answer();                 // vector<bool>: 充足割り当て O(N)

基本の関数
TwoSAT sat(2);
sat.add_clause(0,false,1,true);
sat.implies(0,true,1,true);
sat.force(0,true);
if(!sat.satisfiable()||sat.answer()!=vector<bool>{true,true})std::abort();
if(!sat.satisfiable())std::abort();
sat.force(0,false);
if(sat.satisfiable()||sat.satisfiable())std::abort();
*/
