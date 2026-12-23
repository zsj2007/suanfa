#include<bits/stdc++.h>
using namespace std;
int po[505][505];
int n,m;
int main()
{
cin>>n>>m;
for(int i=0;i<m;i++)
{
    int x,y;
    cin>>x>>y;
    po[x][y]=1;
}
for(int i=1;i<=n;i++)
{
    po[i][i]=1;
}

for(int k=1;k<=n;k++)
{
    for(int j=1;j<=n;j++)
    {if(po[j][k]==0)
        continue;
        for(int i=1;i<=n;i++)
        {
            if(po[k][i]==0)
            continue;
            po[j][i]=1;
        }
}
}
for(int i=1;i<=n;i++)
{
    for(int j=1;j<=n;j++)
    {
        cout<<po[i][j];
    }
    cout<<'\n';
}
    return 0;}