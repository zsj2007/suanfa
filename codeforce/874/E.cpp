#include<bits/stdc++.h>
using namespace std;
#define M 200005
int par[M],num[M];
bool canmerge[M];
void join(int a,int b);
int find(int a);
int n_merge;
int c_merge;
int min1,max1,sum;
int main()
{
    int t;
    cin>>t;
    while(t>0)
    {
        t--;
        int n;
        cin>>n;
        c_merge=0;
        sum=0;
         for(int i=1;i<=n;i++)
        {
            
            par[i]=i;
            canmerge[i]=false;

        }
        for(int i=1;i<=n;i++)
        {
            int a;
            cin>>a;
            num[i]=a;
            join(i,a);

        }
        for(int i=1;i<=n;i++)
        {
            if(num[num[i]]==i&&canmerge[find(i)]!=true)
            {
                canmerge[find(i)]=true;
                c_merge++;
            }
            if(par[i]==i)
            {
                sum++;
            }

        }
        max1=sum;
        if(c_merge==0||c_merge==1)
        min1=max1;
        else
        {
            min1=max1-c_merge+1;
        }
        cout<<min1<<' '<<max1<<endl;

    }
    return 0;
}
int find(int a)
{
    if(par[a]!=a)
    {
        par[a]=find(par[a]);
    }
    return par[a];
}
void join(int a,int b)
{
    int a1=find(a);
    int b1=find(b);
    if(a1!=b1)
    {
        par[par[a]]=b1;
    }
}