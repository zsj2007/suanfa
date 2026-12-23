#include<bits/stdc++.h>
using namespace std;
#define M 500005
const int inf=2147483647;
int cnt;
int h[M];
struct Bran
{
    int nxt;
    int to;
    int val;
};
Bran bran[M];
void add(int a,int b){
    bran[++cnt].nxt=h[a];
    bran[cnt].to=b;
    h[a]=cnt;
}
int n,m;
int dp[M][2];

void bfs(int s)
{
   

    queue<int> qu;

    qu.push(s);
    

    while(!qu.empty())
    {
        int u=qu.front();
        qu.pop();

        for(int i=h[u];i;i=bran[i].nxt)
        {
            int v=bran[i].to;

            if(dp[v][0]!=-1&&dp[v][1]!=-1)
                continue;
            else if(dp[v][0]==-1&&dp[u][1]!=-1)
            {
                dp[v][0]=dp[u][1]+1;
                 qu.push(v);
            }
            else if(dp[v][1]==-1&&dp[u][0]!=-1)
            {
                dp[v][1]=dp[u][0]+1;
                 qu.push(v);
            }
           
        }
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t>0)
    {
        t--;
    cin>>n>>m;
    cnt=0;
    //memset(bran,0,sizeof(bran));
    memset(h,0,sizeof(h));
    for(int i=0;i<m;i++)
    {
        int a,b;
        cin>>a>>b;
        add(a,b);

    }
    memset(dp,-1,sizeof(dp));
    dp[1][0]=0;
    bfs(1);
    for(int i=1;i<=n;i++)
    {
        if(dp[i][0]==-1)
        {
            cout<<"-1"<<' ';
        }
        else
        {
            cout<<dp[i][0]/2<<' ';
        }
    }
    cout<<endl;
    }
    return 0;



}
