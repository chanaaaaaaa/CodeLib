#pragma GCC optimize("Ofast,unroll-loops,no-stack-protector,fast-math")
//#pragma GCC target("avx")
#include <iostream>
#include <vector>

using namespace std;

//block
constexpr int MOD=1000000007;

int N;
signed main(){
    while(cin>>N){
        vector<string>mp(N,string());
        vector<vector<int>>DP(N,vector<int>(N,0));
        for(int i=0;i<N;++i){
            cin>>mp[i];
        }
        if(mp[0][0]=='*' || mp[N-1][N-1]=='*'){
            cout<<"0\n";
            break;
        }

        DP[0][0]=1;
        for(int i=0;i<N;++i){
            for(int j=0;j<N;++j){
                if(mp[i][j]=='*'){continue;}
                if(i+1<N && mp[i+1][j]!='*'){
                    DP[i+1][j]=(DP[i][j]+DP[i+1][j])%MOD;
                }
                if(j+1<N && mp[i][j+1]!='*'){
                    DP[i][j+1]=(DP[i][j]+DP[i][j+1])%MOD;
                }
            }
        }
        cout<<DP[N-1][N-1]<<'\n';
    }
    return 0;
}