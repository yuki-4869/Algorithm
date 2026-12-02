vector<int> incremental_scc_times(int n,const vp& edges){
    if(n<0||edges.size()>=size_t(INT_MAX))std::abort();
    struct Edge { int from,to,index; };
    const int m=edges.size();
    vector<Edge> pending;
    pending.reserve(m);
    vector<int> answer(m,-1),vertex_id(n,-1);
    for(int i=0;i<m;++i){
        auto [u,v]=edges[i];
        if(u<0||u>=n||v<0||v>=n)std::abort();
        pending.push_back({int(u),int(v),i});
    }
    vector<int> vertices,degree,reverse_degree,adjacency,reverse_adjacency,next,reverse_next,order,stack,component;
    vector<char> visited;
    const auto solve=[&](auto&& self,int low,int high,vector<Edge> active)->void{
        if(active.empty())return;
        if(low==high){
            if(low<=m)for(auto edge:active)answer[edge.index]=low;
            return;
        }
        for(auto& edge:active)if(edge.from==edge.to)answer[edge.index]=max(low,edge.index+1);
        std::erase_if(active,[](const Edge& edge){return edge.from==edge.to;});
        if(active.empty())return;
        int middle=low+(high-low)/2;
        vector<Edge> left,right;
        {
            vertices.clear();
            const auto identify=[&](int v){
                if(vertex_id[v]<0){
                    vertex_id[v]=vertices.size();
                    vertices.push_back(v);
                }
                return vertex_id[v];
            };
            for(auto& edge:active){
                edge.from=identify(edge.from);
                edge.to=identify(edge.to);
            }
            for(int v:vertices)vertex_id[v]=-1;
            const int count=vertices.size();
            degree.assign(count+1,0);
            reverse_degree.assign(count+1,0);
            for(const auto& edge:active)if(edge.index<middle){
                ++degree[edge.from+1];
                ++reverse_degree[edge.to+1];
            }
            std::partial_sum(degree.begin(),degree.end(),degree.begin());
            std::partial_sum(reverse_degree.begin(),reverse_degree.end(),reverse_degree.begin());
            adjacency.resize(degree.back());
            reverse_adjacency.resize(reverse_degree.back());
            next=degree;
            reverse_next=reverse_degree;
            for(const auto& edge:active)if(edge.index<middle){
                adjacency[next[edge.from]++]=edge.to;
                reverse_adjacency[reverse_next[edge.to]++]=edge.from;
            }
            visited.assign(count,0);
            order.clear();
            next=degree;
            for(int v=0;v<count;++v)if(!visited[v]){
                visited[v]=true;
                stack.push_back(v);
                while(!stack.empty()){
                    int u=stack.back();
                    if(next[u]==degree[u+1]){
                        order.push_back(u);
                        stack.pop_back();
                    }else{
                        int to=adjacency[next[u]++];
                        if(!visited[to]){visited[to]=true;stack.push_back(to);}
                    }
                }
            }
            component.assign(count,-1);
            for(auto it=order.rbegin();it!=order.rend();++it)if(component[*it]<0){
                const int rep=vertices[*it];
                component[*it]=rep;
                stack.push_back(*it);
                while(!stack.empty()){
                    int u=stack.back();stack.pop_back();
                    for(int i=reverse_degree[u];i<reverse_degree[u+1];++i){
                        int to=reverse_adjacency[i];
                        if(component[to]<0){component[to]=rep;stack.push_back(to);}
                    }
                }
            }
            for(auto edge:active){
                const int u=component[edge.from],v=component[edge.to];
                if(edge.index<middle&&u==v)left.push_back({vertices[edge.from],vertices[edge.to],edge.index});
                else if(u==v)answer[edge.index]=edge.index+1;
                else right.push_back({u,v,edge.index});
            }
        }
        vector<Edge>().swap(active);
        self(self,low,middle,std::move(left));
        self(self,middle+1,high,std::move(right));
    };
    solve(solve,1,m+1,std::move(pending));
    return answer;
}

/*
細かい注意点
有向辺を入力順に1本ずつ追加する。頂点・辺配列は0始まり、返す時刻は追加済みの辺数。
辺i自身が追加済みで、両端が同じSCCとなる最初の時刻を返す。
辺iの値はi+1以上、最後まで同じSCCに入らない場合は-1。
各時刻のSCCは、その時刻までに同一SCCに入った辺の両端をUnion-Findで併合して復元できる。
中間時刻のSCCを計算する隣接配列・探索用配列を各再帰で使い回す。

使える関数一覧
incremental_scc_times(N,edges); // vector<int>: vpから各辺がSCC内の辺になる時刻 O(N+M log(M+2))
追加領域O(N+M)。

基本の関数
vp edges={{0,1},{1,2},{1,0},{2,2}};
assert((incremental_scc_times(3,edges)==vector<int>{3,-1,3,4}));
*/
