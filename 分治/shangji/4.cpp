#include<bits/stdc++.h>
using namespace std;
int T;
int n;
struct num{
    long long  x;
    long long y;
    int idx;

};
vector<num>nub;
int main()
{
    scanf("%d",&T);
    for(int i=0;i<T;i++)
    {
        scanf("%d",&n);
        nub.resize(n);
        for(int j=0;j<n;j++)
        {
            long long  a,b;
            
            scanf("%lld.%lld",&a,&b);
            nub[j].x=a;
            nub[j].y=b;
            nub[j].idx=j;

        }
        sort(nub.begin(),nub.end(),[](const num& x,const num& y)
        {
            if(x.x!=y.x)
            return x.x<y.x;
            else
            {return x.idx<y.idx;}
        });
        for(int i=0;i<n;i++)
        {
            printf("%lld.%lld ",nub[i].x,nub[i].y);
            
        }
        cout<<endl;
    }
    return 0;
}
