#include <cstdio>
#include <vector>
#include <deque>
#include <cmath>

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
vector<vector<int>>dat;
int H,W,h_a,h_b,w_a,w_b;
signed main(){
    H=read();
    W=read();
    h_a=read();
    w_a=read();
    h_b=read();
    w_b=read();

    dat.assign(H+1,vector<int>(W+1,0));
    for(int i=1;i<=H;++i){
        for(int j=1;j<=W;++j){
            dat[i][j]=read();
        }
    }

    if(h_b>=h_a && w_b>=w_a){printf("0\n");return 0;}

    h_b=min(h_a,h_b);
    w_b=min(w_a,w_b);

    vector<vector<int>>pfx(H+1,vector<int>(W+1,0));
    for(int i=1;i<=H;++i){
        for(int j=1;j<=W;++j){
            pfx[i][j]=dat[i][j]+pfx[i-1][j]+pfx[i][j-1]-pfx[i-1][j-1];
        }
    }

    int R=H-h_b+1;
    int C=W-w_b+1;
    vector<vector<int>>dp(R+1,vector<int>(C+1,0));
    for(int r=1;r<=R;++r){
        for(int c=1;c<=C;++c){
            int tmp_r=r+h_b-1;
            int tmp_c=c+w_b-1;
            dp[r][c]=pfx[tmp_r][tmp_c]-pfx[r-1][tmp_c]-pfx[tmp_r][c-1]+pfx[r-1][c-1];
        }
    }

    int fh=h_a-h_b+1;
    int fw=w_a-w_b+1;

    vector<vector<int>>row_max(R+1,vector<int>(C+1,0));
    for (int c=1;c<=C;++c) {
        deque<int>dq;
        for(int r=1;r<=R;++r){
            while(!dq.empty() && dp[dq.back()][c] <= dp[r][c]){dq.pop_back();}
            dq.push_back(r);
            while (!dq.empty() && dq.front()<=r-fh){dq.pop_front();}
            if(r>=fh){
                row_max[r-fh+1][c]=dp[dq.front()][c];
            }
        }
    }

    int mR = H - h_a + 1;
    int mC = W - w_a + 1;
    int res = 0;
    for(int r=1;r<=mR;++r){
        deque<int>dq;
        for(int c=1;c<=C;++c){
            while(!dq.empty() && row_max[r][dq.back()]<=row_max[r][c]){dq.pop_back();}
            dq.push_back(c);
            while(!dq.empty() && dq.front()<=c-fw){dq.pop_front();}
            if(c>=fw){
                int c0=c-fw+1;

                int black_sum=0;
                int tmp_r=r+h_a-1;
                int tmp_c=c0+w_a-1;
                black_sum=pfx[tmp_r][tmp_c]-pfx[r-1][tmp_c]-pfx[tmp_r][c0-1]+pfx[r-1][c0-1];


                __int128 tmp_128=0;

                int white_best = row_max[r][dq.front()];
                res = max(res, max(tmp_128, black_sum - white_best));
            }
        }
    }
    
    write(res);
    putchar('\n');
    return 0;
}