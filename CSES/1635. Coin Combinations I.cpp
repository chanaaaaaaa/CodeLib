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
vector<int>coins;
int N,M;
signed main(){
    while(N=read()){
        M=read();
        coins.assign(N,0);
        vector<int>DP(M+1,0);

        for(int &n:coins){n=read();if(M>=n){DP[n]=1;}}

        for(int i=0;i<=M;++i){
            for(const int coin:coins){
                if(coin>i){continue;}
                DP[i]=(DP[i]+DP[i-coin])%MOD;
            }
        }
        write(DP[M]);
        putchar('\n');
    }
    return 0;
}