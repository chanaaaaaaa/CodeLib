#include <iostream>

using namespace std;

signed main(){
    int N,M;
    while(cin>>N>>M){
        if(N<=30){
            cout<<"0\n";
            continue;
        }

        if(M>=1500){M=1500;}

        M=M/500;
        N-=M*60;

        if(N<=30){
            cout<<"0\n";
            continue;
        }

        int fee=(((N-1)/60)+1)*60;
        if(fee>300){
            cout<<"300\n";
        }else{
            cout<<fee<<'\n';
        }
    }
    return 0;
}
