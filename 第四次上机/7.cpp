#include <bits/stdc++.h>
using namespace std;
 long long INF =0x3f3f3f3f3f3f;
 int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n, S, C, H;
    cin >>n>>S>>C>>H;
    vector<long long> r(n+1),sum(n+1),wei(n+1);

    for (int i = 1; i <= n; i++) {
        cin >> r[i];
        sum[i]=sum[i-1]+r[i];
        wei[i]=wei[i-1]+i*r[i];
    }

    vector<long long> dp(n + 1, INF);
    dp[0]=0;
    for (int i = 1; i <=n; i++) {
        for (long long j = 1; j <=i; j++) {
            long long cnt = sum[i]- sum[j - 1];
            long long buy = cnt *C;
            long long sto = H *(wei[i]-wei[j-1]-j*cnt);
            dp[i] = min(dp[i],dp[j-1] +S+buy+sto);


        }
    }
    cout<<dp[n]<<endl;
    return 0;
}