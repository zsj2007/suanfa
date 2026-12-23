#include<bits/stdc++.h>
using namespace std;
int n;
int num[5005];
void swap(int *a,int *b)
{
    int tmp;
    tmp=*b;
    *b=*a;
    *a=tmp;
}
long long cnt;
int main()
{
    scanf("%d",&n);
    for(int i=0;i<n;i++)
    {
     scanf("%d",&num[i]);
    }
    for(int i=1;i<n;i++)
    {
        int tmp=i;
        for(int j=i-1;j>=0;j--)
        {
            if(num[j]>num[tmp])
            {swap(&num[tmp],&num[j]);
                cnt++;
                tmp=j;
            }
        }
   
        
    }
    for(int i=0;i<n;i++)
    cout<<num[i]<<' ';
    cout<<endl;
    cout<<cnt;
    return 0;
}