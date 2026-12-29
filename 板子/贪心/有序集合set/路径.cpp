#include<bits/stdc++.h>
using namespace std;

using PII = pair<int,int>;

const int N = 1000005;

PII pos[N];      // pos[k]：数字 k 所在的坐标
set<PII> s;      // 已选中的路径必经点
vector<int> ans;

int n,m;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
        {
            int x;
            cin >> x;
            pos[x]={i,j};
        }

    // 加入虚拟起点和终点，避免迭代器越界
    s.insert({0,0});
    s.insert({n+1,m+1});

    for(int k=1;k<=n*m;k++)
    {
        auto [x,y]=pos[k];

        // 按照 pair 字典序寻找后继
        auto R=s.lower_bound({x,y});

        // 寻找前驱
        auto L=prev(R);

        // 判断能否插入当前路径
        if(L->first<=x && L->second<=y &&
           x<=R->first && y<=R->second)
        {
            s.insert({x,y});
            ans.push_back(k);
        }

        // 路径上的格子已经选满
        if(ans.size()==n+m-1)
            break;
    }

    for(int x:ans)
        cout << x << " ";

    return 0;
}