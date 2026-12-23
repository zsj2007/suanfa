/*#include<bits/stdc++.h>
using namespace std;
#define M 500
long long dp[M][M];
int cnt[M];
int n;
vector<pair<int,int>> pai(n);

long long bst(int l,int r,int count)
{
    if(l==r)
    {
        return 1LL*(count+1)*dp[l][l];
    }
    else
    {
    for(int i=l;i<=r;i++)
    {
        fill
        
        if(i==l)
        {
            dp[l][r]=min(dp[l][r],dp[l][l]*(count+1)+bst(l+1,r,count+1));
            return dp[l][r];
        }
        else if(i==r)
        {
            
            dp[l][r]=min(dp[l][r],bst(l,r-1,count+1)+dp[r][r]*(count+1));
            return dp[l][r];
        }
        else{
            dp[l][r]=min(dp[l][r],bst(l,i-1,count+1)+dp[i][i]*(count+1)+bst(l+1,r,count+1));
            return dp[l][r];
        }
    }
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    memset(dp,0x3f,sizeof(dp));
    for(int i=0;i<n;i++)
    {
        cin>>dp[i][i];
    }
    
  long long ans=bst(0,n-1,0);
    cout<<ans<<endl;
    return 0;



}
    */
#include <bits/stdc++.h>
using namespace std;

#define M 505

long long dp[M][M];
long long p[M], sum[M];

int root[M][M];  // 记录每个区间的最优根节点
int L[M], R[M];   // 每个节点的左右儿子

int n;

long long bst(int l, int r)
{
    if (l > r) return 0;

    if (dp[l][r] != -1)
        return dp[l][r];

    long long ans = LLONG_MAX;

    // 当前区间的权值之和
    long long total = sum[r] - sum[l - 1];

    // 枚举每个节点作为根
    for (int i = l; i <= r; i++)
    {
        long long left = bst(l, i - 1);
        long long right = bst(i + 1, r);

        long long cost = left + right + total;

        if (cost < ans)
        {
            ans = cost;
            root[l][r] = i;
        }
    }

    return dp[l][r] = ans;
}

// 根据记录的最优根节点还原整棵树
void build(int l, int r)
{
    if (l > r) return;

    int k = root[l][r];

    if (l < k)
    {
        L[k] = root[l][k - 1];
        build(l, k - 1);
    }

    if (k < r)
    {
        R[k] = root[k + 1][r];
        build(k + 1, r);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    memset(dp, -1, sizeof(dp));
    fill(L, L + M, -1);
    fill(R, R + M, -1);

    for (int i = 1; i <= n; i++)
    {
        cin >> p[i];
        sum[i] = sum[i - 1] + p[i];
    }

    cout << bst(1, n) << '\n';

    build(1, n);

    for (int i = 1; i <= n; i++)
    {
        cout << L[i] << " " << R[i] << '\n';
    }

    return 0;
}