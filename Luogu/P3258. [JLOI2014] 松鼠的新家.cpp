#include <cstdio>
#include <vector>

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
    if(x>=10){write(x/10);}
    putchar(x%10+'0');
}
//-block
vector<int>fa,rk,anc,ans,res,tasks,parent;
vector<bool>vis,done;

vector<vector<int>>grid;
vector<vector<pair<int,int>>>query;
int N,u,v;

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
inline void tarjan(int cur){
    vis[cur]=true;
    for(int &nxt:grid[cur]){
        if(vis[nxt]){continue;}
        parent[nxt]=cur;
        tarjan(nxt);
        merge(cur,nxt);
    }

    for(pair<int,int>&p:query[cur]){
        if(vis[p.first] && !done[p.second]){
            done[p.second]=true;
            ++ans[cur];
            ++ans[p.first];
            //ans[p.second]=getLCA(cur);
            int tmp=getLCA(p.first);
            --ans[tmp];
            if(parent[tmp]){--ans[parent[tmp]];}
        }
    }
}

inline int dfs(int cur,int fa){
    int tmp=0;
    for(int &nxt:grid[cur]){
        if(nxt==fa){continue;}
        tmp+=dfs(nxt,cur);
    }
    return res[cur]=tmp+ans[cur];
}

signed main(){
    while(N=read()){
        grid.assign(N+1,vector<int>());
        fa.assign(N+1,0);
        rk.assign(N+1,0);
        anc.assign(N+1,0);
        res.assign(N+1,0);
        vis.assign(N+1,false);
        query.assign(N+1,vector<pair<int,int>>());
        ans.assign(N+1,0);
        tasks.assign(N+1,0);
        parent.assign(N+1,0);
        done.assign(N+1,false);
        for(int i=0;i<=N;++i){
            fa[i]=i;
            anc[i]=i;
            rk[i]=1;
        }

        for(int i=1;i<=N;++i){tasks[i]=read();}
        for(int i=1;i<N;++i){
            u=tasks[i];
            v=tasks[i+1];
            query[u].push_back({v,i});
            query[v].push_back({u,i});
        }

        for(int i=1;i<N;++i){
            u=read();v=read();
            grid[u].push_back(v);
            grid[v].push_back(u);
        }

        tarjan(1);
        dfs(1,-1);

        for(int i=2;i<=N;++i){--res[tasks[i]];}
        for(int i=1;i<res.size();++i){
            write(res[i]);
            putchar('\n');
        }
    }
    return 0;
}