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
        M=read();
        vector<int>weight(N);
        vector<int>value(N);

        for(int i=0;i<N;++i){weight[i]=read();}
        for(int i=0;i<N;++i){value[i]=read();}

        vector<int>DP(M+1,0);
        for(int i=0;i<N;++i){
            for(int j=M;j>=weight[i];--j){
                DP[j]=max(DP[j],DP[j-weight[i]]+value[i]);
            }
        }

        write(DP[M]);
        putchar('\n');
    }
    return 0;
}