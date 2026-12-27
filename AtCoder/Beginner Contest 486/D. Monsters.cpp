#include <algorithm>
#include <iostream>
#include <vector>

#define int long long
using namespace std;

int N;
const int INF=4e18;
signed main(){

    cin>>N;
    vector<int>L(N),P(N);
    for(int i=0;i<N;++i){
        cin>>L[i]>>P[i];
    }

    if(L[N-1]>N){
        cout<<"-1\n";
        return 0;
    }

    vector<int>dp(L[N-1]+1,INF);
    dp[1]=0;

    int max_lv=1;
    for(int i=0;i<N-1;++i){
        int upper=min(max_lv,L[N-1]-1);
        if(L[i]<=upper){
            for(int j=upper;j>=L[i];--j){
                int cand=dp[j]+P[i];

                if(cand<dp[j+1]){dp[j+1]=cand;}
            }
            if(max_lv<L[N-1]){
                ++max_lv;
            }
        }
    }

    if(max_lv<L[N-1]){
        cout<<"-1\n";
    }else{
        cout<<dp[L[N-1]]+P[N-1]<<'\n';
    }

    return 0;
}
