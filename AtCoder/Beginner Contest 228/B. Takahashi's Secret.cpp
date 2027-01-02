#include <cstdio>
#include <vector>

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

vector<int>dat;
vector<bool>walk;
int N,X,cnt;
signed main(){
    N=read();
    X=read();

    cnt=0;
    dat.assign(N+1,0);
    walk.assign(N+1,false);
    for(int i=1;i<=N;++i){dat[i]=read();}

    while(!walk[X]){
        ++cnt;
        walk[X]=true;
        X=dat[X];
    }
    write(cnt);
    putchar('\n');
    return 0;
}