#include<bits/stdc++.h>
using namespace std;
#define M 500005
int n,m;
int to[M],h[M],nxt[M],cnt,val[M];
int num[M],inq[M];
deque<int>dq;
#define INF 2147483647
int dis[M];
void add(int a,int b,int c);
void spfa();
int main()
{
    
   
   scanf("%d%d",&n,&m);
   for(int i=0;i<m;i++)
   {
    int a,b;
   
        scanf("%d%d",&a,&b);
        add(a,b,-1);
  
   }
spfa();
return 0;

}
void add(int a,int b,int c)
{
    to[++cnt]=b;
    val[cnt]=c;
    nxt[cnt]=h[a];
    h[a]=cnt;
}
void spfa()
{
    for(int i=1;i<=n;i++)
    {
        add(0,i,0);
        dis[i]=INF;
        inq[i]=0;
    }
    dq.push_back(0);
    while(!dq.empty())
    {
        int v=dq.front();
        inq[v]=0;
        dq.pop_front();
        for(int i=h[v];i;i=nxt[i])
        {
            if(dis[to[i]]>(dis[v]+val[i]))
            {
                dis[to[i]]=min(dis[to[i]],dis[v]+val[i]);
            if(!inq[to[i]])
            {
            dq.push_back(to[i]);
            inq[to[i]]=1;
            num[to[i]]++;
            if(num[to[i]]>n+1)
            {
                printf("No");
            return;
            }
            }
            }
        }



    }
    

printf("Yes");
}



#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> graph(n + 1);
    vector<int> indegree(n + 1, 0);

    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        graph[a].push_back(b);
        ++indegree[b];
    }

    queue<int> q;
    for (int u = 1; u <= n; ++u) {
        if (indegree[u] == 0) {
            q.push(u);
        }
    }

    int processed = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ++processed;

        for (int v : graph[u]) {
            if (--indegree[v] == 0) {
                q.push(v);
            }
        }
    }

    cout << (processed == n ? "Yes" : "No") << '\n';
    return 0;
}