#include<bits/stdc++.h>
using namespace std;
#define M 1005
int fa[M];

int find(int a);
int su(int a);
int sum;
int m,n;
int main()
{
    ios::sync_with_stdio(false);
cin.tie(nullptr);
    while(cin>>m&&m!=0)
{
    cin>>n;
    for(int i=1;i<=m;i++)
    {
        fa[i]=i;

    }
    for(int i=0;i<n;i++)
    {
        int a,b;
        cin>>a>>b;
        //if(find(a)!=find(b))
        //{
            //fa[a]=b;
        //}
     
    
    
    int x=find(a);
    int y=find(b);

    if(x!=y)
    {
        fa[x]=y;
    }
    

    }
    sum=0;
    cout<<su(sum)<<endl;
    
    
}
return 0;
}
int find(int a)
{
    if(fa[a]==a)
    return a;
    else{
        return fa[a]=find(fa[a]);
    }
}
int su(int a)
{
for(int i=1;i<=m;i++)
{
    if(fa[i]==i)
    a++;
}
a--;
return a;
} 