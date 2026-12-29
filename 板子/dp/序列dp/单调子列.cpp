#include<bits/stdc++.h>
using namespace std;

/*==================================================
    最长单调子序列：贪心 + 二分优化通用板子

    参数：
    a：原始整数序列，0基下标
    inc：是否为递增方向
    strict：是否严格单调

    参数对应关系：
    inc=true,  strict=true  ：严格递增 LIS
    inc=true,  strict=false ：不下降 LNDS
    inc=false, strict=true  ：严格递减 LDS
    inc=false, strict=false ：不上升 LNIS

    返回值：
    任意一个满足条件的最长单调子序列
    ans.size()即为最长子序列长度

    时间复杂度：O(n log n)
    空间复杂度：O(n)

    使用条件：
    1. 子序列不要求连续，但必须保持原有顺序
    2. 支持重复元素、负数及空序列
    3. 不保证还原的方案字典序最小

    注意：
    tail数组本身不一定是合法子序列，
    必须利用pre和id还原具体方案。
==================================================*/

vector<int> lis_fast(
    const vector<int>& a,bool inc,bool strict)
{
    int n=a.size();

    if(n==0)
        return {};

    // 递增方向：
    // tail[k]表示长度为k+1的子序列的最小末尾值
    //
    // 递减方向：
    // tail[k]表示长度为k+1的子序列的最大末尾值
    vector<int> tail;

    // id[k]：当前tail[k]对应的原数组下标
    vector<int> id;

    // pre[i]：a[i]在子序列中的前驱下标
    // -1表示没有前驱
    vector<int> pre(n,-1);

    for(int i=0;i<n;i++)
    {
        int k;

        // 严格递增：第一个 >= a[i] 的位置
        if(inc && strict)
        {
            k=lower_bound(
                tail.begin(),tail.end(),a[i]
            )-tail.begin();
        }

        // 不下降：第一个 > a[i] 的位置
        else if(inc && !strict)
        {
            k=upper_bound(
                tail.begin(),tail.end(),a[i]
            )-tail.begin();
        }

        // 严格递减：第一个 <= a[i] 的位置
        else if(!inc && strict)
        {
            k=lower_bound(
                tail.begin(),tail.end(),a[i],
                greater<int>()
            )-tail.begin();
        }

        // 不上升：第一个 < a[i] 的位置
        else
        {
            k=upper_bound(
                tail.begin(),tail.end(),a[i],
                greater<int>()
            )-tail.begin();
        }

        // 记录当前元素的前驱下标
        if(k>0)
            pre[i]=id[k-1];

        // 当前元素可以延长最长子序列
        if(k==(int)tail.size())
        {
            tail.push_back(a[i]);
            id.push_back(i);
        }

        // 更新对应长度的最优末尾元素
        else
        {
            tail[k]=a[i];
            id[k]=i;
        }
    }

    // 最长子序列的最后一个元素的下标
    int pos=id.back();

    vector<int> ans;

    // 根据前驱数组还原真实子序列
    while(pos!=-1)
    {
        ans.push_back(a[pos]);
        pos=pre[pos];
    }

    // 回溯得到的是逆序，需要反转
    reverse(ans.begin(),ans.end());

    return ans;
}


/*==================================================
    快捷调用接口

    所有函数均返回一个合法的最长子序列
    如果只需要长度，直接调用.size()即可

    例如：
    cout<<LIS(a).size();
==================================================*/


// 1. 最长严格递增子序列
// 相邻元素满足：前一个 < 后一个
vector<int> LIS(const vector<int>& a)
{
    return lis_fast(a,true,true);
}


// 2. 最长不下降子序列
// 相邻元素满足：前一个 <= 后一个
vector<int> LNDS(const vector<int>& a)
{
    return lis_fast(a,true,false);
}


// 3. 最长严格递减子序列
// 相邻元素满足：前一个 > 后一个
vector<int> LDS(const vector<int>& a)
{
    return lis_fast(a,false,true);
}


// 4. 最长不上升子序列
// 相邻元素满足：前一个 >= 后一个
vector<int> LNIS(const vector<int>& a)
{
    return lis_fast(a,false,false);
}


/*==================================================
    5. 最长单调子序列

    strict=true：
    最长严格递增与最长严格递减取较长者

    strict=false：
    最长不下降与最长不上升取较长者

    使用方法：
    longest_monotonic(a,true);
    longest_monotonic(a,false);

    时间复杂度：O(n log n)

    注意：
    整个子序列的单调方向必须一致，
    不允许先递增再递减或先递减再递增。
==================================================*/

vector<int> longest_monotonic(
    const vector<int>& a,bool strict=true)
{
    vector<int> x=lis_fast(a,true,strict);
    vector<int> y=lis_fast(a,false,strict);

    if(x.size()>=y.size())
        return x;

    return y;
}


/*==================================================
    辅助输出函数

    第一行输出子序列长度
    第二行输出具体子序列
==================================================*/

void print(const vector<int>& ans)
{
    cout<<ans.size()<<'\n';

    for(int i=0;i<(int)ans.size();i++)
    {
        if(i>0)
            cout<<' ';

        cout<<ans[i];
    }

    cout<<'\n';
}


// ==================== 使用示例 ====================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin>>n;

    vector<int> a(n);

    for(int i=0;i<n;i++)
        cin>>a[i];


    // =============================================
    // 用法一：只求长度
    // =============================================

    cout<<LIS(a).size()<<'\n';  // 严格递增

    cout<<LNDS(a).size()<<'\n'; // 不下降

    cout<<LDS(a).size()<<'\n';  // 严格递减

    cout<<LNIS(a).size()<<'\n'; // 不上升

    cout<<longest_monotonic(a,true).size()<<'\n';
    // 最长严格单调子序列

    cout<<longest_monotonic(a,false).size()<<'\n';
    // 最长非严格单调子序列


    // =============================================
    // 用法二：求长度并还原具体方案
    // =============================================

    print(LIS(a));   // 严格递增

    print(LNDS(a));  // 不下降

    print(LDS(a));   // 严格递减

    print(LNIS(a));  // 不上升

    print(longest_monotonic(a,true));
    // 最长严格单调子序列

    print(longest_monotonic(a,false));
    // 最长非严格单调子序列


    return 0;
}