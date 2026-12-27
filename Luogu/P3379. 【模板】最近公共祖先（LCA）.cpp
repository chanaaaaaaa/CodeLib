//#pragma GCC optimize("Ofast,unroll-loops,no-stack-protector,fast-math")
//#pragma GCC target("avx")
#include <bits/stdc++.h>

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
//block

int N,M,Q,u,v;
vector<vector<pair<int,int>>>query;
vector<vector<int>>grid;
vector<int>ans,fa,rk,anc;
vector<bool>vis;

inline int find(int x){
    if(fa[x]==x){return x;}
    return fa[x]=find(fa[x]);
}
inline void merge(int a,int b){
    int ra=find(a);
    int rb=find(b);

    if(ra==rb){return;}
    if(rk[ra]<rk[rb]){swap(ra,rb);}
    rk[ra]+=rk[rb];
    fa[rb]=ra;
    anc[ra]=a;
}
inline int getLCA(int x){
    return anc[find(x)];
}
inline void dfs(int cur){
    vis[cur]=true;
    for(int &nxt:grid[cur]){
        if(!vis[nxt]){
            dfs(nxt);
            merge(cur,nxt);
        }
    }

    for(pair<int,int> &q:query[cur]){
        if(vis[q.first]){
            ans[q.second]=getLCA(q.first);
        }
    }
}

signed main(){
    while(N=read()){
        M=read();
        Q=read();
        grid.assign(N+1,vector<int>());
        query.assign(N+1,vector<pair<int,int>>());
        ans.assign(M,0);
        fa.assign(N+1,0);
        rk.assign(N+1,1);
        anc.assign(N+1,0);
        vis.assign(N+1,false);
        for(int i=1;i<=N;++i){anc[i]=fa[i]=i;}

        for(int i=0;i<N-1;++i){
            u=read();v=read();
            grid[u].push_back(v);
            grid[v].push_back(u);
        }
        
        for(int i=0;i<M;++i){
            u=read();v=read();
            query[u].push_back({v,i});
            query[v].push_back({u,i});
        }

        dfs(Q);
        
        for(int &a:ans){
            write(a);
            putchar('\n');
        }
    }
    return 0;
}