#pragma GCC optimize("Ofast,unroll-loops,no-stack-protector,fast-math")
//#pragma GCC target("avx")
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
    if(x>=10){write(x/10);}
    putchar(x%10+'0');
}
//block
constexpr int MOD=1000000007;
constexpr int MAXN=1e6+5;
int T,N;
signed main(){
    while(T=read()){
        vector<vector<int>>DP(MAXN,vector<int>(2));
        DP[1][0]=1;
        DP[1][1]=1;
        for(int i=2;i<MAXN;++i){
            DP[i][0]=(DP[i-1][0]*4+DP[i-1][1])%MOD;
            DP[i][1]=(DP[i-1][1]*2+DP[i-1][0])%MOD;
        }
        while(T--){
            N=read();
            write((DP[N][0]+DP[N][1])%MOD);
            putchar('\n');
        }
    }
    return 0;
}