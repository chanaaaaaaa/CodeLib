#include <iostream>

using namespace std;

signed main(){
    int N;
    string S;
    cin>>N>>S;
    for(int i=0;i<N;++i){
        if(S[i]=='A'){
            cout<<"Alpha ";
        }else if(S[i]=='B'){
            cout<<"Bravo ";
        }else{
            cout<<"Charlie ";
        }
    }
    return 0;
}
