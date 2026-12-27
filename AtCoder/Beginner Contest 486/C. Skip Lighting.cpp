#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int N,K,cnt;
string S;
signed main() {
    cin>>N>>K>>S;

    cnt=0;
    for(int i=0;i<N;++i){
        int pos=i;
        if(S[pos]=='o'){
            ++cnt;
        }
        while(S[pos]=='o'){
            S[pos]='.';
            pos+=K;
            if(pos>=N){break;}
        }
    }
    cout<<cnt<<'\n';
    return 0;
}
