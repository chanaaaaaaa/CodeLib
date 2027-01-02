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
int N,M,u,v;
vector<vector<int>>grid;
vector<int>weight,ans;

inline void dfs(int cur,int fa,int val){
    ans[cur]=val;
    for(int &nxt:grid[cur]){
        if(nxt==fa){continue;}
        dfs(nxt,cur,val+weight[nxt]);
    }
    return;
}

signed main(){
    while(N=read()){
        M=read();

        grid.assign(N+1,vector<int>());
        weight.assign(N+1,0);
        ans.assign(N+1,0);
        for(int i=1;i<N;++i){
            u=read();
            v=read();
            grid[u].push_back(v);
            grid[v].push_back(u);
        }
        for(int i=0;i<M;++i){
            u=read();v=read();
            weight[u]+=v;
        }
        dfs(1,-1,weight[1]);

        for(int i=1;i<=N;++i){
            write(ans[i]);
            putchar(' ');
        }
        putchar('\n');
    }
    return 0;
}