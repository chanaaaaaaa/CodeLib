#include <algorithm>
#include <iostream>
#include <vector>

#define int long long
using namespace std;

int N;
vector<int>L,R,pfxR,sfxL,diff;
signed main(){
    while(cin>>N){
        L.assign(N,0);
        R.assign(N,0);
        pfxR.assign(N*2+2,0);
        sfxL.assign(N*2+2,0);
        diff.assign(N+2,0);

        for(int i=0;i<N;++i){
            cin>>L[i]>>R[i];
            ++pfxR[R[i]];
            ++sfxL[L[i]];
        }

        for(int i=1;i<=N*2;++i){
            pfxR[i]+=pfxR[i-1];
        }
        for(int i=N*2;i>=1;--i){
            sfxL[i]+=sfxL[i+1];
        }

        for(int i=0;i<N;++i){
            int minn=pfxR[L[i]-1]+1;
            int maxx=N-sfxL[R[i]+1];

            ++diff[minn];
            --diff[maxx+1];
        }

        int res=0;
        for(int i=1;i<=N;++i){
            res+=diff[i];
            cout<<res<<'\n';
        }
    }
    return 0;
}