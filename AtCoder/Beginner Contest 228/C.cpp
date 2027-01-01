#include <cstdio>
#include <vector>
#include <utility>
#include <algorithm>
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
int N,K;
vector<pair<int,int>>pts;
vector<bool>ans;
signed main(){
    N=read();
    K=read();
    
    pts.assign(N,pair<int,int>());
    ans.assign(N+1,false);
    for(int i=0;i<N;++i){
        pts[i].first=read();
        pts[i].first+=read();
        pts[i].first+=read();

        pts[i].second=i+1;
    }

    sort(pts.begin(),pts.end(),greater<pair<int,int>>());
    for(int i=0;i<N;++i){
        if(pts[i].first+300 >= pts[K-1].first){
            ans[pts[i].second]=true;
        }
    }

    for(int i=1;i<=N;++i){
        if(ans[i]){
            printf("Yes\n");
        }else{
            printf("No\n");
        }
    }

    return 0;
}