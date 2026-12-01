#include <iostream>
#include <vector>

#define int long long
using namespace std;

int N,M,K,Ls,Rs;
vector<int>dat;

inline bool check(int x){
    int cnt=0;
    for(int i=0;i<N;++i){
        cnt+=dat[i]/x;
    }
    return cnt>=M;
}

signed main(){
    while(cin>>N>>M>>K){
        dat.assign(N,0);
        Rs=0;Ls=0;
        for(int i=0;i<N;++i){
            cin>>dat[i];
            Rs+=dat[i];
        }

        while(Rs){
            if(check(Ls+Rs)){
                Ls+=Rs;
            }else{
                Rs/=2;
            }
        }
        if(Ls-K*2<0){cout<<"0\n";continue;}
        cout<<Ls-K*2<<'\n';
    }
    return 0;
}
/*
3 5 2
500 300 200

162
*/
/*
2 3 1
3 3

0
*/
/*
2 1 100
1000000000 1

999999800
*/
