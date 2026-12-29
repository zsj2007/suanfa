#include<bits/stdc++.h>
using namespace std;
long long ans;
long long a[100005],tmp[100005];
int n,k;
void merge_sort(int l,int r)
{
    if(l>=r)
    {
        return;
    }
   
        int mid=(l+r)/2;
        merge_sort(l,mid);
        merge_sort(mid+1,r);
        int x=l;

for(int y=mid+1;y<=r;y++)
{
    while(x<=mid && a[x]<=2LL*k*a[y]+1LL*k*k)
        x++;

    ans+=mid-x+1;
}
    
     int i = l, j = mid + 1;
     int w=l;

    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[w++] = a[i++];
        } else {
          
            tmp[w++] = a[j++];
        }
    }//加左或加右
    
    while (i <= mid)
        tmp[w++] = a[i++];

    while (j <= r)
        tmp[w++] = a[j++];//i或j没加完，全补上

    for (int p = l; p <= r; p++)
        a[p] = tmp[p];

}

int main()
{
     ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>k;
    for(int i=0;i<n;i++)
    {
        cin>>a[i];
    }
    merge_sort(0,n-1);
    cout<<ans<<endl;
    return 0;
} 