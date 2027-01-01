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
    if(x>=10){write(x/10);}
    putchar(x%10+'0');
    return;
}
//-block
vector<int>fa,rk,anc,ans;
vector<bool>vis;

vector<vector<int>>grid;
vector<vector<pair<int,int>>>query;
int N,Q,u,v;

inline int find(int x){
    if(fa[x]==x){return x;}
    return fa[x]=find(fa[x]);
}
inline void merge(int a,int b){
    int ra=find(a);
    int rb=find(b);

    if(rk[ra]<rk[rb]){swap(ra,rb);}
    fa[rb]=ra;
    rk[ra]+=rk[rb];
    anc[ra]=a;
}
inline int getLCA(int x){
    return anc[find(x)];
}
inline void dfs(int cur){
    vis[cur]=true;
    for(int &nxt:grid[cur]){
        if(vis[nxt]){continue;}
        dfs(nxt);
        merge(cur,nxt);
    }

    for(pair<int,int>&p:query[cur]){
        if(vis[p.first]){
            ans[p.second]=getLCA(p.first);
        }
    }
}


signed main(){
    while(N=read()){
        fa.assign(N+1,0);
        anc.assign(N+1,0);
        rk.assign(N+1,0);
        for(int i=0;i<=N;++i){
            anc[i]=i;
            fa[i]=i;
            rk[i]=1;
        }

        vis.assign(N+1,false);
        grid.assign(N+1,vector<int>());
        query.assign(N+1,vector<pair<int,int>>());
        
        for(int i=1;i<N;++i){
            u=read();v=read();
            grid[u].push_back(v);
            grid[v].push_back(u);
        }

        Q=read();
        ans.assign(Q+1,0);
        for(int i=1;i<=Q;++i){
            u=read();v=read();
            query[u].push_back({v,i});
            query[v].push_back({u,i});
        }

        dfs(1);
        for(int i=1;i<=Q;++i){
            write(ans[i]);
            putchar('\n');
        }
    }
    return 0;
}