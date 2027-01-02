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
constexpr int LOG=18;
vector<vector<int>>grid,anc;
vector<int>dep,adj;
int N,M;

inline void dfs_dep(int cur,int fa){
    anc[cur][0]=fa;
    dep[cur]=dep[fa]+1;
    for(int &nxt:grid[cur]){
        if(nxt==fa){continue;}
        dfs_dep(nxt,cur);
    }
    return;
}
inline int getLCA(int u,int v){
    if(dep[u]<dep[v]){swap(u,v);}

    int diff=dep[u]-dep[v];
    for(int i=0;i<LOG;++i){
        if(diff&(1<<i)){
            u=anc[u][i];
        }
    }
    if(u==v){return u;}

    for(int i=LOG;i>=0;--i){
        if(anc[u][i]!=anc[v][i]){
            u=anc[u][i];
            v=anc[v][i];
        }
    }
    return anc[u][0];
}
inline void dfs_sum(int cur,int fa){
    for(int &nxt:grid[cur]){
        if(nxt==fa){continue;}
        dfs_sum(nxt,cur);
        adj[cur]+=adj[nxt];
    }
}

signed main(){
    while(N=read()){
        M=read();

        anc.assign(N+1,vector<int>(LOG+1,0));
        grid.assign(N+1,vector<int>());
        dep.assign(N+1,0);
        adj.assign(N+1,0);

        for(int i=1,u,v;i<N;++i){
            u=read();v=read();
            grid[u].push_back(v);
            grid[v].push_back(u);
        }

        dfs_dep(1,0);
        for(int i=1;i<LOG;++i){
            for(int u=1;u<=N;++u){
                anc[u][i]=anc[anc[u][i-1]][i-1];
            }
        }

        for(int i=0,u,v;i<M;++i){
            u=read();
            v=read();

            ++adj[u];
            ++adj[v];
            
            int lca=getLCA(u,v);
            --adj[lca];
            --adj[anc[lca][0]];
        }

        dfs_sum(1,0);
        for(int i=1;i<=N;++i){
            write(adj[i]);
            putchar(' ');
        }
        putchar('\n');
    }
    return 0;
}