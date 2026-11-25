#include<stdio.h>
#include<bits/stdc++.h>
int head[105];
int tail[105];

int num[105];
#define max(a,b)(((a)>(b))?(a):(b))
int main(){
    int zong;
    scanf("%d",&zong);
    for(int i=1;i<=zong;i++)
    {
        scanf("%d",&num[i]);
    }
    for(int i=1;i<=zong;i++)
    {
        
        head[i]=1;
        for(int j=1;j<i;j++)
        {
            if(num[j]<num[i])
            head[i]=max(head[i],head[j]+1);
        }
    }
    for(int i=zong;i>=1;i--)
    {
        
        tail[i]=1;
        for(int j=zong;j>i;j--)
        {
            if(num[j]<num[i])
            tail[i]=max(tail[i],tail[j]+1);
        }
    }
    int ans=0;
    int sum;
    for(int i=1;i<=zong;i++)
    {
        sum=tail[i]+head[i];
        ans=max(ans,sum);
        
    }
    ans=zong-ans+1;
    printf("%d",ans);
    return 0;
}