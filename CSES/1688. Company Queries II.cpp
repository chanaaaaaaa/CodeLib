#pragma GCC optimize("Ofast,unroll-loops,no-stack-protector,fast-math")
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
int N,Q,u,v;

struct DSU_tree{
    vector<int>fa;
    vector<int>rk;
    vector<int>anc;

    void Tree_init(int _N){
        fa.resize(_N+1);
        rk.resize(_N+1);
        anc.resize(_N+1);

        for(int i=1;i<=N;++i){
            fa[i]=i;
            rk[i]=1;
            anc[i]=i;
        }
        return;
    }

    int fd(int x){
        while(fa[x]!=x){x=fa[x]=fa[fa[x]];}
        return x;
    }
    void un(int a,int b){
        int ra=fd(a);
        int rb=fd(b);
        if(ra==rb){return;}

        if(rk[ra]<rk[rb]){swap(ra,rb);}
        rk[ra]+=rk[rb];
        fa[rb]=ra;
        anc[ra]=b;
        return;
    }
    int get_LCA(int x){
        return anc[fd(x)];
    }
};
DSU_tree dsu;
struct Query{
    int v,idx;
};
vector<vector<Query>>query;

vector<vector<int>>adjL;
vector<bool>vis;
vector<int>ans;
inline void dfs(int u){
    //write(u);putchar('\n');
    vis[u]=true;
    for(const int &v:adjL[u]){
        if(!vis[v]){
            dfs(v);
            dsu.un(v,u);
        }
    }

    for(const Query &q:query[u]){
        if(vis[q.v]){
            //putchar(' ');write(q.v);putchar('\n');
            ans[q.idx]=dsu.get_LCA(q.v);
        }
    }
    return;
}

signed main(){
    while(N=read()){
        Q=read();
        dsu.Tree_init(N);
        adjL.assign(N+1,vector<int>());
        vis.assign(N+1,false);

        query.assign(N+1,vector<Query>());
        ans.assign(Q,0);

        for(int i=2;i<=N;++i){
            v=read();
            adjL[i].push_back(v);
            adjL[v].push_back(i);
        }

        for(int i=0;i<Q;++i){
            u=read();v=read();
            if(u==v){ans[i]=u;continue;}

            query[u].push_back({v,i});
            query[v].push_back({u,i});
        }

        dfs(1);
        for(const int a:ans){
            write(a);
            putchar('\n');
        }
    }
    return 0;
}
