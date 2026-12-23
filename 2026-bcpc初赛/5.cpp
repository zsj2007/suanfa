#include<bits/stdc++.h>
using namespace std;
#define M 200005
string s;
int n,c;
int ze[M],on[M];
void cha0(int i),cha1(int j);
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>c;
    on[1]=1;
    on[n]=1;
    cha0(2);
    cout<<'!'<<' ';
    for(int i=1;i<=n;i++)
    {
        if(ze[i]==1)
        cout<<0;
        else
        cout<<1;
    }
    cout<<endl;
}
void cha0(int i)
{
      if(i>n-1)
    return;
    cout<<"R"<<' '<<i<<endl;
        int a;
        cin>>a;
        if(a==c-1)
        {
            ze[i]=1;
            cha1(i);

           
        }
        else
        {
            on[i]=1;
            cha0(i+1);
        }
}
void cha1(int i)
{
    if(i>=n-1)
    return;
    cout<<'L'<<' '<<i<<endl;
    int a;
    cin>>a;
    if(a==c-1)
    {
        on[i+1]=1;
        cha0(i+2);
    }
    else
    {
        ze[i+1]=1;
        cha1(i+1);

    }
}
