#include<bits/stdc++.h>
using namespace std;
#define M 200005
vector<long long>num(M);
vector<int>idx(M);
int n,m;
long long ans;
int cha[M];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];

    }
    for(int i=0;i<m;i++)
    {
        int l,r;
        cin>>l>>r;
        cha[l]++;
        cha[r+1]--;
    }
    for(int i=1;i<=n;i++)
    {
        idx[i]=idx[i-1]+cha[i];
    }
    sort(num.begin(),num.end(),greater<int>());
    sort(idx.begin(),idx.end(),greater<int>());
    for(int i=0;i<n;i++)
    {
        ans+=num[i]*idx[i];
    }
    cout<<ans<<endl;
    return 0;
}
/*
二、以后怎么避免？
我建议你养成一个习惯：

写完代码后，不要只判断使用了哪些算法，而要从头到尾检查每一段循环的执行次数。

尤其注意三种情况：
1. 嵌套循环： 内层循环是否可能执行 \(O(n)\) 次？
2. while 循环： 指针是否单调移动？有没有可能反复扫描？
3. STL 操作： sort、`find`、`erase`、`clear` 等操作本身也有复杂度。*/