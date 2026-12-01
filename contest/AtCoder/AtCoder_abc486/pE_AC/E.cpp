#include <cstdio>
#include <algorithm>
#include <iostream>
#include <utility>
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
    return;
}
//-block
struct Edge{
    int u,v,c;
};

inline bool cmp(const Edge &a,const Edge &b){
    return a.c<b.c;
}

int T,N,M;
signed main() {
    while(T=read()){
        while(T--){
            N=read();M=read();

            vector<Edge>edges(M);
            for(int i=0;i<M;++i){
                edges[i].u=read();
                edges[i].v=read();
                edges[i].c=read();
            }
            sort(edges.begin(),edges.end(),cmp);

            vector<int>dp(N+1,0);
            vector<pair<int,int>>updates;

            for(int i=0;i<M;){
                int j=i;
                while(j<M && edges[j].c==edges[i].c){++j;}

                updates.clear();
                updates.reserve((j-i)*2);

                for(int k=i;k<j;++k){
                    int u=edges[k].u;
                    int v=edges[k].v;
                    int c=edges[k].c;
                    updates.push_back({v,dp[u]+c});
                    updates.push_back({u,dp[v]+c});
                }

                for(auto &[node,val]:updates){dp[node]=max(dp[node],val);}
                i=j;
            }

            int ans=0;
            for(int i=1;i<=N;++i){
                ans=max(ans,dp[i]);
            }
            write(ans);
            putchar('\n');
        }
    }
    return 0;
}
