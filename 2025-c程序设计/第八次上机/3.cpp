/*#include<bits/stdc++.h>
using namespace std;
int n,m;
int l[100005];
vector<vector<string>>v;

int main()
{
    cin>>n>>m;
    for(int i=0;i<n;i++)
    {
        cin>>l[i];
    }
    for(int i=0;i<n;i++)
    {
        vector<string>tmp;
        for(int j=1;j<=l[i];j++)
        {
            string s;
            cin>>s;
            tmp.push_back(s);
        }
        v.push_back(tmp);
    }
    for(int i=1;i<=m;i++)
    {
        int a,b;
        cin>>a>>b;
        swap(v[a - 1][0], v[b - 1][0]);
    }

    
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<l[i];j++)
        {
            cout<<v[i][j];
        }
        cout<<endl;
    }
    return 0;
}
*/
#include<bits/stdc++.h>
using namespace std;
vector<string>s;
int n,m;
int main()
{
    cin>>n>>m;
     for(int i=0;i<n;i++)
    {
        int ttt;
        cin>>ttt;
    }
    for(int i=0;i<n;i++)
    {string a;
    cin>>a;
    s.push_back(a);}
   
    for(int j=0;j<m;j++)
    {
        int x,y;
        cin>>x>>y;
        swap(s[x-1],s[y-1]);

    }
    for(int i=0;i<n;i++)
    {
        cout<<s[i]<<endl;
    }
return 0;
}

