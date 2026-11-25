#include<bits/stdc++.h>
using namespace std;
#define M 5005
int fa[M];
int find(int a);
void join(int a,int b);
int n,m,p;



int main()
{

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m>>p;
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
    for(int i=0;i<p;i++)
    {
        int a,b;
        cin>>a>>b;
        if(find(a)==find(b))
        {
            cout<<"Yes"<<endl;;

        }
        else
        {
            cout<<"No"<<endl;
        }
    }
    

return 0;
}
int find(int a)
{
    queue<int>q;
    q.push(a);
    while(!q.empty())
    {
        int b=q.front();
        q.pop();
        if(fa[b]==b)
        {
            fa[a]=b;
            return b;
        }
        else{
            q.push(fa[b]);
        }
    }
}//return
void join(int a,int b)
{
    int a1=find(a);
    int b1=find(b);
    if(a1!=b1)
    {
        fa[b1]=a1;
    }
}
