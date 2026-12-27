#include <cstdio>
#include <vector>

using namespace std;

inline int read(){
    int x=0,c=0;
    while(c<'0' || c>'9'){
        c=getchar();
        if(c==-1){return 0;}
    }
    while(c>='0'&&c<='9'){
        x=(x<<3)+(x<<1)+c-'0';
        c=getchar();
    }
    return x;
}
inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x>=10){write(x/10);}
    putchar(x%10+'0');
}
//-block

int N,Q,u,v;
vector<vector<int>>grid;
vector<vector<pair<int,int>>>query;
vector<int>ans;

vector<int>dist;
int maxx_id=0;
inline void diam(int cur,int fa,int dep){
    dist[cur]=dep;
    if(dist[cur]>dist[maxx_id]){
        maxx_id=cur;
    }
    for(int &nxt:grid[cur]){
        if(nxt==fa){continue;}
        diam(nxt,cur,dep+1);
    }
}

vector<int>route;
inline void dfs(int cur,int fa){
    for(pair<int,int>&p:query[cur]){
        if(p.first<=route.size()){
            ans[p.second]=route[route.size()-p.first];
        }
    
    }
    route.push_back(cur);
    for(int &nxt:grid[cur]){
        if(nxt==fa){continue;}
        dfs(nxt,cur);
    }
    route.pop_back();
}

signed main(){
    while(N=read()){
        grid.assign(N+1,vector<int>());
        query.assign(N+1,vector<pair<int,int>>());
        for(int i=1;i<N;++i){
            u=read();v=read();
            grid[u].push_back(v);
            grid[v].push_back(u);
        }

        Q=read();
        ans.assign(Q,-1);
        for(int i=0;i<Q;++i){
            u=read();v=read();
            query[u].push_back({v,i});
        }

        dist.assign(N+1,-1);
        diam(1,-1,0);
        int L=maxx_id;
        dist.assign(N+1,-1);
        diam(L,-1,0);
        int R=maxx_id;
//printf("%d %d\n",L,R);
        for(int root:{L,R}){
            route.clear();
            dfs(root,-1);
        }

        for(int &a:ans){
            write(a);
            putchar('\n');
        }
    }
    return 0;
}