#include <iostream>
#include <set>
using namespace std;

signed main(){
    int N,M,tmp,A,B;
    cin>>N>>M;

    set<int>dat;
    for(int i=0;i<N;++i){
        cin>>tmp;
        dat.insert(tmp);
    }

    for(int i=0;i<M;++i){
        cin>>A>>B;
        dat.erase(A);
        dat.insert(B);
    }

    for(int n:dat){
        cout<<n<<' ';
    }

    return 0;
}
