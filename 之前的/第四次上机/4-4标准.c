#include<stdio.h>
#define MAX_N 1000000
int range[MAX_N + 1];
int main(void)
{
int a, b, i, n;
while (scanf("%d%d", &a, &b) == 2)
{
if (b > range[a])
range[a] = b;
}
for (i = 1; i <= MAX_N; i++)
{
if (range[i] == 0)
continue;
printf("%d ", i);
for (n = range[i]; i <= n + 1; i++)//看区间内的点还会不会拓展结尾点
{
if (range[i] > n)
n = range[i];
}
i--;
printf("%d\n", n);
}
return 0;
}
//我们只关心初始点和结束点，可以用一个数组来记录每个初始点的结束点，用于拓展结尾。

//对于区间合并问题，暴力做法是每次输入一个区间就去更新所有被覆盖的点，这样时间复杂度是 O(n*m)，其中 n 是区间的数量，m 是区间的长度。
//而使用一个数组来记录每个点被覆盖的最远位置，我们只需要在输入时更新这个数组，之后再一次遍历这个数组来合并区间，这样时间复杂度就降到了 O(n + m)，其中 n 是区间的数量，m 是区间的长度。
//具体来说，我们维护一个数组 range，其中 range[i] 表示点 i 被覆盖的最远位置。当我们输入一个区间 [a, b] 时，我们更新 range[a] 的值为 max(range[a], b)。这样，在一次遍历 range 数组时，我们可以根据 range[i] 的值来判断当前点是否被覆盖，并且如果被覆盖了，我们可以继续向后检查 range[i] 的值来合并区间，直到遇到一个点没有被覆盖为止。这样就实现了区间的合并。