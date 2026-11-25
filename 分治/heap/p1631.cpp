#include<iostream>
#include<queue>
#include<vector>
using namespace std;
using ll=long long;
typedef struct Node {
    int x;
    int y;
    ll sum;
    bool operator < (const Node& a) const {
        return sum > a.sum;
    }
}Node;
vector<int>x,y;
int main()
{
    int n;
    cin>>n;
    priority_queue<Node> dq;
    for(int i=1;i<=n;i++)
    {
        int a;
        cin>>a;
        x.push_back(a);
    }
    for(int i=1;i<=n;i++)
    {
        int a;
        cin>>a;
        y.push_back(a);
    }
    for(int i=1;i<=n;i++)
    {
        Node tmp;
        tmp.x=i;
        tmp.y=1;
        tmp.sum=x[i-1]+y[0];
        dq.push(tmp);
    }
    for(int i=1;i<=n;i++)
    {
        Node tmp=dq.top();
        dq.pop();
        cout<<tmp.sum<<" ";
        
        if(tmp.y<n)
        {
            tmp.y++;
            tmp.sum=x[tmp.x-1]+y[tmp.y-1];
            dq.push(tmp);
        }
    }
    return 0;
}


