#include <iostream>
#include <string>
using namespace std;

signed main(){
    int A,B;
    string S1,S2;
    while(cin>>S1>>A>>S2>>B){
        if(A==B){
            cout<<"DRAW\n";
        }else if(A>B){
            cout<<S1<<'\n';
        }else{
            cout<<S2<<'\n';
        }
    }
    return 0;
}