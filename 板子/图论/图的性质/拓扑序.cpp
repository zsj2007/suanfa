#include<bits/stdc++.h>
using namespace std;
#define M 10005
struct Bran{
    int to;
    int nxt;

};
Bran bran[M];
int h[M];
int cnt;
int idx;
int id[M];
int n,m;
bool vis[M];
queue<int>qu;
/*void dfs()
{
    while(!qu.empty())
    {
        int a=qu.front();
        id[++idx]=a;
        for(int j=h[a];i;i=bran[j].nxt)
        {
            qu.push(bran[j].to);
        }
    }
}*/
/*void dfs(int a)
{
    id[++idx]=a;
    for(int i=h[a];i;i=bran[i].nxt)
    {
        dfs(bran[i].to);
    }
    return;
}*/
void dfs(int a)
{
    vis[a]=true;
    for(int i=h[a];i;i=bran[i].nxt)
    {
        int b=bran[i].to;
        if(!vis[b])
        {
            dfs(b);
        }
    }
    id[++idx]=a;//后序记录，倒叙输出，是按照完成时间从晚到早，1>2,1>3,2>3，后序保证321.
    //而前序按照进入时间，可能颠倒23
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i=0;i<m;i++)
    {
        int a,b;
        cin>>a>>b;
        bran[++cnt].nxt=h[a];
        bran[cnt].to=b;
        h[a]=cnt;
    }
    for(int i=1;i<=n;i++)
    {
        if(!vis[i])
        {
            dfs(i);
        }
    }
    
    for(int i=n;i>=1;i--)
    {
        cout<<id[i]<<endl;
    }
    return 0;



}

/*
非递归
bool vis[M];
int cur[M];

void dfs(int start)
{
    stack<int> st;
    vis[start] = true;
    cur[start] = h[start];
    st.push(start);

    while (!st.empty())
    {
        int a = st.top();
        int e = cur[a];

        if (e == 0)
        {
            id[++idx] = a;
            st.pop();
            continue;
        }

        cur[a] = bran[e].nxt;
        int b = bran[e].to;
        if (!vis[b])
        {
            vis[b] = true;
            cur[b] = h[b];
            st.push(b);
        }
    }
}
*/