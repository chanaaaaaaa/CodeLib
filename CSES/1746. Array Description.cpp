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
int N,M;
signed main(){
    while(N=read()){
        M=read();
        vector<int>dat(N+1);
        for(int i=1;i<=N;++i){dat[i]=read();}

        vector<vector<int>>DP(N+1,vector<int>(M+2,0));
        if(dat[1]==0){
            for(int j=1;j<=M;++j){
                DP[1][j]=1;
            }
        }else{
            DP[1][dat[1]]=1;
        }

        for(int i=2;i<=N;++i){
            if(dat[i]==0){
                for(int j=1;j<=M;++j){
                    DP[i][j]=(DP[i][j]+DP[i-1][j-1])%MOD;
                    DP[i][j]=(DP[i][j]+DP[i-1][j])%MOD;
                    DP[i][j]=(DP[i][j]+DP[i-1][j+1])%MOD;
                }
            }else{
                DP[i][dat[i]]=(DP[i][dat[i]]+DP[i-1][dat[i]-1])%MOD;
                DP[i][dat[i]]=(DP[i][dat[i]]+DP[i-1][dat[i]])%MOD;
                DP[i][dat[i]]=(DP[i][dat[i]]+DP[i-1][dat[i]+1])%MOD;
            }
        }
        /* 
        DP[i][j]=
        {
            DP[i-1][j-1]+DP[i-1][j]+DP[i-1][j+1],
                if dat[i]==0 or (dat[i]!=0 and j==dat[i])
            0, 
                if dat[i]!=0 and j!=dat[i]
        }
        */


        int res=0;
        for(int j=1;j<=M;++j){
            res=(res+DP[N][j])%MOD;
        }
        write(res);
        putchar('\n');
    }
    return 0;
}