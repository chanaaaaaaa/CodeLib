#include <cstdio>
#include <vector>
#include <map>
#include <algorithm>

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
    if(x<0){putchar('-');x=-x;}
    if(x>=10){write(x/10);}
    putchar(x%10+'0');
}
//-block
constexpr int SIZE=1<<20;
constexpr int BTMASK=SIZE-1;

map<int,int>segment;
map<int,int>dat;

int N,t,x;
signed main(){
    segment[SIZE]=0;

    N=read();
    while(N--){
        t=read();x=read();
        int tmp=x&BTMASK;
        if(t==1){
            auto it=segment.upper_bound(tmp);
            if(it==segment.end()){
                tmp=0;
                it=segment.begin();
            }
            if(it->second<=tmp){
                dat[tmp]=x;
                int La=it->second;
                int Ra=tmp;
                int Lb=tmp+1;
                int Rb=it->first;
                segment.erase(it);
                if(La!=Ra){segment[Ra]=La;}
                if(Lb!=Rb){segment[Rb]=Lb;}
            }else{
                dat[it->second]=x;
                ++it->second;
                if(it->first==it->second){segment.erase(it);}
            }
        }else if(t==2){
            auto it=dat.find(x&BTMASK);
            if(it==dat.end()){
                write(-1);
            }else{
                write(it->second);
            }
            putchar('\n');
        }
    }
    return 0;
}