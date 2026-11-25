#include<bits/stdc++.h>
using namespace std;
int m,n;
int num[50][1005];
int ans;
int mi(int k1,int k2,int i)
{
    if(k2==k1)
    {
        if(num[i][k1]==0)
        return 0;
        else
        return 1;
    }
    else
    {int ans=((mi(k1,(k1+k2)/2,i)+mi((k1+k2)/2+1,k2,i))&(mi(k1,(k1+k2)/2,i)-mi((k1+k2)/2+1,k2,i)));
        return ans;}
}
int main()
{
    int min=1000000;
    int flag=-1;
    int flag1=0;
    scanf("%d",&m);
    for(int i=0;i<m;i++)
    {
        scanf("%d",&n);
        for(int j=1;j<=n;j++)
        {
            scanf("%d",&num[i][j]);
        }
        ans=mi(1,n,i);
    if(ans<=min)
    {
        min=ans;
        flag=i;
        flag1=n;
    }

    }
    for(int i=1;i<=flag1;i++)
    {
        printf("%d ",num[flag][i]);
    }
    return 0;

}