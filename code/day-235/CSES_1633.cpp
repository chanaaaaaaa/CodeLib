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
int N;
signed main(){
    while(N=read()){
        int DP[N+1]={0};
        DP[0]=1;
        for(int i=1;i<=N;++i){
            for(int j=1;j<=6 && i-j>=0;++j){
                DP[i]=(DP[i]+DP[i-j])%MOD;
            }
        }
        write(DP[N]);
        putchar('\n');
    }
    return 0;
}