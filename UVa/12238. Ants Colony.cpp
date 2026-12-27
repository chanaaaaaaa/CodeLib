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
    if(x<0){putchar('-');x=-x;}
    if(x>=10){write(x/10);}
    putchar(x%10+'0');
}
//-block
vector<int>fa,rk,weight,anc,ans;
vector<bool>vis;

vector<vector<pair<int,int>>>grid;
vector<vector<pair<int,int>>>query;

int N,v,w;
inline int find(int x){
    if(fa[x]==x){return x;}
    return fa[x]=find(fa[x]);
}
inline void merge(int a,int b){
    int ra=find(a);
    int rb=find(b);

    if(rk[ra]<rk[rb]){swap(ra,rb);}
    fa[b]=a;
    rk[a]+=rk[b];
    anc[ra]=a;
}
inline int getLCA(int x){
    return anc[find(x)];
}
inline void dfs(int cur,int w){
    vis[cur]=true;
    weight[cur]=w;
    for(pair<int,int>&p:grid[cur]){
        if(vis[p.first]){continue;}
        dfs(p.first,w+p.second);
        merge(cur,p.first);
    }

    for(pair<int,int>&p:query[cur]){
        if(vis[p.first]){
            ans[p.second]=weight[cur]+weight[p.first]-2*weight[getLCA(p.first)];
        }
    }
}

signed main(){
    while(N=read()){
        fa.assign(N+1,0);
        rk.assign(N+1,0);
        anc.assign(N+1,0);
        weight.assign(N+1,0);
        vis.assign(N+1,false);
        grid.assign(N+1,vector<pair<int,int>>());
        query.assign(N+1,vector<pair<int,int>>());
        for(int i=0;i<=N;++i){
            fa[i]=i;
            rk[i]=1;
            anc[i]=i;
        }

        for(int i=1;i<N;++i){
            v=read();w=read();
            grid[i].push_back({v,w});
            grid[v].push_back({i,w});
        }
        
        N=read();
        ans.assign(N,0);
        for(int i=0;i<N;++i){
            v=read();w=read();
            query[v].push_back({w,i});
            query[w].push_back({v,i});
        }

        dfs(1,0);

        for(int i=0;i<N;++i){
            if(i!=0){putchar(' ');}
            write(ans[i]);
        }
        putchar('\n');
    }
    return 0;
}