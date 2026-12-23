#include<bits/stdc++.h>
using namespace std;
#define M 200005
int vis[M];
struct Bran{
    int nxt;
    int to;
    

};
struct Node
{
    int val;
    int thre;
};

int h[M];
Bran bran[2*M];
Node node[M];
int cnt;
long long dp[M][2];
void dfs(int a)
{
    vis[a]=1;
    int yezi=1;
    int zi=0;
    long long sum=0;
    vector<long long>qu;
    for(int i=h[a];i;i=bran[i].nxt)
    {
        int b=bran[i].to;
        if(vis[b])
        {
            continue;
        }
        dfs(b);
        yezi=0;
        int delta=dp[b][0]-dp[b][1];
        qu.push_back(delta);
        zi++;
        sum+=dp[b][1];

    }
    if(yezi==1)
    {
        if(node[a].thre==0)
        {
            dp[a][1]=node[a].val;
            dp[a][0]=0;
        }
        else if(node[a].thre==1)
        {
            dp[a][0]=node[a].val;
            dp[a][1]=0;
        }
        else
        {
            dp[a][0]=0;
            dp[a][1]=0;
            
        }
    }
    else
    {
        sort(qu.begin(),qu.end(),greater<long long>());
        int len=qu.size();
        long long qian[len+1];
        qian[0]=0;
        qian[1]=qu[0];
        for(int i=2;i<=len;i++)
        {
            qian[i]=qian[i-1]+qu[i-1];
        }
        for(int i=zi;i>=0;i--)
        {
            dp[a][1]=max(dp[a][1],sum+qian[zi-i]+(i==node[a].thre?node[a].val:0));
             dp[a][0]=max(dp[a][0],sum+qian[zi-i]+((i+1)==node[a].thre?node[a].val:0));
        }
    }
    return;
}

int main()
{
    int t;
    cin>>t;
    while(t>0)
    {
        t--;
        int n;
        cin>>n;
        cnt=0;
    fill(h,h+n+1,0);
    fill(vis,vis+n+1,0);

    for(int i=1;i<=n;i++)
    dp[i][0]=dp[i][1]=0;
        for(int i=1;i<=n;i++)
        {
            cin>>node[i].thre;
        }
         for(int i=1;i<=n;i++)
        {
            cin>>node[i].val;
        }
        for(int i=1;i<n;i++)
        {
            int a,b;
            cin>>a>>b;
            bran[++cnt].nxt=h[a];
            bran[cnt].to=b;
            h[a]=cnt;
            bran[++cnt].nxt=h[b];
            bran[cnt].to=a;
            h[b]=cnt;
        }
        dfs(1);
        cout<<dp[1][1]<<endl;
    }
    
    return 0;
}