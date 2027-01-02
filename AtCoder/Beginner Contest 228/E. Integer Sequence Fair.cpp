#include <cstdio>
#include <vector>

#define int __int128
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
//-block
constexpr int MOD=998244353;

inline int ksm(int a,int b,int m){
    int res=1;
    while(b){
        if(b&1){
            res=(res*a)%m;
        }
        b>>=1;
        a=(a*a)%m;
    }
    return res;
}

int N,M,K;//M^(K^N);
signed main(){
    N=read();
    K=read();
    M=read();

    if(M%MOD==0){printf("0\n");return 0;}

    write(ksm(M,ksm(K,N,MOD-1),MOD));
    putchar('\n');
    return 0;
}