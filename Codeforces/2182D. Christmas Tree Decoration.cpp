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
constexpr int MOD=998244353;

inline int ksm(int a,int b){
    int res=1;
    while(b){
        if(b&1){res=(res*a)%MOD;}
        a=a*a%MOD;
        b>>=1;
    }
    return res;
}

int T,N,tot;
signed main(){
    vector<int>fact(55,1);
    for(int i=1;i<55;++i){fact[i]=fact[i-1]*i%MOD;}

    while(T=read()){
        while(T--){
            N=read();
            tot=0;
            vector<int>dat(N+1);

            for(int i=0;i<=N;++i){
                dat[i]=read();
                tot+=dat[i];
            }

            int k=tot/N;
            int peo=0;
            bool f=false;
            for(int i=1;i<=N;++i){
                int tke=min(dat[i],k);
                dat[i]-=tke;
                dat[0]-=(k-tke);

                if(dat[i]==0){++peo;}
                if(dat[i]>1 || dat[0]<0){f=true;}
            }

            if(dat[0]>peo){f=true;}

            if(f){
                putchar('0');
                putchar('\n');
            }else{
                int tmp=tot%N;
                int res=fact[tmp]*fact[peo]%MOD;
                res=res*ksm(fact[dat[0]],MOD-2)%MOD;
                write(res);
                putchar('\n');
            }
        }
    }
    return 0;
}
