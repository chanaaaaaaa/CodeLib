#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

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
struct Edge{
    int u,v,w,id;
    Edge(int _u,int _v,int _w,int _i):u(_u),v(_v),w(_w),id(_i){}
};
inline bool cmp(const Edge &a, const Edge &b){
    return a.w<b.w;
}

constexpr int LOG=18;

vector<Edge>edges,no_tree;
vector<vector<pair<int,int>>>grid;
vector<vector<int>>anc,mxcost;
vector<int>dep,rk,fa;
vector<bool>ans;
int N,M;

inline int find(int x){
    if(fa[x]==x){return x;}
    return fa[x]=find(fa[x]);
}

inline void dfs_dep(int cur,int fa){
    anc[cur][0]=fa;
    dep[cur]=dep[fa]+1;
    for(auto &[v,w]:grid[cur]){
        if(v==fa){continue;}
        mxcost[v][0]=w;
        dfs_dep(v,cur);
    }
}

inline int getLCA(int u,int v){
    if(dep[u]<dep[v]){swap(u,v);}

    int res=0;
    int diff=dep[u]-dep[v];
    for(int i=0;i<LOG;++i){
        if(diff&(1<<i)){
            res=max(res,mxcost[u][i]);
            u=anc[u][i];
        }
    }
    if(u==v){return res;}

    for(int i=LOG;i>=0;--i){
        if(anc[u][i]!=anc[v][i]){
            res=max(res,max(mxcost[u][i],mxcost[v][i]));
            u=anc[u][i];
            v=anc[v][i];
        }
    }
    res=max(res,max(mxcost[u][0],mxcost[v][0]));
    return res;
}

signed main(){
    while(N=read()){
        M=read();
        grid.assign(N+1,vector<pair<int,int>>());
        anc.assign(N+1,vector<int>(LOG+1,0));
        ans.assign(M+1,false);
        mxcost.assign(N+1,vector<int>(LOG+1,0));
        dep.assign(N+1,0);
        fa.assign(N+1,0);
        rk.assign(N+1,0);
        for(int i=0;i<=N;++i){fa[i]=i;rk[i]=1;}

        for(int i=1,u,v,w;i<=M;++i){
            u=read();v=read();w=read();
            edges.push_back({u,v,w,i});
        }
        sort(edges.begin(),edges.end(),cmp);

        for(Edge &e:edges){
            int ra=find(e.u);
            int rb=find(e.v);
            if(ra!=rb){
                if(rk[ra]<rk[rb]){swap(ra,rb);}
                fa[rb]=ra;
                rk[ra]+=rk[rb];

                ans[e.id]=true;
                grid[e.u].push_back({e.v,e.w});
                grid[e.v].push_back({e.u,e.w});
            }else{
                no_tree.push_back(e);
            }
        }
        
        dfs_dep(1,0);
        for(int i=1;i<LOG;++i){
            for(int u=1;u<=N;++u){
                anc[u][i]=anc[anc[u][i-1]][i-1];
                mxcost[u][i]=max(mxcost[u][i-1],mxcost[anc[u][i-1]][i-1]);
            }
        }

        for(int i=0;i<no_tree.size();++i){
            int lca_val=getLCA(no_tree[i].u,no_tree[i].v);
            if(no_tree[i].w==lca_val){
                ans[no_tree[i].id]=true;
            }
        }

        for(int i=1;i<=M;++i){
            if(ans[i]){
                printf("YES\n");
            }else{
                printf("NO\n");
            }
        }
    }
    return 0;
}