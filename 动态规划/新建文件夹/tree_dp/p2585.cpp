#include<bits/stdc++.h>
using namespace std;
string s;
#define M 500005
vector<int>son[M];
int cnt=0;
int w=1;
void dfs()
{
  if(s[cnt]=='2')
  {
    cnt++;
    int tmp=w;
    son[w].push_back(++w);
    dfs();

    
    son[tmp].push_back(++w);
    dfs();

    
  }
  else if(s[cnt]=='1')
  {
    cnt++;
    son[w].push_back(w+1);
    w++;
    dfs();

  }
  else
  {
    cnt++;
    return ;
  }
    
}
void dfs_max(int a);
void dfs_min(int b);
int ma[M][3];
int mi[M][3];
int main()
{
    getline(cin,s);
    dfs();
    dfs_max(1);
    dfs_min(1);
    int ans1=0,ans2=0;
    ans1=max(max(ma[1][0],ma[1][1]),ma[1][2]);
    ans2=min(min(mi[1][0],mi[1][1]),mi[1][2]);
    cout<<ans1<<" "<<ans2<<endl;
    return 0;

}
void dfs_max(int a)
{
    if(son[a].size()==0)
    {
        ma[a][0]=1;
        ma[a][1]=0;
        ma[a][2]=0;
        return;
    }
    else if(son[a].size()==1)
    {
        
        int b=son[a][0];
        dfs_max(b);
        ma[a][0]=max(ma[b][1],ma[b][2])+1;
        ma[a][1]=max(ma[b][0],ma[b][2]);
        ma[a][2]=max(ma[b][1],ma[b][0]);
    }
    else{
        int b=son[a][0];
        int c=son[a][1];
        dfs_max(b);
        dfs_max(c);
        ma[a][0]=max(ma[b][1]+ma[c][2],ma[b][2]+ma[c][1])+1;
        ma[a][1]=max(ma[b][0]+ma[c][2],ma[b][2]+ma[c][0]);
        ma[a][2]=max(ma[b][0]+ma[c][1],ma[b][1]+ma[c][0]);
    }
}
void dfs_min(int a)
{
    if(son[a].size()==0)
    {
        mi[a][0]=1;
        mi[a][1]=0;
        mi[a][2]=0;
        return;
    }
    else if(son[a].size()==1)
    {
        
        int b=son[a][0];
        dfs_min(b);
        mi[a][0]=min(mi[b][1],mi[b][2])+1;
        mi[a][1]=min(mi[b][0],mi[b][2]);
        mi[a][2]=min(mi[b][1],mi[b][0]);
    }
    else{
        int b=son[a][0];
        int c=son[a][1];
        dfs_min(b);
        dfs_min(c);
        mi[a][0]=min(mi[b][1]+mi[c][2],mi[b][2]+mi[c][1])+1;
        mi[a][1]=min(mi[b][0]+mi[c][2],mi[b][2]+mi[c][0]);
        mi[a][2]=min(mi[b][0]+mi[c][1],mi[b][1]+mi[c][0]);
    }
}