#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    for(int i=0;i<t;i++)
    {
        int x,y,r;
        cin>>x>>y>>r;
        int x1,y1;
        x1=x+r;
        y1=y;
        cout<<x1<<' '<<y1<<endl;
    }
    return 0;
}