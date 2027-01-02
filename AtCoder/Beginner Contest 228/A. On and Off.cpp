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
int A,B,C;

signed main(){
    A=read();
    B=read();
    C=read();

    if(A<B){
        if(A<=C && C<B){
            printf("Yes\n");
        }else{
            printf("No\n");
        }
    }else if(A>B){
        if(A<=C || C<B){
            printf("Yes\n");
        }else{
            printf("No\n");
        }
    }

    return 0;
}
