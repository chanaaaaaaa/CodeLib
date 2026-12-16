#pragma GCC optimize("Ofast,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>

#define int long long

using namespace std;

inline int read(){
    int x=0,c=0;
    while(c<'0' || c>'9'){
        c=getchar();
        if(c==-1){return 0;}
    }
    while(c>='0' && c<='9'){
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

struct DSU_tree{
    vector<int>fa,rk,anc,sum;

    void init(int n){
        fa.resize(n+1);
        rk.assign(n+1,1);
        anc.resize(n+1);
        sum.assign(n+1,0);
        for(int i=1;i<=n;++i){
            fa[i]=anc[i]=i;
        }
        return;
    }

    int fd(int x){
        while(fa[x]!=x){x=fa[x]=fa[fa[x]];}
        return x;
    }

    //part 1.
    void un_comp(int a,int b,int w){
        int ra=fd(a),rb=fd(b);
        if(ra==rb){return;}
        if(rk[ra]<rk[rb]){swap(ra,rb);}
        rk[ra]+=rk[rb];
        fa[rb]=ra;
        sum[ra]+=sum[rb]+(w-(w&1));
    }

    //part 2.tarjan lca
    void un_lca(int a,int b){
        int ra=fd(a),rb=fd(b);
        if(ra==rb){return;}
        if(rk[ra]<rk[rb]){swap(ra,rb);}
        rk[ra]+=rk[rb];
        fa[rb]=ra;
        anc[ra]=b;
    }

    int get_LCA(int x){
        return anc[fd(x)];
    }
};

struct Query{
    int v, idx;
};

int N, Q;
DSU_tree dsu;
vector<vector<pair<int,int>>>adjL;
vector<vector<Query>>query;
vector<bool>vis;
vector<int>S,pref,ans;

inline void dfs(){
    vector<int>parent(N+1,0),it(N+1,0);
    vector<int>st;
    st.reserve(N);
    st.push_back(1);

    while(!st.empty()){
        int u=st.back();
        if(it[u]<adjL[u].size()){
            int v=adjL[u][it[u]].first;
            int w=adjL[u][it[u]].second;
            ++it[u];
            if(v==parent[u]){continue;}
            parent[v]=u;
            int delta=(w&1)?1:-1;
            pref[v]=pref[u]+delta+(w==1?S[v]:0);
            st.push_back(v);
        }else{
            st.pop_back();
            vis[u]=true;
            for(const Query &q:query[u]){
                if(vis[q.v]){
                    int lca=dsu.get_LCA(q.v);
                    ans[q.idx]=pref[u]+pref[q.v]-2*pref[lca]+S[lca];
                }
            }
            if(parent[u]){dsu.un_lca(u,parent[u]);}
        }
    }
}

signed main(){
    while(N=read()){
        Q=read();
        adjL.assign(N+1,{});
        query.assign(N+1,{});
        vis.assign(N+1,false);
        S.assign(N+1,0);
        pref.assign(N+1,0);
        ans.assign(Q,0);

        dsu.init(N);
        for(int i=0;i<N-1;++i){
            int u=read(),v=read(),w=read();
            adjL[u].push_back({v,w});
            adjL[v].push_back({u,w});
            if(w>=2){dsu.un_comp(u,v,w);}
        }
        for(int i=1;i<=N;++i){
            S[i]=dsu.sum[dsu.fd(i)];
        }

        for(int i=0;i<Q;++i){
            int x=read(),y=read();
            if(x==y){ans[i]=S[x];continue;}

            query[x].push_back({y,i});
            query[y].push_back({x,i});
        }

        //reset dsu, run tarjan
        dsu.init(N);
        pref[1]=S[1];
        dfs();

        for(int i=0;i<Q;++i){
            write(ans[i]);
            putchar('\n');
        }
    }
    return 0;
}
