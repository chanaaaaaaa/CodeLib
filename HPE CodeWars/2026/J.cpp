#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int N,M;
char type;
signed main(){
    while(cin>>N>>M){
        vector<int>pR,pB,pY;
        vector<int>bR,bB,bY;
        vector<int>n_tmp;
        vector<char>type_tmp;

        //people in
        n_tmp.resize(N);
        type_tmp.resize(N);
        for(int i=0;i<N;i++){cin>>n_tmp[i];}
        for(int i=0;i<N;++i){cin>>type_tmp[i];}
        for(int i=0;i<N;++i){
            if(type_tmp[i]=='R'){
                bR.push_back(n_tmp[i]);
            }else if(type_tmp[i]=='B'){
                bB.push_back(n_tmp[i]);
            }else if(type_tmp[i]=='Y'){
                bY.push_back(n_tmp[i]);
            }
        }
        sort(bR.begin(),bR.end());
        sort(bB.begin(),bB.end());
        sort(bY.begin(),bY.end());

        //box in
        n_tmp.resize(M);
        type_tmp.resize(M);
        for(int i=0;i<M;i++){cin>>n_tmp[i];}
        for(int i=0;i<M;++i){cin>>type_tmp[i];}
        for(int i=0;i<M;++i){
            if(type_tmp[i]=='R'){
                pR.push_back(n_tmp[i]);
            }else if(type_tmp[i]=='B'){
                pB.push_back(n_tmp[i]);
            }else if(type_tmp[i]=='Y'){
                pY.push_back(n_tmp[i]);
            }
        }
        sort(pR.begin(),pR.end());
        sort(pB.begin(),pB.end());
        sort(pY.begin(),pY.end());
        //
        //cout<<'k';
        //for(int n:box){cout<<n<<' ';}
        int posb=0,posp=0,ans=0;
        while(posb<bB.size() && posp<pB.size()){
            if(bB[posb]<=pB[posp]){
                ++posb;
            }
            ++posp;
        }
        ans+=posb;

        posb=0,posp=0;
        while(posb<bY.size() && posp<pY.size()){
            if(bY[posb]<=pY[posp]){
                ++posb;
            }
            ++posp;
        }
        ans+=posb;

        posb=0,posp=0;
        while(posb<bR.size() && posp<pR.size()){
            if(bR[posb]<=pR[posp]){
                ++posb;
            }
            ++posp;
        }
        ans+=posb;

        cout<<ans<<'\n';
    }
    return 0;
}
/*
6 5
2 4 5 6 8 9
R B R Y B R
3 5 6 7 8
R B R Y B
*/
/*
5
*/
