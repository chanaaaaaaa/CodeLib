#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
using namespace std;

signed main(){
    int N;
    string S;

    while(cin>>S>>N){
        vector<int>cnt(10,0);
        for(char c:S){
            ++cnt[c-'0'];
        }
        sort(S.begin(),S.end());

        do{
            if(S[0]=='0'){continue;}

            int x=stoi(S);
            int tmp=x;
            vector<int>cntt(10,0);

            while(tmp){
                ++cntt[tmp%N];
                tmp/=N;
            }
            if(cntt==cnt){
                cout<<x<<'\n';
            }

        }while(next_permutation(S.begin(),S.end()));
    }
    return 0;
}