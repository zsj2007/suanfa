#include<bits/stdc++.h>
using namespace std;
#define M 105
#define INF 2147483647
long long  dis[M][M];
long long temp[M][M];
int n,m;

long long ans;
long long ans1;
int main()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            dis[i][j]=INF;
        }
    }
    
    for(int i=0;i<m;i++)
    {
        long long a,b,c;
        scanf("%lld%lld%lld",&a,&b,&c);
        dis[a][b]=c;
        dis[b][a]=c;
    }
    for(int i=1;i<=n;i++)
    {
        dis[i][i]=0;
    }
    for(int k=1;k<=n;k++)
    {
        for(int i=1;i<=n;i++)
        {   
            if(dis[i][k]==INF)
            continue;
            for(int j=1;j<=n;j++)
            {
                if(dis[k][j]==INF)
                continue;
                else
                {
                    dis[i][j]=min(dis[i][k]+dis[k][j],dis[i][j]);
                

                    

                }
            }
        }
    }
    for(int i=1;i<=n;i++)
    {
        for(int j=i;j<=n;j++)
        {
            ans+=dis[i][j];
        }
    }
    for(int i=1;i<=n;i++)
    {
        for(int j=i;j<=n;j++)
        {
            for(int a=1;a<=n;a++)
            {
                for(int b=1;b<=n;b++)
                {
                    temp[a][b]=dis[a][b];
                }
            }
            temp[i][j]=0;
            temp[j][i]=0;
            for(int a=1;a<=n;a++)
            {
                for(int b=1;b<=n;b++)
                {
                    temp[a][b]=min(temp[a][b],temp[a][i]+temp[i][b]);
                }
            }
             for(int a=1;a<=n;a++)
            {
                for(int b=1;b<=n;b++)
                {
                    temp[a][b]=min(temp[a][b],temp[a][j]+temp[j][b]);
                    

                }
            }
        
        ans1=0;
        for(int a=1;a<=n;a++)
        {
            for(int b=a;b<=n;b++)
            {
                ans1+=temp[a][b];
            }
        }
        ans=min(ans,ans1);}
    }
    printf("%lld",ans);
    return 0;

}