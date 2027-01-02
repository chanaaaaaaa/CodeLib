#include <cstdio>
#include <vector>
#include <map>
#include <algorithm>

#define int long long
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
constexpr int LOG=17;
int N,Q,u,v;
vector<vector<int>>grid,anc;
vector<int>dep;

inline void dfs_dep(int cur,int fa){
    anc[cur][0]=fa;
    dep[cur]=dep[fa]+1;
    for(int &nxt:grid[cur]){
        if(nxt==fa){continue;}
        dfs_dep(nxt,cur);
    }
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

signed main(){
    while(N=read()){
        Q=read();

        grid.assign(N+1,vector<int>());
        anc.assign(N+1,vector<int>(LOG+1,0));
        dep.assign(N+1,0);

        for(int i=1;i<N;++i){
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

        for(int i=0;i<Q;++i){
            u=read();v=read();
            int tmp=dep[u]+dep[v]-2*dep[getLCA(u,v)];
            if(tmp&1){
                printf("Road\n");
            }else{
                printf("Town\n");
            }
        }
    }
    return 0;
}