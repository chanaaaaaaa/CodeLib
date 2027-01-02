#include <cstdio>

#include <vector>
#include <utility>

#include <climits>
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
    if(x>=10){write(x/10);}
    putchar(x%10+'0');
    return;
}
//-block
int N,M,mst_res;
vector<pair<int,pair<int,int>>>edges,no_tree;
vector<vector<pair<int,int>>>in_tree;
vector<int>fa,rk;

inline int find(int x){
    while(fa[x]!=x){
        fa[x]=fa[fa[x]];
        x=fa[x];
    }
    return x;
}

constexpr int LOG=18;
vector<vector<int>>anc,mxcost;
vector<int>dep;
inline void dfs_dep(int cur,int fa){
    anc[cur][0]=fa;
    for(pair<int,int>&p:in_tree[cur]){
        if(p.first==fa){continue;}
        mxcost[p.first][0]=p.second;
        dep[p.first]=dep[cur]+1;
        dfs_dep(p.first,cur);
    }
}
inline void init(){
    anc[1][0]=1;
    dfs_dep(1,0);
    for(int i=1;i<LOG;++i){
        for(int u=1;u<=N;++u){
            anc[u][i]=anc[anc[u][i-1]][i-1];
            mxcost[u][i]=max(mxcost[u][i-1],mxcost[anc[u][i-1]][i-1]);
        }
    }
}
inline int getLCA_val(int u,int v){
    if(dep[u]<dep[v]){swap(u,v);}

    int res=0;
    int k=dep[u]-dep[v];
    for(int i=0;i<LOG;++i){
        if(k&(1<<i)){
            res=max(res,mxcost[u][i]);
            u=anc[u][i];
        }
    }
    if(u==v){return res;}
    for(int i=LOG-1;i>=0;--i){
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
        fa.assign(N+1,0);
        rk.assign(N+1,0);
        anc.assign(N+1,vector<int>(LOG,0));
        mxcost.assign(N+1,vector<int>(LOG,0));
        dep.assign(N+1,0);
        in_tree.assign(N+1,vector<pair<int,int>>());

        edges.clear();
        no_tree.clear();
        mst_res=0;
        for(int i=0;i<=N;++i){
            fa[i]=i;
            rk[i]=1;
        }
        
        for(int i=0,u,v,w;i<M;++i){
            u=read();v=read();w=read();
            edges.push_back({w,{u,v}});
        }
        sort(edges.begin(),edges.end());
        for(int i=0;i<M;++i){
            int ra=find(edges[i].second.first);
            int rb=find(edges[i].second.second);
            if(ra!=rb){
                if(rk[ra]<rk[rb]){swap(ra,rb);}
                fa[rb]=ra;
                rk[ra]+=rk[rb];
                mst_res+=edges[i].first;

                in_tree[edges[i].second.first].push_back({edges[i].second.second,edges[i].first});
                in_tree[edges[i].second.second].push_back({edges[i].second.first,edges[i].first});
            }else{
                no_tree.push_back(edges[i]);
            }
        }

        write(mst_res);
        putchar(' ');

        init();

        int sbmst=LLONG_MAX;
        for(int i=0;i<no_tree.size();++i){
            int LCA_val=getLCA_val(no_tree[i].second.first,no_tree[i].second.second);
            sbmst=min(sbmst,mst_res+no_tree[i].first-LCA_val);
        }
        write(sbmst);
        putchar('\n');
    }
    return 0;
}