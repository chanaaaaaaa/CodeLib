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
vector<int>fa,rk;
int N,M,u,v,cnt,maxx;
inline int find(int x){
    if(fa[x]==x){return x;}
    return fa[x]=find(fa[x]);
}
inline bool merge(int a,int b){
    a=find(a);
    b=find(b);
    if(a==b){return false;}

    if(rk[a]>rk[b]){
        fa[b]=a;
        rk[a]+=rk[b];
        maxx=max(maxx,rk[a]);
    }else{
        fa[a]=b;
        rk[b]+=rk[a];
        maxx=max(maxx,rk[b]);
    }
    return true;
}
signed main(){
    while(N=read()){
        M=read();
        fa.assign(N+1,0);
        rk.assign(N+1,1);
        maxx=0;
        cnt=N;
        for(int i=1;i<=N;++i){fa[i]=i;}
    
        while(M--){
            u=read();v=read();
            if(merge(u,v)){--cnt;}
            
            write(cnt);
            putchar(' ');
            write(maxx);
            putchar('\n');
        }
    }
    return 0;
}