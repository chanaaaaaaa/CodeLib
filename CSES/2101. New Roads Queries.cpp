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
    if(x<0){putchar('-');x=-x;}
    if(x>=10){write(x/10);}
    putchar(x%10+'0');
}
//block
vector<int>fa,rk,w;
int N,M,Q,u,v;
inline int find(int x){
    if(fa[x]==x){return x;}
    return find(fa[x]);
}
inline bool merge(int a,int b,int t){
    a=find(a);
    b=find(b);
    if(a==b){return false;}

    if(rk[a]<rk[b]){swap(a,b);}
    fa[b]=a;
    rk[a]+=rk[a]==rk[b];
    w[b]=t;
    return true;
}
inline int query(int a,int b){
    if(find(a)!=find(b)){return -1;}
    int res=0;
    while(a!=b){
        if(rk[a]>rk[b]){swap(a,b);}
        res=max(res,w[a]);
        a=fa[a];
    }
    return res;
}
signed main(){
    while(N=read()){
        M=read();
        Q=read();
        fa.assign(N+1,0);
        rk.assign(N+1,1);
        w.assign(N+1,0);
        for(int i=1;i<=N;++i){
            fa[i]=i;
            w[i]=0;
            rk[i]=1;
        }
    
        for(int i=1;i<=M;++i){
            u=read();v=read();
            merge(u,v,i);
        }
        for(int i=0;i<Q;++i){
            u=read();v=read();
            write(query(u,v));
            putchar('\n');
        }
    }
    return 0;
}