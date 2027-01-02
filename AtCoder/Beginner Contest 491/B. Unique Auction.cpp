#include <iostream>
#include <map>
#include <utility>
using namespace std;

signed main(){
    int N,A;
    while(cin>>N){
        map<int,pair<int,int>>mp;
        for(int i=1;i<=N;++i){
            cin>>A;
            if(mp[A].second==0){mp[A].first=i;}
            ++mp[A].second;
        }

        int res=0,res_p=-1;
        for(auto it:mp){
            if(it.second.second==1){
                if(it.first>=res){
                    res=it.first;
                    res_p=it.second.first;
                }
            }
        }
        cout<<res_p<<'\n';
    }
    return 0;
}