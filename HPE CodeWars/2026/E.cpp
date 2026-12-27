#include <iostream>
#include <string>

using namespace std;

signed main(){
    string S;
    while(cin>>S){
        for(int i=0;i<S.size();){
            int j=i;
            for(;j<S.size();++j){
                if(S[i]!=S[j]){break;}
            }
            cout<<S[i]<<j-i;
            i=j;
        }
        cout<<'\n';
    }
    return 0;
}
