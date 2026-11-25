#include<stdio.h>

int n;
int num[200005];

// 计算跨越中点的最大和
int cross_max(int low, int mid, int high)
{
    int left_sum = -1000000000;
    int sum = 0;
    int i;
    for(i = mid; i >= low; i--)
    {
        sum = sum + num[i];
        if(sum > left_sum)
            left_sum = sum;
    }
    
    int right_sum = -1000000000;
    sum = 0;
    for(i = mid + 1; i <= high; i++)
    {
        sum = sum + num[i];
        if(sum > right_sum)
            right_sum = sum;
    }
    
    return left_sum + right_sum;
}

// 分治主函数
int fenzhi(int low, int high)
{
    if(low == high)
        return num[low];
                                                                                                                              
    int mid = (low + high) / 2;
    int left_max = fenzhi(low, mid);
    int right_max = fenzhi(mid + 1, high);
    int cross = cross_max(low, mid, high);
    
    // 返回三者最大值
    int max = left_max;
    if(right_max > max)
        max = right_max;
    if(cross > max)
        max = cross;
    
    return max;
}

int main()
{
    scanf("%d", &n);
    int i;
    for(i = 1; i <= n; i++)
    {
        scanf("%d", &num[i]);
    }
    
    int result = fenzhi(1, n);
    printf("%d\n", result);
    
    return 0;
}

