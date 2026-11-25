#include <stdio.h>

#define MAXN 10000005   // n 最大 10^7
#define MAXV 100005     // ai 最大 10^5

int cnt[MAXV];          // 桶
long long  q1[MAXN], q2[MAXN]; // 两个队列
int n;

int main() {
    // 读入 n
    scanf("%d", &n);
    
    // 1. 桶排序（读入时直接计数）
    int max_val = 0;
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        cnt[x]++;
        if (x > max_val) max_val = x;
    }
    
    // 2. 还原有序数组到 Q1
    int head1 = 0, tail1 = -1;  // Q1 队头队尾
    int head2 = 0, tail2 = -1;  // Q2 队头队尾
    
    for (int i = 1; i <= max_val; i++) {
        while (cnt[i] > 0) {
            q1[++tail1] = i;
            cnt[i]--;
        }
    }
    
    // 3. 合并 n-1 次
    long long ans = 0;  // ?? 必须用 long long！
    
    for (int i = 0; i < n - 1; i++) {
        // 取第一个最小值
        long long a;
        if (head1 > tail1) {              // Q1 空
            a = q2[head2++];
        } else if (head2 > tail2) {       // Q2 空
            a = q1[head1++];
        } else {                          // 都不空，取较小的
            if (q1[head1] < q2[head2]) {
                a = q1[head1++];
            } else {
                a = q2[head2++];
            }
        }
        
        // 取第二个最小值
       long long b;
        if (head1 > tail1) {
            b = q2[head2++];
        } else if (head2 > tail2) {
            b = q1[head1++];
        } else {
            if (q1[head1] < q2[head2]) {
                b = q1[head1++];
            } else {
                b = q2[head2++];
            }
        }
        
        // 合并并累加代价
       long long sum = a + b;
        ans += sum;
        
        // 放入 Q2 队尾
        q2[++tail2] = sum;
    }
    
    // 4. 输出答案
    printf("%lld\n", ans);
    
    return 0;
}
//当数据量太大的时候，nlogn也不行了，我们采用桶数组和双队列优化，将每次的插入和取值简化到o（1）； 
