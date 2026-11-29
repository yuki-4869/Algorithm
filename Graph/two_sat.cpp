class TwoSAT {
    int n;
    vector<int> first;
    vector<pair<int,int>> edges;
    vector<bool> assignment;
    bool solved=false;

    void add_edge(int u,int v){
        edges.emplace_back(v,first[u]);
        first[u]=int(edges.size())-1;
    }
public:
    explicit TwoSAT(int n):n(n){
        if(n<0||n>INT_MAX/2)std::abort();
        first.assign(2*n,-1);
    }
    void add_clause(int i,bool f,int j,bool g){
        if(i<0||i>=n||j<0||j>=n||edges.size()>size_t(INT_MAX-2))std::abort();
        int a=2*i+f,b=2*j+g;
        add_edge(a^1,b);
        add_edge(b^1,a);
        solved=false;
    }
    void implies(int i,bool f,int j,bool g){add_clause(i,!f,j,g);}
    void force(int i,bool f){add_clause(i,f,i,f);}
    bool satisfiable(){
        vector<char> used(2*n,0);
        vector<int> order;
        order.reserve(2*n);
        vector<pair<int,int>> dfs;
        for(int s=0;s<2*n;++s){
            if(used[s])continue;
            used[s]=1;
            dfs.emplace_back(s,first[s]);
            while(!dfs.empty()){
                auto& [v,next]=dfs.back();
                if(next==-1){
                    order.push_back(v);
                    dfs.pop_back();
                    continue;
                }
                auto [to,following]=edges[next];
                next=following;
                if(!used[to]){
                    used[to]=1;
                    dfs.emplace_back(to,first[to]);
                }
            }
        }
        vector<int> component(2*n,-1),stack;
        int id=0;
        for(auto it=order.rbegin();it!=order.rend();++it){
            int s=*it;
            if(component[s]!=-1)continue;
            component[s]=id;
            stack.push_back(s);
            while(!stack.empty()){
                int v=stack.back();stack.pop_back();
                for(int e=first[v^1];e!=-1;e=edges[e].second){
                    int to=edges[e].first^1;
                    if(component[to]!=-1)continue;
                    component[to]=id;
                    stack.push_back(to);
                }
            }
            ++id;
        }
        solved=false;
        assignment.resize(n);
        for(int i=0;i<n;++i){
            if(component[2*i]==component[2*i+1])return false;
            assignment[i]=component[2*i]<component[2*i+1];
        }
        solved=true;
        return true;
    }
    vector<bool> answer()const{
        if(!solved)std::abort();
        return assignment;
    }
};

/*
細かい注意点
変数は0始まり。リテラル(i,f)はx[i]==f。節はすべてANDでつなぐ。変数が0個なら充足可能。
answerは最後の節追加以降にsatisfiableがtrueを返した場合のみ使える。解が複数ある場合はその一つ。
節数はINT_MAX/2以下。反復DFSなので深い含意グラフでもコールスタックを使わない。

使える関数一覧
TwoSAT sat(n);                // n変数で構築 O(N)
sat.add_clause(i,f,j,g);      // void: (x[i]==f) OR (x[j]==g) を追加 償却O(1)
sat.implies(i,f,j,g);         // void: (x[i]==f) ならば (x[j]==g) を追加 償却O(1)
sat.force(i,f);               // void: x[i]==f を追加 償却O(1)
sat.satisfiable();            // bool: 充足可能か O(N+M)
sat.answer();                 // vector<bool>: 充足割り当て O(N)

基本の関数
TwoSAT sat(2);
sat.add_clause(0,false,1,true);
sat.implies(0,true,1,true);
sat.force(0,true);
if(!sat.satisfiable()||sat.answer()!=vector<bool>{true,true})std::abort();
*/
