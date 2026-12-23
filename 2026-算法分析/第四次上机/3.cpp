#include<bits/stdc++.h>
using namespace std;
#define M 100005
int fa[M];

int find(int a)
{
    if(fa[a]==a)
    return a;
    else{
        fa[a]=find(fa[a]);
        return fa[a];
    }
}
void join(int a,int b)
{
    if(find(a)==find(b))
    return;
    else{
        fa[find(b)]=find(a);
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        fa[i]=i;
    }
    for(int i=0;i<m;i++)
    {
        int a,b;
        cin>>a>>b;
        
        join(a,b);

        
    }
    int ans=0;
    for(int i=1;i<=n;i++)
    {
        if(find(i)==i)
        {
            ans++;
        }
    }
    ans--;
    cout<<ans<<endl;
    return 0;

}
