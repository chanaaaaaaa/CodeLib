#include <iostream>
#include <algorithm>
#include <utility>
#include <vector>

using namespace std;

inline bool cmp(const pair<pair<int,int>,string>&a, const pair<pair<int,int>,string>&b){
    if(a.first.second==b.first.second){
        if(a.first.second==b.first.second){
            return a.second<b.second;
        }
        return a.first.first<b.first.first;
    }
    return a.first.second<b.first.second;
}

signed main(){

    int N;
    while(cin>>N){
        vector<pair<pair<int,int>,string>>dat(N);
        for(int i=0;i<N;++i){
            cin>>dat[i].second;
            cin>>dat[i].first.first;
            cin>>dat[i].first.second;
        }
        sort(dat.begin(),dat.end(),cmp);
        /*
        for(int i=0;i<N;++i){
            cout<<dat[i].second<<' ';
            cout<<dat[i].first.first<<' ';
            cout<<dat[i].first.second<<'\n';
        }*/

        vector<string>ans;
        int prev=0;
        ans.push_back(dat[0].second);
        for(int i=1;i<N;++i){
            if(dat[i].first.first>=dat[prev].first.second){
                prev=i;
                ans.push_back(dat[i].second);
            }
        }

        cout<<ans.size()<<'\n';
        for(string &c:ans){cout<<c<<' ';}
        cout<<'\n';
    }
    return 0;
}
/*
5
A 1 4
B 3 5
C 0 6
D 5 7
E 8 9
*/
/*
3
A D E
*/
