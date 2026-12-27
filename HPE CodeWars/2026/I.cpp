#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int N,M;
signed main(){
    while(cin>>N>>M){
        vector<int>box(N);
        vector<int>peo(M);
        for(int i=0;i<N;++i){cin>>box[i];}
        for(int i=0;i<M;++i){cin>>peo[i];}

        sort(box.begin(),box.end());
        sort(peo.begin(),peo.end());
        //for(int n:box){cout<<n<<' ';}
        int posb=0,posp=0;
        while(posb<box.size() && posp<peo.size()){
            if(box[posb]<=peo[posp]){
                ++posb;
            }
            ++posp;
        }
        cout<<posb<<'\n';
    }
    return 0;
}
/*
5 4
2 5 3 8 6
3 4 5 7
*/
/*
4
*/
