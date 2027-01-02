#include <algorithm>
#include <iostream>
#include <vector>
#include <algorithm>

#define int long long
using namespace std;

signed main() {
    int N,Q;
    while(cin>>N){
        vector<int>a(N);
        for(int i=0;i<N;++i){
            cin>>a[i];
        }
        sort(a.begin(),a.end());

        vector<int>pfx(N+1,0);
        for(int i=1;i<=N;++i){
            pfx[i]=pfx[i-1]+a[i-1];
        }

        cin>>Q;

        int c=0,d=0,x;
        while(Q--){
            cin>>x;

            c+=x;
            d=max(d+x,0LL);

            int k=lower_bound(a.begin(),a.end(),d-c)-a.begin();

            long long ans=k*d+(pfx[N]-pfx[k])+(N-k)*c;
            cout<<ans<<'\n';
        }
    }
    return 0;
}