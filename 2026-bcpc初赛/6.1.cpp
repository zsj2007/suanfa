#include<bits/stdc++.h>
using namespace std;
#define M 200005

struct Bran{
    long long nxt;
    long long to;
};

struct Node{
    long long val;
    long long thre;
};

long long h[M],fa[M];
Bran bran[M*2];
Node node[M];
int cnt;
long long dp[M][2];

void add(int a,int b)
{
    bran[++cnt].nxt=h[a];
    bran[cnt].to=b;
    h[a]=cnt;
}

// 计算单个节点的DP
void calc(int a)
{
    long long sum=0;
    vector<long long> qu;

    for(int i=h[a];i;i=bran[i].nxt)
    {
        int b=bran[i].to;

        if(b==fa[a])
            continue;

        sum+=dp[b][1];

        long long delta=dp[b][0]-dp[b][1];
        qu.push_back(delta);
    }

    sort(qu.begin(),qu.end(),greater<long long>());

    int zi=qu.size();

    // 前缀和
    vector<long long> qian(zi+1,0);

    for(int i=1;i<=zi;i++)
    {
        qian[i]=qian[i-1]+qu[i-1];
    }

    dp[a][0]=dp[a][1]=0;

    // i表示指向当前节点的子边数量
    for(int i=zi;i>=0;i--)
    {
        long long cur=sum+qian[zi-i];

        // 父边不提供入度
        dp[a][1]=max(dp[a][1],
            cur+(i==node[a].thre?node[a].val:0));

        // 父边提供一个入度
        dp[a][0]=max(dp[a][0],
            cur+(i+1==node[a].thre?node[a].val:0));
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin>>t;

    while(t--)
    {
        int n;
        cin>>n;

        cnt=0;
        fill(h,h+n+1,0);

        for(int i=1;i<=n;i++)
            cin>>node[i].thre;

        for(int i=1;i<=n;i++)
            cin>>node[i].val;

        for(int i=1;i<n;i++)
        {
            int a,b;
            cin>>a>>b;
            add(a,b);
            add(b,a);
        }

        // BFS建立父子关系
        vector<int> order;
        order.reserve(n);
        order.push_back(1);
        fa[1]=0;

        for(int i=0;i<(int)order.size();i++)
        {
            int a=order[i];

            for(int j=h[a];j;j=bran[j].nxt)
            {
                int b=bran[j].to;

                if(b==fa[a])
                    continue;

                fa[b]=a;
                order.push_back(b);
            }
        }

        // 从叶子向根节点进行DP
        for(int i=n-1;i>=0;i--)
        {
            calc(order[i]);
        }

        cout<<dp[1][1]<<'\n';
    }

    return 0;
}