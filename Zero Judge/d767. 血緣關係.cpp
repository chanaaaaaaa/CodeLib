#include <vector>
#include <cstdio>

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
vector<int>fa,rk,anc,depth;
vector<bool>vis;

vector<vector<int>>grid;
vector<vector<pair<int,int>>>query;
vector<pair<int,int>>ans;
int N,M,u,v;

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
inline void dfs(int cur,int dep){
    vis[cur]=true;
    depth[cur]=dep;
    for(int &nxt:grid[cur]){
        if(vis[nxt]){continue;}
        dfs(nxt,dep+1);
        merge(cur,nxt);
    }

    for(pair<int,int>&q:query[cur]){
        if(vis[q.first]){
            ans[q.second].first=getLCA(q.first);
            ans[q.second].second=depth[cur]+depth[q.first]-depth[ans[q.second].first]*2;
        }
    }
}

signed main(){
    while(N=read()){
        M=read();

        fa.assign(N+1,0);
        rk.assign(N+1,0);
        anc.assign(N+1,0);
        depth.assign(N+1,0);
        vis.assign(N+1,false);
        grid.assign(N+1,vector<int>());
        query.assign(N+1,vector<pair<int,int>>());
        ans.assign(M,pair<int,int>());
        for(int i=1;i<=N;++i){
            fa[i]=i;
            anc[i]=i;
            rk[i]=1;
        }

        for(int i=1;i<=N;++i){
            while(true){
                u=read();
                if(u==0){break;}
                grid[i].push_back(u);
            }
        }

        for(int i=0;i<M;++i){
            u=read();v=read();
            if(u==v){
                ans[i].first=u;
                ans[i].second=0;
                continue;
            }
            query[u].push_back({v,i});
            query[v].push_back({u,i});
        }

        dfs(1,0);

        for(pair<int,int>&a:ans){
            write(a.first);
            putchar(' ');
            write(a.second);
            putchar('\n');
        }
    }
    return 0;
}