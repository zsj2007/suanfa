#include<bits/stdc++.h>
using namespace std;
#define max 310
#define maxn 1100000000000
long long ans[max][max];
long long tmp[max][max];
long long num[max];
int main()
{
    int k;
    int n;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
    }
    for(int i=1;i<=n;i++)
    {
        for(int j=i;j<=n;j++)
        {
            if(j>i)
            tmp[i][j]=tmp[i][j-1]+num[j];
            else
            {
                tmp[i][j]=num[i];
            }
        }

    }
    for(int l=2;l<=n;l++)
    {
        for(int i=1;i<=n-l+1;i++)
        {
            ans[i][i+l-1]=tmp[i][i+l-1];
            long long tmpp=maxn;
            for( k=i;k<=i+l-2;k++)//!!!!!
            {
                tmpp=min(ans[i][k]+ans[k+1][i+l-1],tmpp);
            }
            ans[i][i+l-1]+=tmpp;
        }
    }
    cout<<ans[1][n]<<endl;
    return 0;
}
