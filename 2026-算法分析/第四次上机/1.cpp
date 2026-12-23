#include<bits/stdc++.h>
using namespace std;
struct Num{
    double w;
    double v;
    double ave;
} ;
vector<Num>num(1005);
bool judge(double a,double b)
{
    if(fabs(a-b)<0.00001)
    return true;
    else{
        return false;
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    double m;
    cin>>n>>m;
    for(int i=0;i<n;i++)
    {
        cin>>num[i].w>>num[i].v;
     num[i].ave=(double)num[i].v/(double)num[i].w;

    }
    sort(num.begin(),num.end(),[](const Num &a,const Num &b){
        return a.ave>b.ave;
    });
    double ans=0;
    for(int i=0;i<n;i++)
    {
        if(m>=num[i].w)
        {
            ans+=num[i].v;
            m-=num[i].w;
        }
        else if(m>0){
            ans+=m*num[i].ave;
            m=0;
            break;


        }
        else{
            break;
        }
    }
    cout <<fixed <<setprecision(6) <<ans<< endl;
    return 0;
}