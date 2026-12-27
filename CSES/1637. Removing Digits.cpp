#pragma GCC optimize("Ofast,unroll-loops,no-stack-protector,fast-math")
//#pragma GCC target("avx")
#include <cstdio>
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
//block
int N,M;
signed main(){
    while(N=read()){
        vector<int>DP(N+1,INT_MAX);
        DP[0]=0;
        for(int i=1;i<=N;++i){
            for(int k=i;k>0;k/=10){
                if(k%10>0){
                    DP[i]=min(DP[i],DP[i-k%10]+1);
                }
            }
        }
        write(DP[N]);
        putchar('\n');
    }
    return 0;
}