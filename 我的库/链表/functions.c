#include <stdio.h>
#include <math.h>
// 1.计算两个三维向量的夹角---引入math
double calcu_theta(double a[3], double b[3])
{
    double dotx, crossx, theta;
    double c[3];

    // 求a、b的叉乘，保存在c中
    c[0] = a[1] * b[2] - a[2] * b[1];
    c[1] = a[2] * b[0] - a[0] * b[2];
    c[2] = a[0] * b[1] - a[1] * b[0];
    // 求叉乘结果c的模长
    crossx = sqrt(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
    // 求a、b的点积
    dotx = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    // 求atan2夹角，结果为弧度，转换为角度
    theta = atan2(crossx, dotx) * 180.0 / (3.1415926538);

    return theta;
}
// 2.幂函数x的y次方
long long mifunction(int x, int y)
{
    long long power = 1;
    int i;
    for (i = 1; i <= y; i++)
        power *= x;
    return power;
}

// 3.最大公约数---求3个数的最大公约数只需ans = gcd(gcd(x,y), z);
int gcd(int a, int b)
{
    int r;
    if (b == 0)
        return a < 0 ? -a : a;
    while ((r = a % b) != 0)
    {
        a = b;
        b = r;
    }
    return b < 0 ? -b : b;
}
// 3.1加强版：求多个数
long long gcd(long long arr[], int n)
{
    if (n <= 0)
        return 0; // 处理空数组情况

    long long res = arr[0];

    for (int i = 1; i < n; i++)
    {
        long long a = res;
        long long b = arr[i];

        // 使用欧几里得算法
        while (b != 0)
        {
            long long temp = b;
            b = a % b;
            a = temp;
        }
        res = a;

        // 如果已经得到1，可以提前结束
        if (res == 1)
            break;
    }

    return res;
}
// 3.2加强版：多个数的最小公倍数
long long lcm(long long arr[], int n)
{
    if (n <= 0)
        return 1;

    long long res = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] == 0)
            return 0; // 如果包含0，lcm为0

        long long g = gcd_two(res, arr[i]);
        res = (res / g) * arr[i];

        // 如果结果已经是某个数的倍数，可以提前优化
        if (res % arr[i] != 0)
        {
            // 理论上不会发生，因为lcm一定是每个数的倍数
        }
    }

    return res;
}
// 3.3 超大公约数：求a的b次方和c的d次方的公约数  请使用gcd4函数，小心变量冲突
// 解释见ppt
typedef long long ll;
const ll p = 998244353;
int qpow(int a, long long b, int p)
{
    int ans = 1;
    int base = a;
    while (b > 0)
    {
        if (b & 1)
        {
            ans = ans * (long long)base % p;
        }
        base = (long long)base * base % p;
        b >>= 1;
    }
    return ans;
}
ll gcd2(ll a, ll b)
{
    if (b == 0)
        return a;
    else
        return gcd2(b, a % b);
}
ll gcd4(ll a, ll b, ll c, ll d)
{
    if (b > d)
        return gcd4(c, d, a, b);
    ll g = gcd2(a, c);
    if (g == 1)
        return 1;
    // now, b<=d.
    if (b == 0)
        return 1;
    return qpow(g % p, b, p) * gcd4(a / g, b, g, d - b) % p;
}
// 4.使用马青公式计算Π---精确到需要的精度
// 使用马青公式计算π
double maqingpai(double epps)
{
    double s1 = 0, s2 = 0; // arctan(1/5)和arctan(1/239)的级数和
    double term1, term2;
    int i = 0;

    // 计算arctan(1/5)
    double x1 = 1.0 / 5.0;
    double x1_pow = x1;        // x1^1
    double eps1 = epps / 32.0; // 精度要求

    do
    {
        int k = 2 * i + 1;
        term1 = x1_pow / k;

        if (i % 2 == 1) // 奇数项为负
            s1 -= term1;
        else
            s1 += term1;

        // 更新x1_pow为x1^(k+2)
        x1_pow *= x1 * x1;
        i++;
    } while (term1 > eps1 || i == 1); // 至少计算一项

    // 计算arctan(1/239)
    i = 0;
    double x2 = 1.0 / 239.0;
    double x2_pow = x2;       // x2^1
    double eps2 = epps / 8.0; // 精度要求

    do
    {
        int k = 2 * i + 1;
        term2 = x2_pow / k;

        if (i % 2 == 1) // 奇数项为负
            s2 -= term2;
        else
            s2 += term2;

        // 更新x2_pow为x2^(k+2)
        x2_pow *= x2 * x2;
        i++;
    } while (term2 > eps2 || i == 1); // 至少计算一项

    // 马青公式
    return 16.0 * s1 - 4.0 * s2;
}
// 4.1 使用莱布尼茨公式计算π（n是使用多少项数）
#include <stdio.h>
int main()
{
    double pi = 0.0;
    int down = 1, i = 0, si = 1, n;
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        pi += (double)(si) / down;
        si = -si;
        down += 2;
    }
    printf("%.9lf", pi * 4);
    return 0;
}
// 5.判断质数---如果是，返回真
int iszhishu(int n)
{
    int i, step;

    // 处理边界情况：小于2的数都不是质数
    if (n < 2)
        return 0;

    // 单独处理前几个质数
    if (n == 2 || n == 3 || n == 5 || n == 7)
        return 1;

    // 如果能被前几个质数整除，则是合数
    if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n % 7 == 0)
        return 0;

    // 优化：检查到sqrt(n)即可，使用6k±1法进行优化
    // 从11开始检查（7之后的下一个质数），步长在4和2之间交替
    // 这样检查的数字形式为：11, 13, 17, 19, 23, 25...（跳过3的倍数）
    step = 4;
    for (i = 11; i * i <= n; i += step)
    {
        if (n % i == 0)
            return 0;
        // 步长在4和2之间切换：4,2,4,2...
        step = 6 - step; // 6-4=2, 6-2=4
    }

    return 1;
}
// 高效一些如下：
//  5.1制造质数表（先设好数组和他的大小）
void init_primes(int primes[], int Q)
{
    int count = 3, num, step;
    primes[0] = 2;

    primes[1] = 3;
    primes[2] = 5; // 头3个质数
    num = 7;
    step = 2; // 初始为2
    while (count < Q)
    {
        step = 6 - step; // 构造 4-2-4-2-...序列，减少遍历
        if (isPrime(primes, num))
            primes[count++] = num;
        num += step; // 下一个可能的质数
    }
}
// 5.2已有质数表，找一个数是不是质数
int isPrime(int primes[], int n)
{
    int i;
    for (i = 0; primes[i] * primes[i] <= n; i++)
    {
        if (n % primes[i] == 0)
            return 0;
    }
    return 1;
}
// 5.3已有质数表，找一个数是不是质数(二分查找实现)
// #include <stdlib.h>  ,再bsearch(&n（n是待查元素）, primes（造好的表）, N（表大小）, sizeof(int), comp_int)
// 没找到，返回NULL
int comp_int(const void *p1, const void *p2)
{
    int *e1 = (int *)p1;
    int *e2 = (int *)p2;
    if (*e1 > *e2)
        return 1;
    else if (*e1 < *e2)
        return -1;
    else
        return 0;
}

// 6.使用蔡乐公式计算日期对应的星期---0是周天
#include <stdio.h>
#include <stdbool.h>

// 判断是否为闰年
bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// 验证日期合法性
bool isValidDate(int year, int month, int day)
{
    if (year < 1 || month < 1 || month > 12 || day < 1)
        return false;

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // 闰年2月有29天
    if (month == 2 && isLeapYear(year))
    {
        return day <= 29;
    }

    return day <= daysInMonth[month - 1];
}

// 修正的蔡勒公式
int ZellerWeekday(int year, int month, int day)
{
    if (!isValidDate(year, month, day))
    {
        return -1; // 无效日期
    }

    // 蔡勒公式的月份调整：1月=13, 2月=14, 但年份要减1
    int m = month;
    int y = year;

    if (m < 3)
    {
        m += 12;
        y -= 1;
    }

    int century = y / 100;
    int yearOfCentury = y % 100;

    // 蔡勒公式
    int h = (day + (13 * (m + 1)) / 5 + yearOfCentury + yearOfCentury / 4 + century / 4 - 2 * century) % 7;

    // 调整结果为0=周六,1=周日,...,6=周五
    if (h < 0)
    {
        h += 7;
    }

    // 转换为0=周日,1=周一,...,6=周六
    return (h + 6) % 7;
}

// 7.计算某年某月的天数
int daysofmonth(int year, int month)
{
    int days = 0;
    switch (month)
    {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        days = 31;
        break;
    case 4:
    case 6:
    case 9:
    case 11:
        days = 30;
        break;
    case 2:
        days = (((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0)) ? 29 : 28;
        break;
    }
    return days;
}
// 7.1求 y 年 m 月 d 日是这一年的第几天。
#include <stdio.h>
#include <stdbool.h>

// 判断是否为闰年
bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// 验证日期合法性
bool isValidDate(int year, int month, int day)
{
    if (year < 1 || month < 1 || month > 12 || day < 1)
        return false;

    // 每月的天数
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // 闰年2月有29天
    if (month == 2 && isLeapYear(year))
    {
        return day <= 29;
    }

    return day <= daysInMonth[month - 1];
}

// 计算一年中的第几天
int cntdays(int year, int month, int day)
{
    // 验证日期合法性
    if (!isValidDate(year, month, day))
    {
        return -1; // 返回-1表示无效日期
    }

    // 每月的天数（非闰年）
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // 如果是闰年，2月有29天
    if (isLeapYear(year))
    {
        daysInMonth[1] = 29;
    }

    int dayOfYear = 0;

    // 累加之前月份的天数
    for (int i = 0; i < month - 1; i++)
    {
        dayOfYear += daysInMonth[i];
    }

    // 加上当前月份的天数
    dayOfYear += day;

    return dayOfYear;
}
// 8.解二次方程ax2+bx+c=0，

// 需要#include <math.h> #define eps 1e-9，并自己调printf,改void
void solveercifangcheng(double a, double b, double c)
{
    double delta, m1, m2;
    scanf("%lf%lf%lf", &a, &b, &c);
    if (fabs(a - 0) <= eps)
    {
        if (fabs(b - 0) <= eps && fabs(c - 0) <= eps)
        {
            printf("无数解");
        }
        else if (fabs(b - 0) <= eps && fabs(c - 0) > eps)
        {
            printf("No Root");
        }
        else if (fabs(b - 0) > eps)
        {
            printf("Just one root: %.2lf", -c / b);
        }
    }
    else if (fabs(a - 0) > eps)
    {
        delta = b * b - 4 * a * c;
        if (fabs(delta - 0) <= eps)
        {
            printf("The same two roots: %.2lf", -b / (2 * a));
        }
        else if (delta > 0)
        {
            m1 = (-b + sqrt(delta)) / (2 * a);
            m2 = (-b - sqrt(delta)) / (2 * a);
            if (m1 > m2)
            {
                printf("%.2lf %.2lf", m1, m2);
            }
            if (m2 > m1)
            {
                printf("%.2lf %.2lf", m2, m1);
            }
        }

        else
        {
            printf("No Root");
        }
    }
}
// 9.斐波那契数列的第n项
long long int feibo(int n)
{
    long long fibo[150];
    int i;

    fibo[0] = 1ll; // long long类型
    fibo[1] = 1ll; // long long类型
    for (i = 2; i < n; i++)
    {
        fibo[i] = fibo[i - 1] + fibo[i - 2];
    }

    return fibo[n - 1];
}
// 10.递归---最大公约数
int gcd(int a, int b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}
// 11.递归---组合数
int combnum(int m, int n)
{
    if (m < n)
        return 0;
    if (n == 1)
        return m;
    if (n == m || n == 0)
        return 1;
    return comb_num(m - 1, n) + comb_num(m - 1, n - 1);
}
// 11.1 非递归
unsigned int comb(int n, int k)
{
    // 处理边界情况
    if (k < 0 || k > n)
        return 0;
    if (k == 0 || k == n)
        return 1;

    // 使用对称性减少计算量：C(n, k) = C(n, n-k)
    if (k > n - k)
        k = n - k;

    // 使用迭代方法计算组合数，避免阶乘溢出
    unsigned int result = 1;
    for (int i = 1; i <= k; i++)
    {
        // 逐步计算：result = result * (n - k + i) / i
        // 这样可以保证每一步都是整数除法
        result = result * (n - k + i) / i;
    }

    return result;
}
// 12.递归---斐波那契数列
long long feibo(int n)
{
    if (n == 1 || n == 2) // 出口条件
        return 1LL;
    else // 递归调用
        return fibo(n - 1) + fibo(n - 2);
}
// 13.直接交换数字
void swap()
{
    int temp;
    temp = a;
    a = b;
    b = temp;
}
// 14.阶乘
int fac(int a)
{
    int m = 1, j;
    for (j = 1; j <= a; j++)
        m = m * j;
    return m;
}
// 15.递归---阶乘
long long fac(int n)
{
    if (n < 1) // 出口条件
        return 1LL;
    else // 递归调用
        return n * fac(n - 1);
}
// 16.a的b次方mod p
int qpow(int a, long long b, int p)
{
    int ans = 1;
    int base = a;
    while (b > 0)
    {
        if (b & 1)
        {
            ans = ans * (long long)base % p;
        }
        base = (long long)base * base % p;
        b >>= 1;
    }
    return ans;
}
// 29.快速幂算法，用于计算 base 的 power 次方对 mod 取模的结果，即 (base^power) % mod。
long long fastPower(long long base, long long power, long long mod)
{
    long long result = 1;
    while (power > 0)
    {
        if (power & 1)
        {
            result = result * base % mod;
        }
        power >>= 1;
        base = (base * base) % mod;
    }
    return result;
}
// 17.冒泡排序升序（对整数）时间复杂度 O(n^2)
void upsort(int a[], int n)
{
    int i, j, hold, flag;
    for (i = 0; i < n - 1; i++)
    {
        flag = 0; // 默认没有元素交换
        for (j = 0; j < n - 1 - i; j++)
        {
            if (a[j] > a[j + 1])
            {
                hold = a[j];
                a[j] = a[j + 1];
                a[j + 1] = hold;
                flag = 1; // 发生交换
            }
        }
        if (flag == 0)
            break;
    }
}
// 17.1（对实数）
void upsort(double a[], int n)
{
    int i, j, flag;
    double hold; // 临时变量改为 double 类型
    for (i = 0; i < n - 1; i++)
    {
        flag = 0;
        for (j = 0; j < n - 1 - i; j++)
        {
            if (a[j] > a[j + 1])
            { // 现在正确比较 double 值
                hold = a[j];
                a[j] = a[j + 1];
                a[j + 1] = hold;
                flag = 1;
            }
        }
        if (flag == 0)
            break;
    }
}
// 17.2 (对一些字符串)（string.h,而且550要改为题目中最大的数）
// 注意：如果原字符串有编号，那么把编号按原字符串一一录入新的数组sa，然后同步交换即可（注释的代码）
void upsort(char a[][550], int n)
{
    int i, j, flag;
    char hold[550]; // 临时变量改为 double 类型
    for (i = 0; i < n - 1; i++)
    {
        flag = 0;
        for (j = 0; j < n - 1 - i; j++)
        {
            if (strcmp(a[j], a[j + 1]) > 0)
            { // 现在正确比较 double 值
                // int t = sa[j];
                // sa[j] = sa[j + 1];
                // sa[j + 1] = t;
                strcpy(hold, a[j]);
                strcpy(a[j], a[j + 1]);
                strcpy(a[j + 1], hold);
                flag = 1;
            }
        }
        if (flag == 0)
            break;
    }
}
// 18.递归---对升序数组二分查找,返回对象索引之一,注意，low和high是索引，以下函数若没找到返回-1
int find(int b[], int key, int low, int high)
{
    int mid;
    if (low > high) // 递归出口，没有可查找的元素
        return -1;
    mid = (low + high) / 2; // 中间位置
    if (key == b[mid])      // 找到了，退出
        return mid;
    else if (key > b[mid]) // 递归查后半部分
        return find(b, key, mid + 1, high);
    else // 递归查前半部分
        return find(b, key, low, mid - 1);
}
// 19.对升序数组二分查找,返回对象索引之一
int find(int b[], int key, int low, int high)
{
    int mid;
    while (low <= high)
    {                           // 还有要查找的元素
        mid = (low + high) / 2; // 中间位置
        if (key == b[mid])      // 找到了，退出
            return mid;
        else if (key < b[mid]) // 前半部分查找
            high = mid - 1;
        else // 后半部分查找
            low = mid + 1;
    }
    return -1; // 没找到
}
// 19.1二分查找最早出现的key的索引,low,high值查找的索引范围，原数组要升序
int bin_find_first(int b[], int key, int low, int high)
{
    int mid, pos = -1;
    while (low <= high)
    {

        mid = (low + high) / 2;
        if (key <= b[mid])
        {
            high = mid - 1;
            if (key == b[mid])
            {
                pos = mid; // 记下查找位置
                // return pos; //如果找到任意一个均可，这里返回pos
            }
        }
        else
        {
            low = mid + 1;
        }
    }
    return pos;
}
// 19.2 二分查找最后一个出现的数
int bin_find_last(int b[], int key, int low, int high)
{
    int mid, pos = -1;
    while (low <= high)
    {

        mid = (low + high) / 2;
        if (key < b[mid])
        {
            high = mid - 1;
        }
        else // key >= b[mid] 的情况
        {
            low = mid + 1;
        }
        if (key == b[mid])
        {
            pos = mid; // 记下查找位置
            // return pos; //如果找到任意一个均可，这里返回pos
        }
    }
    return pos;
}
// 20.字符串反转
void turn(char s[])
{
    int high = 0, low = 0;
    char temp;
    while (s[high] != '\0') // 计算字符串长度
        high++;
    // 将字符串前后字符互相交换
    // hi从最后一个有效字符开始，low从第一个有效字符开始
    for (high--; high > low; low++, high--)
    {
        temp = s[low];
        s[low] = s[high];
        s[high] = temp;
    }
}
// 20.1指针实现
void rev(char *first, char *last)
{
    int tmp;
    // 比较指针的值
    while (first < last)
    { // 交换字符
        tmp = *last;
        *last = *first;
        *first = tmp;
        first++; // 从前往后
        last--;  // 从后往前
    }
}
// 21.存储空间换算(输入：xxxB)
void calcu(long long size)
{
    long long g = 0, m = 0, k = 0, b = 0;
    int first = 1;

    if (size >= 1073741824)
    {
        g = size / 1073741824;
        size %= 1073741824;
        printf("%lldGB", g);
        first = 0;
    }
    if (size >= 1048576)
    {
        m = size / 1048576;
        size %= 1048576;
        if (!first)
            printf(" ");
        printf("%lldMB", m);
        first = 0;
    }
    if (size >= 1024)
    {
        k = size / 1024;
        size %= 1024;
        if (!first)
            printf(" ");
        printf("%lldKB", k);
        first = 0;
    }
    if (size > 0 || first)
    {
        if (!first)
            printf(" ");
        printf("%lldB", size);
    }
    printf("\n");
}
// 22.臭皮匠排序函数（对一些极端数据有问题）
// 要修改原始数组的值，必须使用指针传递：
// C语言中，函数参数默认采用值传递（pass by value）方式。这意味着：
// 当调用函数时，实参的值会被复制一份给形参
// 函数内部操作的是形参的副本，而不是原始变量
// 函数返回后，形参被销毁，对形参的修改不会影响实参

int compare(long long a, long long b)
{
    return a > b ? 1 : a < b ? -1
                             : 0;
}
void swap(long long int *a, long long int *b)
{
    long long change;
    change = *a;
    *a = *b;
    *b = change;
}
void stoogeSort(long long array[], int arraySize)
{
    if (compare(array[0], array[arraySize - 1]) > 0)
    {
        swap(&array[0], &array[arraySize - 1]); // TODO
    }
    if (arraySize >= 3)
    {
        int third = arraySize / 3;
        stoogeSort(array, arraySize - third);
        stoogeSort(array + third, arraySize - third);
        stoogeSort(array, arraySize - third);
    }
}
// 23.输出数组所有可能的全排列（不包含自己）(注意，初始数组必须是升序的，才能遍历所有情况)
int change(int arr[], int n)
{
    // 步骤1：从右向左找到第一个升序对 (i, i+1)
    int i = n - 2;
    while (i >= 0 && arr[i] >= arr[i + 1])
    {
        i--;
    }

    // 如果是完全降序排列（最后一个排列），返回0
    if (i < 0)
    {
        return 0;
    }

    // 步骤2：从右向左找到第一个大于arr[i]的数
    int j = n - 1;
    while (arr[j] <= arr[i])
    {
        j--;
    }

    // 步骤3：交换arr[i]和arr[j]
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;

    // 步骤4：反转i+1到末尾的部分
    int left = i + 1;
    int right = n - 1;
    while (left < right)
    {
        temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++;
        right--;
    }

    return 1;
}
// 使用方法：while(这个函数),但是do-while可以包含自己
//{括号里面，这个数组已经被改成了其他样子}
// 23.1已经有一个int数组nums,大小是k，元素已初始化为0，这个函数输入起始数strat,终止数end,要求在while循环中使用这个函数时（格式为while (anychanges))在while循环中，nums数组中存储的数据是从小到大排列的start到end（包括二者本身）范围中选出的k个整数的全部情况，保证不重不漏，while循环在遍历完最后一种情况后自行退出。
#include <stdio.h>
#include <stdbool.h>
// 用到的时候记得动态申请空间
/**
 * 生成下一个组合
 * @param arr 存储当前组合的数组（大小为k）
 * @param start 起始数字
 * @param end 终止数字
 * @param k 组合大小
 * @return 如果成功生成下一个组合返回1，否则返回0
 */
int anychanges(int *arr, int strat, int end, int k)
{
    // 静态变量标记首次调用，用于初始化第一个组合
    static int first_call = 1;

    // ********** 第一步：参数合法性校验 **********
    // 无合法组合的情况：k<=0 / 起始>结束 / 起始+k-1超过结束（选不出k个递增数）
    if (k <= 0 || strat > end || (strat + k - 1) > end)
    {
        first_call = 1; // 重置状态，便于下次调用
        return 0;
    }

    // ********** 第二步：首次调用 - 初始化第一个组合 **********
    if (first_call)
    {
        first_call = 0;
        // 初始化数组为 [strat, strat+1, ..., strat+k-1]
        for (int i = 0; i < k; i++)
        {
            arr[i] = strat + i;
        }
        return 1; // 返回1表示生成第一个组合
    }

    // ********** 第三步：非首次调用 - 生成下一个组合 **********
    int i;
    // 从后往前找第一个可递增的位置（核心逻辑）
    for (i = k - 1; i >= 0; i--)
    {
        // 当前位置i的最大允许值 = end - (k-1 -i)（保证后续能凑够k-i个递增数）
        int max_val = end - (k - 1 - i);
        if (arr[i] < max_val)
        {
            break; // 找到可递增的位置，退出循环
        }
    }

    // 未找到可递增位置 → 所有组合生成完毕
    if (i < 0)
    {
        first_call = 1; // 重置状态，便于下次重新调用
        return 0;
    }

    // 递增当前位置的值
    arr[i] += 1;
    // 填充后续位置为连续递增的值（保证从小到大）
    for (int j = i + 1; j < k; j++)
    {
        arr[j] = arr[j - 1] + 1;
    }

    return 1; // 返回1表示生成新组合
}

// 24. 通用冒泡排序安装包
void swap_elem(void *e1, void *e2, int elemSize)
{
    char *p1 = (char *)e1;
    char *p2 = (char *)e2;

    for (int i = 0; i < elemSize; ++i)
    {
        char tmp = p1[i];
        p1[i] = p2[i];
        p2[i] = tmp;
    }
}

// 这里需要修正比较函数类型(记得在less,greater函数里面，把所有int改为实际的类型)
int less(const void *e1, const void *e2)
{
    int a = *(const int *)e1;
    int b = *(const int *)e2;
    return a < b;
}

int greater(const void *e1, const void *e2)
{
    int a = *(const int *)e1;
    int b = *(const int *)e2;
    return a > b;
}

// 修正通用冒泡排序
void g_bub_sort(void *array, int len, int elemSize,
                int (*cmp)(const void *, const void *)) // 真正起作用的部分，使用格式：g_bub_sort(数组名,数组元素个数,sizeof(每个元素的类型),greater/less(代表大数/小数在前));
{
    char *base = (char *)array; // 转换为char*以便进行字节级操作

    for (int i = 0; i < len - 1; i++)
    {
        for (int j = 0; j < len - 1 - i; j++)
        {
            char *elem1 = base + j * elemSize;
            char *elem2 = base + (j + 1) * elemSize;

            // 注意：这里比较顺序可能需要调整
            // 通常我们比较相邻元素，如果顺序不对就交换
            if (cmp(elem2, elem1) > 0) // 如果后面的元素应该排在前面
            {
                swap_elem(elem1, elem2, elemSize);
            }
        }
    }
}
// 25.快速排序安装包（对实数,可以是二维数组）使用方法：#include <stdlib.h> ，再qsort(a（数组名）, n（实际元素个数）, sizeof(double), rise或fall_double（如果是二维数组，使用下面的cmp）);
int rise_double(const void *p1, const void *p2) // 规律：要求的排序方向下面总是1，相等总为0（这里继续向下延申第二个维度），反向则为-1；
{                                               // 例如，升序则>号下面为1
    double *d1 = (double *)p1;                  // 转换为目标类型
    double *d2 = (double *)p2;                  // 转换为目标类型，若要改为其他类型，把所有double全换掉即可
    if (*d1 < *d2)
        return -1; // 根据大小返回值
    else if (*d1 > *d2)
        return 1;
    else
        return 0;
}
int fall_double(const void *p1, const void *p2)
{
    if (*(double *)p1 > *(double *)p2)
        return -1;
    if (*(double *)p1 < *(double *)p2)
        return 1;
    if (*(double *)p1 == *(double *)p2)
        return 0;
}
int compare(const void *a, const void *b)
{                                        // 对一些字符串排序
    return strcmp((char *)a, (char *)b); // 若为降序，strcmp前加负号
}
// 先根据二维数组第一个方框从小到大排序，如果二维数组第一个方框相同，则按照二维数组第二个方框从大到小排序
int cmp(const void *d1, const void *d2)
{
    double *pt1, *pt2;
    pt1 = (double *)d1; // 记得转换成目标类型
    pt2 = (double *)d2; // 记得转换成目标类型
    if (pt1[0] < pt2[0])
        return -1; // 0号位置为x坐标，升序
    else if (pt1[0] > pt2[0])
        return 1;
    else
    { // x坐标相等，则比较y坐标，降序
        if (pt1[1] < pt2[1])
            return 1;
        else if (pt1[1] > pt2[1])
            return -1;
        else
            return 0;
    }
}
// 26.大小端转换 如十六进制0x12345678转换为0x78563412
unsigned int rev(unsigned int v)
{
    unsigned int rv;
    unsigned int c[4];
    c[0] = (v >> 24) & 0xFF;
    c[1] = (v >> 16) & 0xFF;
    c[1] <<= 8;
    c[2] = (v >> 8) & 0xFF;
    c[2] <<= 16;
    c[3] = v & 0xFF;
    c[3] <<= 24;

    rv = c[0] | c[1] | c[2] | c[3];
    return rv;
}
// 27.补码逆置 如十六进制0x12345678转换为0x87654321
unsigned int inv(unsigned int v)
{
    unsigned int rv = 0;
    int i;
    for (i = 0; i < 16; ++i)
    {
        rv |= (v & (1 << i)) << (31 - 2 * i);
        rv |= (v & (1 << (31 - i))) >> (31 - 2 * i);
    }
    return rv;
}
// 28.计算>=d的第一个能够表示为合法日期的8位数
int nextDate(int d)
{
    int year = YEAR(d), month = MONTH(d), day = DAY(d);
    if (month == 0)
    {
        return LONGDAY(year, 1, 1);
    }
    else if (month > 12)
    {
        return LONGDAY(year + 1, 1, 1);
    }
    else
    {
        if (day == 0)
            return LONGDAY(year, month, 1);
        else if (day <= getDaysOfMonth(year, month))
            return LONGDAY(year, month, day);
        else
        {
            return (month < 12) ? LONGDAY(year, month + 1, 1) : LONGDAY(year + 1, 1, 1);
        }
    }
}

// 30.交换大家族
void swap(char *a, char *b)
{
    char tmp = *a;
    *a = *b;
    *b = tmp;
}

void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void swap(double *a, double *b)
{
    double tmp = *a;
    *a = *b;
    *b = tmp;
}

void swap(float *a, float *b)
{
    float tmp = *a;
    *a = *b;
    *b = tmp;
}

#define MaxLen 10005
// 交换两个存储字符串的数组a[MaxLen]和b[MaxLen]中的内容：swap(a, b);
void swap(char a[], char b[])
{
    char t[MaxLen];
    strcpy(t, a);
    strcpy(a, b);
    strcpy(b, t);
}

// 交换char*指针p和指针q指向的字符串：swap(&p, &q);
// 不能直接对字符数组操作！！！必须对指针赋值字符数组才行！
// 比如char a[] = "abcd", b[] = "dddd"; char *p = a, *q = b; swap(&p, &q);才可以！！！
void swap(char **a, char **b)
{
    char *tmp = *a;
    *a = *b;
    *b = tmp;
}
// 31.求无符号整数前导0的个数
int con(unsigned int a)
{

    int i, n;

    n = 32;
    while (a > 0)
    {
        a >>= 1;
        n--;
    }

    return n;
}

// 29.单个十六进制转十进制
int hextoint(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    else if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    else if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    return 0;
}
// 32.正整数转为2进制存入大小为68的bin全局数组
int bin[68];
void tento2(unsigned long long int num)
{
    // 将数组重新初始化为0
    for (int i = 0; i < 68; i++)
    {
        bin[i] = 0;
    }

    // 处理特殊情况：输入为0
    if (num == 0)
    {
        return; // 数组已经全0，直接返回
    }

    int index = 67; // 从数组末尾开始填充（最低位）

    // 将十进制数转换为二进制
    while (num > 0 && index >= 0)
    {
        bin[index] = num % 2; // 取余数得到二进制位
        num = num / 2;        // 整除2
        index--;              // 移动到前一个位置
    }
}
// 考虑负数
void tento2(long long int num)
{
    // 将全局数组bin的所有元素初始化为0
    for (int i = 0; i < 68; i++)
    {
        bin[i] = 0;
    }

    // 处理负数：使用补码表示
    unsigned long long int n;
    if (num < 0)
    {
        n = (unsigned long long int)(-num);
        // 取反后加1得到补码
        n = ~n + 1;
    }
    else
    {
        n = (unsigned long long int)num;
    }

    // 从最低位开始填充二进制位
    for (int i = 67; i >= 0; i--)
    {
        bin[i] = n & 1; // 取最低位
        n >>= 1;        // 右移一位
    }
}
// 33.正整数转为16进制存入大小为68的hex全局数组
void tento16(unsigned long long int num)
{
    // 定义十六进制字符表
    const char hex_chars[] = "0123456789ABCDEF";

    // 先将整个数组初始化为'0'
    for (int i = 0; i < 68; i++)
    {
        hex[i] = '0';
    }

    int index = 67; // 从数组末尾开始填充（最低位）

    // 处理特殊情况：如果输入为0，数组已经全是'0'，直接返回
    if (num == 0)
    {
        return;
    }

    // 将数字转换为十六进制，从低位到高位
    while (num > 0 && index >= 0)
    {
        // 取最低4位（一个十六进制位）
        int digit = num & 0xF;
        hex[index] = hex_chars[digit];

        // 右移4位，处理下一个十六进制位
        num >>= 4;
        index--;
    }

    // 剩余位置已经初始化为'0'，无需额外处理
}
// 考虑负数
void tento16(long long int n)
{
    unsigned long long num = (unsigned long long)n; // 处理负数补码

    // 从数组末尾开始填充（索引67是最低位）
    int index = 67;

    // 处理64位数据，每次处理4位（1个十六进制字符）
    for (int i = 0; i < 16; i++)
    {
        int digit = num & 0xF; // 取最低4位

        // 转换为十六进制字符
        if (digit < 10)
        {
            hex[index] = '0' + digit;
        }
        else
        {
            hex[index] = 'A' + (digit - 10);
        }

        num >>= 4; // 右移4位处理下一个十六进制位
        index--;

        // 如果已经处理完所有有效位但还没到16次，继续用0填充
        if (num == 0 && i < 15)
        {
            for (int j = i + 1; j < 16; j++)
            {
                hex[index] = '0';
                index--;
            }
            break;
        }
    }

    // 如果前面还有剩余位置，补零（高位补零）
    while (index >= 0)
    {
        hex[index] = '0';
        index--;
    }
}
// 34.智能数组：插入新元素但仍然保持升序。数组名是black,counter是已有元素个数
void insert(int x, int counter)
{
    int left = 0;
    int right = counter - 1;
    int pos = counter; // 默认插入末尾

    // 二分查找插入位置
    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        if (black[mid] == x)
        {
            pos = mid;
            break;
        }
        else if (black[mid] < x)
        {
            left = mid + 1;
        }
        else
        {
            pos = mid;
            right = mid - 1;
        }
    }

    // 将pos位置及之后的元素向后移动一位
    for (int i = counter; i > pos; i--)
    {
        black[i] = black[i - 1];
    }

    // 插入新元素
    black[pos] = x;
    counter++;
}
// 35.找第n个含有数字“i”的数
char *intToString(int i)
{
    // 计算数字的位数
    int temp = i, digits = 0;
    while (temp > 0)
    {
        digits++;
        temp /= 10;
    }

    char *str = (char *)malloc(digits + 1);
    sprintf(str, "%d", i);
    return str;
}
long long int findinclude(int n, int i)
{
    if (n <= 0)
        return -1;

    char *digitStr = intToString(i);
    int digitLen = strlen(digitStr);

    long long count = 0;
    long long num = 1;

    // 优化：跳过明显不包含目标序列的数字范围
    while (count < n)
    {
        char numStr[21];
        sprintf(numStr, "%lld", num);

        if (strstr(numStr, digitStr) != NULL)
        {
            count++;
            if (count == n)
            {
                free(digitStr);
                return num;
            }

            // 如果找到了一个包含目标序列的数字，可以尝试跳过一些数字
            // 例如：如果找到127，且目标序列是"7"，可以尝试跳到130
            num++;
        }
        else
        {
            // 简单的跳跃优化：检查当前数字是否可以跳过更多
            int len = strlen(numStr);
            int found = 0;

            // 尝试找到下一个可能包含目标序列的位置
            for (int j = 0; j <= len - digitLen; j++)
            {
                // 跳过当前不匹配的位置
                int canSkip = 1;
                for (int k = 0; k < digitLen; k++)
                {
                    if (numStr[j + k] != digitStr[k])
                    {
                        canSkip = 0;
                        break;
                    }
                }

                if (canSkip)
                {
                    // 计算可以跳过的数字个数
                    long long skip = 1;
                    for (int k = j + digitLen; k < len; k++)
                    {
                        skip *= 10;
                    }
                    num += skip - 1; // -1 因为后面会num++
                    found = 1;
                    break;
                }
            }

            if (!found)
            {
                num++;
            }
        }
    }

    free(digitStr);
    return num;
}
// 35.1 找第n个不含数字p的数
//  预计算9的幂
unsigned long long pow9[20];

// 映射表：最高位映射和普通位映射
int high_map[9]; // 最高位映射，8个数字
int low_map[9];  // 普通位映射，9个数字

// 构建映射表
void build_map(int p)
{
    int hi_idx = 0, lo_idx = 0;

    // 构建普通位映射（0-9中除去p）
    for (int i = 0; i <= 9; i++)
    {
        if (i != p)
        {
            low_map[lo_idx++] = i;
        }
    }

    // 构建最高位映射（1-9中除去p）
    for (int i = 1; i <= 9; i++)
    {
        if (i != p)
        {
            high_map[hi_idx++] = i;
        }
    }
}

long long int find(long long int n, int p)
{
    // 处理p不在0-9范围内的特殊情况
    if (p < 0 || p > 9)
        return n;

    // 预处理9的幂
    pow9[0] = 1;
    for (int i = 1; i < 20; i++)
    {
        pow9[i] = pow9[i - 1] * 9;
    }

    // 构建映射表
    build_map(p);

    // 特殊情况处理
    if (n <= 0)
        return 0;

    // 对于p=0的特殊处理
    if (p == 0)
    {
        // 当p=0时，最高位有9种选择（1-9），其他位有9种选择（1-9，但实际应该是0-9去掉0）
        // 重新构建映射表
        int p0_high[9]; // 最高位映射，9个数字（1-9）
        int p0_low[9];  // 普通位映射，9个数字（0-9去掉0）

        for (int i = 0; i < 9; i++)
        {
            p0_high[i] = i + 1; // 1-9
        }
        p0_low[0] = 1;
        p0_low[1] = 2;
        p0_low[2] = 3;
        p0_low[3] = 4;
        p0_low[4] = 5;
        p0_low[5] = 6;
        p0_low[6] = 7;
        p0_low[7] = 8;
        p0_low[8] = 9;

        if (n <= 9)
        {
            return p0_high[n - 1];
        }

        // 计算位数L
        int L = 1;
        unsigned long long total = 9; // 1位数的数量
        while (total < n)
        {
            L++;
            total += 9 * pow9[L - 1];
        }

        // 计算前L-1位数的总数
        unsigned long long prev_total = 0;
        for (int i = 1; i < L; i++)
        {
            prev_total += 9 * pow9[i - 1];
        }

        // 在第L位数中的第k个
        unsigned long long k = n - prev_total;
        unsigned long long idx = k - 1;

        // 计算最高位的权重
        unsigned long long weight = pow9[L - 1];

        // 确定最高位
        int first_digit = p0_high[idx / weight];
        unsigned long long ans = first_digit;
        idx %= weight;

        // 确定其余位
        for (int i = 1; i < L; i++)
        {
            weight /= 9;
            int digit = p0_low[idx / weight];
            ans = ans * 10 + digit;
            idx %= weight;
        }

        return ans;
    }
    else
    {
        // p != 0的情况
        if (n <= 8)
        {
            return high_map[n - 1];
        }

        // 计算位数L
        int L = 1;
        unsigned long long total = 8; // 1位数的数量
        while (total < n)
        {
            L++;
            total += 8 * pow9[L - 1];
        }

        // 计算前L-1位数的总数
        unsigned long long prev_total = 0;
        for (int i = 1; i < L; i++)
        {
            prev_total += 8 * pow9[i - 1];
        }

        // 在第L位数中的第k个
        unsigned long long k = n - prev_total;
        unsigned long long idx = k - 1;

        // 计算最高位的权重
        unsigned long long weight = pow9[L - 1];

        // 确定最高位
        int first_digit = high_map[idx / weight];
        unsigned long long ans = first_digit;
        idx %= weight;

        // 确定其余位
        for (int i = 1; i < L; i++)
        {
            weight /= 9;
            int digit = low_map[idx / weight];
            ans = ans * 10 + digit;
            idx %= weight;
        }

        return ans;
    }
}
// 35.2找不大于n有几个不含数字p的数

#define MOD 998244353
#define MAXLEN 1000005

char s[MAXLEN];
long long pow9[MAXLEN];

long long int find(char *s, int p)
{
    int len = strlen(s);

    // 去除前导零
    int start = 0;
    while (start < len && s[start] == '0')
        start++;
    if (start == len)
    {                            // n = 0
        return (p == 0) ? 0 : 1; // 如果p=0，0不符合条件，返回0；否则返回1
    }

    int nlen = len - start;
    char *n_str = s + start;

    // 预处理9的幂
    pow9[0] = 1;
    for (int i = 1; i <= nlen; i++)
    {
        pow9[i] = (pow9[i - 1] * 9) % MOD;
    }

    long long ans = 0;

    if (p == 0)
    {
        // 处理p=0的特殊情况
        // 长度小于nlen的数字个数
        for (int i = 1; i < nlen; i++)
        {
            ans = (ans + 9 * pow9[i - 1]) % MOD;
        }

        int prefix_safe = 1;
        for (int i = 0; i < nlen; i++)
        {
            int d = n_str[i] - '0';
            int cnt = 0;

            if (i == 0)
            {                // 最高位
                cnt = d - 1; // 1到d-1
                if (cnt < 0)
                    cnt = 0;
            }
            else
            {            // 非最高位
                cnt = d; // 0到d-1
            }

            ans = (ans + (long long)cnt * pow9[nlen - i - 1]) % MOD;

            if (d == 0)
            {
                prefix_safe = 0;
                break;
            }
        }

        if (prefix_safe)
        {
            ans = (ans + 1) % MOD; // 加上n本身
        }
    }
    else
    {
        // 包括0
        ans = 1; // 包含数字0

        // 长度小于nlen的数字个数
        for (int i = 1; i < nlen; i++)
        {
            ans = (ans + 8 * pow9[i - 1]) % MOD;
        }

        int prefix_safe = 1;
        for (int i = 0; i < nlen; i++)
        {
            int d = n_str[i] - '0';
            int cnt = 0;

            if (i == 0)
            { // 最高位
                if (d <= p)
                {
                    cnt = d - 1;
                    if (cnt < 0)
                        cnt = 0;
                }
                else
                {
                    cnt = d - 2; // 排除0和p
                }
            }
            else
            { // 非最高位
                if (d <= p)
                {
                    cnt = d;
                }
                else
                {
                    cnt = d - 1; // 排除p
                }
            }

            ans = (ans + (long long)cnt * pow9[nlen - i - 1]) % MOD;

            if (d == p)
            {
                prefix_safe = 0;
                break;
            }
        }

        if (prefix_safe)
        {
            ans = (ans + 1) % MOD; // 加上n本身
        }
    }

    return ans;
}
// 35.3找不大于n有几个含数字p的数
#define MOD 998244353
#define MAXLEN 1000005

char s[MAXLEN];
long long pow9[MAXLEN];

// 计算大数n对MOD取模
long long mod_big_number(char *s)
{
    long long res = 0;
    for (int i = 0; s[i]; i++)
    {
        res = (res * 10 + (s[i] - '0')) % MOD;
    }
    return res;
}

// 计算不含数字p的数字个数
long long count_not_contain_p(char *s, int p)
{
    int len = strlen(s);

    // 去除前导零
    int start = 0;
    while (start < len && s[start] == '0')
        start++;
    if (start == len)
    {                            // n = 0
        return (p == 0) ? 0 : 1; // 如果p=0，0不符合条件，返回0；否则返回1
    }

    int nlen = len - start;
    char *n_str = s + start;

    // 预处理9的幂
    pow9[0] = 1;
    for (int i = 1; i <= nlen; i++)
    {
        pow9[i] = (pow9[i - 1] * 9) % MOD;
    }

    long long ans = 0;

    if (p == 0)
    {
        // 处理p=0的特殊情况
        // 长度小于nlen的数字个数
        for (int i = 1; i < nlen; i++)
        {
            ans = (ans + 9 * pow9[i - 1]) % MOD;
        }

        int prefix_safe = 1;
        for (int i = 0; i < nlen; i++)
        {
            int d = n_str[i] - '0';
            int cnt = 0;

            if (i == 0)
            {                // 最高位
                cnt = d - 1; // 1到d-1
                if (cnt < 0)
                    cnt = 0;
            }
            else
            {            // 非最高位
                cnt = d; // 0到d-1
            }

            ans = (ans + (long long)cnt * pow9[nlen - i - 1]) % MOD;

            if (d == 0)
            {
                prefix_safe = 0;
                break;
            }
        }

        if (prefix_safe)
        {
            ans = (ans + 1) % MOD; // 加上n本身
        }
    }
    else
    {
        // 包括0
        ans = 1; // 包含数字0

        // 长度小于nlen的数字个数
        for (int i = 1; i < nlen; i++)
        {
            ans = (ans + 8 * pow9[i - 1]) % MOD;
        }

        int prefix_safe = 1;
        for (int i = 0; i < nlen; i++)
        {
            int d = n_str[i] - '0';
            int cnt = 0;

            if (i == 0)
            { // 最高位
                if (d <= p)
                {
                    cnt = d - 1;
                    if (cnt < 0)
                        cnt = 0;
                }
                else
                {
                    cnt = d - 2; // 排除0和p
                }
            }
            else
            { // 非最高位
                if (d <= p)
                {
                    cnt = d;
                }
                else
                {
                    cnt = d - 1; // 排除p
                }
            }

            ans = (ans + (long long)cnt * pow9[nlen - i - 1]) % MOD;

            if (d == p)
            {
                prefix_safe = 0;
                break;
            }
        }

        if (prefix_safe)
        {
            ans = (ans + 1) % MOD; // 加上n本身
        }
    }

    return ans;
}

long long int find(long long int n, int p)
{
    // 将long long转换为字符串
    if (n < 0)
        return 0;
    sprintf(s, "%lld", n);

    // 计算n+1对MOD取模
    long long mod_n_plus_1 = (mod_big_number(s) + 1) % MOD;

    // 计算不含数字p的数字个数
    long long not_contain_p = count_not_contain_p(s, p);

    // 计算含数字p的数字个数
    long long result = (mod_n_plus_1 - not_contain_p + MOD) % MOD;

    return result;
}

// 36.排列数
unsigned int alr(int n, int k)
{
    // 参数检查
    if (k < 0 || n < 0 || k > n)
    {
        return 0;
    }

    // 排列数公式：A(n,k) = n!/(n-k)!
    unsigned int result = 1;

    // 使用循环计算 n × (n-1) × ... × (n-k+1)
    for (int i = 0; i < k; i++)
    {
        result *= (n - i);
    }

    return result;
}
// 37.NAF进制转换（NAF定义参见ppt)
int naf(int *arr, long long int input)
{
    long long int n = input;
    int index = 0;

    while (n != 0)
    {
        if (n % 2 == 0)
        {
            // 如果n是偶数，当前位为0
            arr[index++] = 0;
            n = n / 2;
        }
        else
        {
            // 如果n是奇数，根据n mod 4的值决定当前位是1还是-1
            if ((n & 3) == 1 || (n & 3) == 1)
            { // n mod 4 == 1
                arr[index++] = 1;
                n = (n - 1) / 2;
            }
            else
            { // n mod 4 == 3
                arr[index++] = -1;
                n = (n + 1) / 2;
            }
        }
    }

    return index;
}
// 38.求解子集所有项之和的方程（数组bn就是结果，详见ppt）
int n, m, a[1 << 16], b[18], del[1 << 16], buck[30005];
void find(int id, int now, int sum)
{
    if (id == now)
    {
        buck[sum + b[now]]++;
        return;
    }
    find(id + 1, now, sum + b[id]);
    find(id + 1, now, sum);
}
int main()
{
    scanf("%d", &n);
    m = (1 << n), a[m] = 99999; // a[m]设为无穷大，方便后续处理
    int d = 0;
    for (int i = 0; i < m; i++)
    {
        scanf("%d", &a[i]);
        if (a[i] < d)
            d = a[i];
    }
    for (int i = 0; i < m; i++)
        a[i] -= d; // 全部减去最小值，转化为Case 1
    for (int now = 0; now < n; now++)
    {
        int pos = m, flag = 0; // pos记录次小值位置
        for (int i = 0; i < m; i++)
            if (!del[i])
            {
                if (!a[i] && !flag)
                    flag = 1;
                else if (a[i] < a[pos])
                    pos = i;
            }
        b[now] = a[pos];
        find(0, now, 0); // 搜寻前now个数组成的子集和，并标记移除
        for (int i = 0; i < m; i++)
            if (!del[i] && buck[a[i]])
                buck[a[i]]--, del[i] = 1;
        // buck是一个标记哪些值应该从T中移除的桶，这样只需要单次遍历，降低时间复杂度
        // buck[v]=r，表示还需要从T中删除r个v
    }
    if (d < 0)
    { // 新序列还原成原序列
        for (int i = 0; i < (1 << n); i++)
        {
            int sum = 0;
            for (int j = 0; j < n; j++)
                if ((i >> j) & 1)
                    sum -= b[j];
            if (sum != d)
                continue; // 只要sum=d就是一种合法方案
            for (int j = 0; j < n; j++)
                if ((i >> j) & 1)
                    b[j] = -b[j];
            break;
        }
    }
    for (int i = 0; i < n; i++)
        printf("%d ", b[i]);
    return 0;
}
// 39.插入排序，把数组划分为有序的前一部分和无序的后一部分，每次从后一部分取一个元素，插入到前一部分的正确位置当中。
// 时间复杂度 O(n^2)
void insertSort(double arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        double key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}
// 40.选择排序，每次从数组的待排序部分中选出最小的元素，然后放到待排序部分最前面来
// 时间复杂度 O(n^2)
void selectSort(double arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[minIndex])
            {
                minIndex = j;
            }
        }
        if (minIndex != i)
        {
            double temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}
// 41.归并排序，借用 E4-F 中合并两个有序数组的函数 merge()，
//* 每次把待排序数组从中间划分为两半，然后递归地排序左一半和右一半，再利用 E4-F 中线性时间复杂度内合并两个有序数组的算法加以合并，
//* 如果划分到只有一个元素，就直接返回。
// 时间复杂度 O(nlogn)，同快排
// 39.1 小工具：给出两个已经按单调不减顺序排好序的数组，长度分别为 m,n。请将两个数组合并为一个，合并后的数组仍然保持单调不减顺序。

// 输入
//  共 3 行。

// 第一行两个正整数 m,n，代表两个数组的长度。 1<m+n≤10^6

// 第二行 m 个整数，为第一个数组。

// 第三行 n 个整数，为第二个数组。 数组中的每个数 a 满足 −2×10^9≤a≤2×10^9
void merge(double arr[], int left, int mid, int right)
{
    int i = left, j = mid + 1;
    int k = 0;
    while (i <= mid && j <= right)
    {
        if (arr[i] <= arr[j])
        {
            temp[k++] = arr[i++];
        }
        else
        {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid)
    {
        temp[k++] = arr[i++];
    }
    while (j <= right)
    {
        temp[k++] = arr[j++];
    }
    for (i = left, k = 0; i <= right; i++, k++)
    {
        arr[i] = temp[k];
    }
}
// 39.2配合小工具使用
void mergeSort(double arr[], int n)
{
    if (n < 2)
    {
        return;
    }
    int mid = n / 2;
    mergeSort(arr, mid);
    mergeSort(arr + mid, n - mid);
    merge(arr, 0, mid - 1, n - 1);
}
// 42.在读入整数时使用 l=read(); 即可，该代码等价于 scanf("%lld",&l); ，但时间耗时较低
long long read()
{
    long long x = 0, f = 1;
    long long c = getchar();
    while (c > '9' || c < '0')
    {
        if (c == '-')
            f = -f;
        c = getchar();
    }
    while (c >= '0' && c <= '9')
        x = (x << 3) + (x << 1) + (c ^ '0'), c = getchar();
    return x * f;
}
// 43.高精度系列
char *plus(const char *a, const char *b)
{
    /*
    plus(a, b)
    功能：高精度十进制加法，返回 a + b
    输入：字符串形式的十进制数，可带前导 +/-
          允许小数点，但必须是标准写法
          例如 "0.5"、"5.0" 合法，".5"、"5." 非法
    返回：malloc 出来的结果串
          非法输入 / 内存失败 返回 NULL
          结果做规范化：去前导0，去小数末尾0，小数部分空了就去掉点，0 返回 "0"
    */

    const char *p1, *p2;
    char *d1, *d2, *x, *y, *res, *out;
    int s1, s2, sign;
    int n1, n2, l1, l2, S;
    int i, j, k, dot, cmp, carry, borrow, rs, outlen;

    d1 = d2 = x = y = res = out = NULL;
    s1 = s2 = 1;

    if (!a || !b)
        return NULL;

    p1 = a;
    if (*p1 == '+' || *p1 == '-')
    {
        if (*p1 == '-')
            s1 = -1;
        p1++;
    }
    n1 = (int)strlen(p1);
    if (n1 <= 0)
        return NULL;
    dot = -1;
    for (i = 0; i < n1; i++)
    {
        if (p1[i] == '.')
        {
            if (dot != -1)
                return NULL;
            dot = i;
        }
        else if (p1[i] < '0' || p1[i] > '9')
            return NULL;
    }
    if (dot == 0 || dot == n1 - 1)
        return NULL;

    d1 = (char *)malloc((size_t)n1 + 1);
    if (!d1)
        goto fail;
    j = 0;
    for (i = 0; i < n1; i++)
        if (p1[i] != '.')
            d1[j++] = p1[i];
    d1[j] = 0;
    l1 = j;
    k = (dot == -1 ? 0 : n1 - dot - 1);

    i = 0;
    while (i < l1 - 1 && d1[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d1, d1 + i, (size_t)(l1 - i + 1));
        l1 -= i;
    }
    while (k > 0 && l1 > 1 && d1[l1 - 1] == '0')
    {
        d1[--l1] = 0;
        k--;
    }
    i = 0;
    while (i < l1 - 1 && d1[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d1, d1 + i, (size_t)(l1 - i + 1));
        l1 -= i;
    }
    if (l1 == 1 && d1[0] == '0')
    {
        s1 = 0;
        k = 0;
    }
    n1 = k;

    p2 = b;
    if (*p2 == '+' || *p2 == '-')
    {
        if (*p2 == '-')
            s2 = -1;
        p2++;
    }
    n2 = (int)strlen(p2);
    if (n2 <= 0)
        goto fail;
    dot = -1;
    for (i = 0; i < n2; i++)
    {
        if (p2[i] == '.')
        {
            if (dot != -1)
                goto fail;
            dot = i;
        }
        else if (p2[i] < '0' || p2[i] > '9')
            goto fail;
    }
    if (dot == 0 || dot == n2 - 1)
        goto fail;

    d2 = (char *)malloc((size_t)n2 + 1);
    if (!d2)
        goto fail;
    j = 0;
    for (i = 0; i < n2; i++)
        if (p2[i] != '.')
            d2[j++] = p2[i];
    d2[j] = 0;
    l2 = j;
    k = (dot == -1 ? 0 : n2 - dot - 1);

    i = 0;
    while (i < l2 - 1 && d2[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d2, d2 + i, (size_t)(l2 - i + 1));
        l2 -= i;
    }
    while (k > 0 && l2 > 1 && d2[l2 - 1] == '0')
    {
        d2[--l2] = 0;
        k--;
    }
    i = 0;
    while (i < l2 - 1 && d2[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d2, d2 + i, (size_t)(l2 - i + 1));
        l2 -= i;
    }
    if (l2 == 1 && d2[0] == '0')
    {
        s2 = 0;
        k = 0;
    }
    n2 = k;

    if (s1 == 0 && s2 == 0)
    {
        out = (char *)malloc(2);
        if (!out)
            goto fail;
        out[0] = '0';
        out[1] = 0;
        free(d1);
        free(d2);
        return out;
    }

    if (s1 == 0)
    {
        outlen = (s2 < 0 ? 1 : 0) + (n2 == 0 ? l2 : (l2 > n2 ? l2 + 1 : n2 + 2));
        out = (char *)malloc((size_t)outlen + 1);
        if (!out)
            goto fail;
        j = 0;
        if (s2 < 0)
            out[j++] = '-';
        if (n2 == 0)
        {
            memcpy(out + j, d2, (size_t)l2);
            j += l2;
        }
        else if (l2 > n2)
        {
            memcpy(out + j, d2, (size_t)(l2 - n2));
            j += l2 - n2;
            out[j++] = '.';
            memcpy(out + j, d2 + l2 - n2, (size_t)n2);
            j += n2;
        }
        else
        {
            out[j++] = '0';
            out[j++] = '.';
            for (i = 0; i < n2 - l2; i++)
                out[j++] = '0';
            memcpy(out + j, d2, (size_t)l2);
            j += l2;
        }
        out[j] = 0;
        free(d1);
        free(d2);
        return out;
    }

    if (s2 == 0)
    {
        outlen = (s1 < 0 ? 1 : 0) + (n1 == 0 ? l1 : (l1 > n1 ? l1 + 1 : n1 + 2));
        out = (char *)malloc((size_t)outlen + 1);
        if (!out)
            goto fail;
        j = 0;
        if (s1 < 0)
            out[j++] = '-';
        if (n1 == 0)
        {
            memcpy(out + j, d1, (size_t)l1);
            j += l1;
        }
        else if (l1 > n1)
        {
            memcpy(out + j, d1, (size_t)(l1 - n1));
            j += l1 - n1;
            out[j++] = '.';
            memcpy(out + j, d1 + l1 - n1, (size_t)n1);
            j += n1;
        }
        else
        {
            out[j++] = '0';
            out[j++] = '.';
            for (i = 0; i < n1 - l1; i++)
                out[j++] = '0';
            memcpy(out + j, d1, (size_t)l1);
            j += l1;
        }
        out[j] = 0;
        free(d1);
        free(d2);
        return out;
    }

    S = (n1 > n2 ? n1 : n2);

    x = (char *)malloc((size_t)(l1 + S - n1) + 1);
    y = (char *)malloc((size_t)(l2 + S - n2) + 1);
    if (!x || !y)
        goto fail;

    memcpy(x, d1, (size_t)l1);
    for (i = 0; i < S - n1; i++)
        x[l1 + i] = '0';
    x[l1 + S - n1] = 0;
    l1 = l1 + S - n1;

    memcpy(y, d2, (size_t)l2);
    for (i = 0; i < S - n2; i++)
        y[l2 + i] = '0';
    y[l2 + S - n2] = 0;
    l2 = l2 + S - n2;

    if (s1 == s2)
    {
        res = (char *)malloc((size_t)((l1 > l2 ? l1 : l2) + 2));
        if (!res)
            goto fail;

        i = l1 - 1;
        j = l2 - 1;
        k = (l1 > l2 ? l1 : l2);
        res[k + 1] = 0;
        carry = 0;

        while (i >= 0 || j >= 0 || carry)
        {
            int t = carry;
            if (i >= 0)
                t += x[i--] - '0';
            if (j >= 0)
                t += y[j--] - '0';
            res[k--] = (char)('0' + t % 10);
            carry = t / 10;
        }

        rs = (l1 > l2 ? l1 : l2) - k;
        memmove(res, res + k + 1, (size_t)rs + 1);
        sign = s1;
    }
    else
    {
        if (l1 > l2)
            cmp = 1;
        else if (l1 < l2)
            cmp = -1;
        else
        {
            cmp = 0;
            for (i = 0; i < l1; i++)
            {
                if (x[i] != y[i])
                {
                    cmp = (x[i] > y[i] ? 1 : -1);
                    break;
                }
            }
        }

        if (cmp == 0)
        {
            out = (char *)malloc(2);
            if (!out)
                goto fail;
            out[0] = '0';
            out[1] = 0;
            free(d1);
            free(d2);
            free(x);
            free(y);
            return out;
        }

        if (cmp > 0)
        {
            sign = s1;
            res = (char *)malloc((size_t)l1 + 1);
            if (!res)
                goto fail;
            res[l1] = 0;
            borrow = 0;
            for (i = l1 - 1, j = l2 - 1; i >= 0; i--, j--)
            {
                int t = x[i] - '0' - borrow;
                int z = (j >= 0 ? y[j] - '0' : 0);
                if (t < z)
                {
                    t += 10;
                    borrow = 1;
                }
                else
                    borrow = 0;
                res[i] = (char)('0' + t - z);
            }
            rs = l1;
        }
        else
        {
            sign = s2;
            res = (char *)malloc((size_t)l2 + 1);
            if (!res)
                goto fail;
            res[l2] = 0;
            borrow = 0;
            for (i = l2 - 1, j = l1 - 1; i >= 0; i--, j--)
            {
                int t = y[i] - '0' - borrow;
                int z = (j >= 0 ? x[j] - '0' : 0);
                if (t < z)
                {
                    t += 10;
                    borrow = 1;
                }
                else
                    borrow = 0;
                res[i] = (char)('0' + t - z);
            }
            rs = l2;
        }

        i = 0;
        while (i < rs - 1 && res[i] == '0')
            i++;
        if (i > 0)
        {
            memmove(res, res + i, (size_t)(rs - i + 1));
            rs -= i;
        }
    }

    while (S > 0 && rs > 1 && res[rs - 1] == '0')
    {
        res[--rs] = 0;
        S--;
    }

    if (rs == 1 && res[0] == '0')
    {
        out = (char *)malloc(2);
        if (!out)
            goto fail;
        out[0] = '0';
        out[1] = 0;
        free(d1);
        free(d2);
        free(x);
        free(y);
        free(res);
        return out;
    }

    outlen = (sign < 0 ? 1 : 0) + (S == 0 ? rs : (rs > S ? rs + 1 : S + 2));
    out = (char *)malloc((size_t)outlen + 1);
    if (!out)
        goto fail;

    j = 0;
    if (sign < 0)
        out[j++] = '-';

    if (S == 0)
    {
        memcpy(out + j, res, (size_t)rs);
        j += rs;
    }
    else if (rs > S)
    {
        memcpy(out + j, res, (size_t)(rs - S));
        j += rs - S;
        out[j++] = '.';
        memcpy(out + j, res + rs - S, (size_t)S);
        j += S;
    }
    else
    {
        out[j++] = '0';
        out[j++] = '.';
        for (i = 0; i < S - rs; i++)
            out[j++] = '0';
        memcpy(out + j, res, (size_t)rs);
        j += rs;
    }
    out[j] = 0;

    free(d1);
    free(d2);
    free(x);
    free(y);
    free(res);
    return out;

fail:
    free(d1);
    free(d2);
    free(x);
    free(y);
    free(res);
    free(out);
    return NULL;
}

char *minus(const char *a, const char *b)
{
    /*
    minus(a, b)
    功能：高精度十进制减法，返回 a - b
    输入：规则和 plus 一样
    返回：malloc 出来的结果串
          非法输入 / 内存失败 返回 NULL
          结果规范化规则同 plus
    */

    char *nb;
    char *ans;
    int n;

    if (!a || !b)
        return NULL;

    n = (int)strlen(b);
    nb = (char *)malloc((size_t)n + 2);
    if (!nb)
        return NULL;

    if (b[0] == '-')
    {
        memcpy(nb, b + 1, (size_t)n);
    }
    else if (b[0] == '+')
    {
        nb[0] = '-';
        memcpy(nb + 1, b + 1, (size_t)n);
    }
    else
    {
        nb[0] = '-';
        memcpy(nb + 1, b, (size_t)n + 1);
    }

    ans = plus(a, nb);
    free(nb);
    return ans;
}

char *multiple(const char *a, const char *b)
{
    /*
    multiple(a, b)
    功能：高精度十进制乘法，返回 a * b
    输入：字符串形式的十进制数，可带前导 +/-
          允许小数点，但必须是标准写法
    返回：malloc 出来的结果串
          非法输入 / 内存失败 返回 NULL
          结果规范化：去前导0，去小数末尾0，小数部分空了就去掉点，0 返回 "0"
    */

    const char *p1, *p2;
    char *d1, *d2, *res, *out;
    int *prod;
    int s1, s2, sign;
    int n1, n2, l1, l2, scale;
    int i, j, k, dot, rs, outlen;

    d1 = d2 = res = out = NULL;
    prod = NULL;
    s1 = s2 = 1;

    if (!a || !b)
        return NULL;

    p1 = a;
    if (*p1 == '+' || *p1 == '-')
    {
        if (*p1 == '-')
            s1 = -1;
        p1++;
    }
    n1 = (int)strlen(p1);
    if (n1 <= 0)
        return NULL;
    dot = -1;
    for (i = 0; i < n1; i++)
    {
        if (p1[i] == '.')
        {
            if (dot != -1)
                return NULL;
            dot = i;
        }
        else if (p1[i] < '0' || p1[i] > '9')
            return NULL;
    }
    if (dot == 0 || dot == n1 - 1)
        return NULL;

    d1 = (char *)malloc((size_t)n1 + 1);
    if (!d1)
        goto fail;
    j = 0;
    for (i = 0; i < n1; i++)
        if (p1[i] != '.')
            d1[j++] = p1[i];
    d1[j] = 0;
    l1 = j;
    scale = (dot == -1 ? 0 : n1 - dot - 1);

    i = 0;
    while (i < l1 - 1 && d1[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d1, d1 + i, (size_t)(l1 - i + 1));
        l1 -= i;
    }
    while (scale > 0 && l1 > 1 && d1[l1 - 1] == '0')
    {
        d1[--l1] = 0;
        scale--;
    }
    i = 0;
    while (i < l1 - 1 && d1[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d1, d1 + i, (size_t)(l1 - i + 1));
        l1 -= i;
    }
    if (l1 == 1 && d1[0] == '0')
    {
        s1 = 0;
        scale = 0;
    }
    n1 = scale;

    p2 = b;
    if (*p2 == '+' || *p2 == '-')
    {
        if (*p2 == '-')
            s2 = -1;
        p2++;
    }
    n2 = (int)strlen(p2);
    if (n2 <= 0)
        goto fail;
    dot = -1;
    for (i = 0; i < n2; i++)
    {
        if (p2[i] == '.')
        {
            if (dot != -1)
                goto fail;
            dot = i;
        }
        else if (p2[i] < '0' || p2[i] > '9')
            goto fail;
    }
    if (dot == 0 || dot == n2 - 1)
        goto fail;

    d2 = (char *)malloc((size_t)n2 + 1);
    if (!d2)
        goto fail;
    j = 0;
    for (i = 0; i < n2; i++)
        if (p2[i] != '.')
            d2[j++] = p2[i];
    d2[j] = 0;
    l2 = j;
    scale = (dot == -1 ? 0 : n2 - dot - 1);

    i = 0;
    while (i < l2 - 1 && d2[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d2, d2 + i, (size_t)(l2 - i + 1));
        l2 -= i;
    }
    while (scale > 0 && l2 > 1 && d2[l2 - 1] == '0')
    {
        d2[--l2] = 0;
        scale--;
    }
    i = 0;
    while (i < l2 - 1 && d2[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d2, d2 + i, (size_t)(l2 - i + 1));
        l2 -= i;
    }
    if (l2 == 1 && d2[0] == '0')
    {
        s2 = 0;
        scale = 0;
    }
    n2 = scale;

    if (s1 == 0 || s2 == 0)
    {
        out = (char *)malloc(2);
        if (!out)
            goto fail;
        out[0] = '0';
        out[1] = 0;
        free(d1);
        free(d2);
        return out;
    }

    prod = (int *)calloc((size_t)(l1 + l2), sizeof(int));
    if (!prod)
        goto fail;

    for (i = l1 - 1; i >= 0; i--)
        for (j = l2 - 1; j >= 0; j--)
            prod[(l1 - 1 - i) + (l2 - 1 - j)] += (d1[i] - '0') * (d2[j] - '0');

    for (i = 0; i < l1 + l2 - 1; i++)
    {
        prod[i + 1] += prod[i] / 10;
        prod[i] %= 10;
    }

    k = l1 + l2 - 1;
    while (k > 0 && prod[k] == 0)
        k--;

    rs = k + 1;
    res = (char *)malloc((size_t)rs + 1);
    if (!res)
        goto fail;

    for (i = 0; i < rs; i++)
        res[i] = (char)('0' + prod[k - i]);
    res[rs] = 0;

    scale = n1 + n2;
    while (scale > 0 && rs > 1 && res[rs - 1] == '0')
    {
        res[--rs] = 0;
        scale--;
    }

    if (rs == 1 && res[0] == '0')
    {
        out = (char *)malloc(2);
        if (!out)
            goto fail;
        out[0] = '0';
        out[1] = 0;
        free(d1);
        free(d2);
        free(prod);
        free(res);
        return out;
    }

    sign = s1 * s2;
    outlen = (sign < 0 ? 1 : 0) + (scale == 0 ? rs : (rs > scale ? rs + 1 : scale + 2));
    out = (char *)malloc((size_t)outlen + 1);
    if (!out)
        goto fail;

    j = 0;
    if (sign < 0)
        out[j++] = '-';

    if (scale == 0)
    {
        memcpy(out + j, res, (size_t)rs);
        j += rs;
    }
    else if (rs > scale)
    {
        memcpy(out + j, res, (size_t)(rs - scale));
        j += rs - scale;
        out[j++] = '.';
        memcpy(out + j, res + rs - scale, (size_t)scale);
        j += scale;
    }
    else
    {
        out[j++] = '0';
        out[j++] = '.';
        for (i = 0; i < scale - rs; i++)
            out[j++] = '0';
        memcpy(out + j, res, (size_t)rs);
        j += rs;
    }
    out[j] = 0;

    free(d1);
    free(d2);
    free(prod);
    free(res);
    return out;

fail:
    free(d1);
    free(d2);
    free(prod);
    free(res);
    free(out);
    return NULL;
}

char *divide(const char *a, const char *b, int f, int mode)
{
    /*
    divide(a, b, f, mode)
    功能：高精度十进制除法，返回 a / b
    输入：a,b 为字符串形式十进制数，可带前导 +/-
          必须是标准写法，不接受 ".5"、"5."
          f 表示保留几位小数
          mode=0 表示截断（按绝对值截断后再带回符号，也就是朝0）
          mode=1 表示四舍五入（按绝对值处理后再带回符号）
    返回：malloc 出来的结果串
          非法输入 / 除0 / 参数非法 / 内存失败 返回 NULL
          输出固定保留 f 位小数
          例如 1/2, f=3 -> "0.500"
               1/2, f=0 -> "0"
    */

    const char *p1, *p2;
    char *d1, *d2, *N, *D, *Q, *R, *T, *out, *tmp;
    int s1, s2, sign;
    int n1, n2, l1, l2;
    int i, j, k, dot, scale, qlen, rlen, dlen, nlen, borrow, carry, cmp, outlen;
    int dblen;
    char *dbl;

    d1 = d2 = N = D = Q = R = T = out = tmp = dbl = NULL;
    s1 = s2 = 1;

    if (!a || !b)
        return NULL;
    if (f < 0)
        return NULL;
    if (!(mode == 0 || mode == 1))
        return NULL;

    p1 = a;
    if (*p1 == '+' || *p1 == '-')
    {
        if (*p1 == '-')
            s1 = -1;
        p1++;
    }
    n1 = (int)strlen(p1);
    if (n1 <= 0)
        return NULL;
    dot = -1;
    for (i = 0; i < n1; i++)
    {
        if (p1[i] == '.')
        {
            if (dot != -1)
                return NULL;
            dot = i;
        }
        else if (p1[i] < '0' || p1[i] > '9')
            return NULL;
    }
    if (dot == 0 || dot == n1 - 1)
        return NULL;

    d1 = (char *)malloc((size_t)n1 + 1);
    if (!d1)
        goto fail;
    j = 0;
    for (i = 0; i < n1; i++)
        if (p1[i] != '.')
            d1[j++] = p1[i];
    d1[j] = 0;
    l1 = j;
    scale = (dot == -1 ? 0 : n1 - dot - 1);

    i = 0;
    while (i < l1 - 1 && d1[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d1, d1 + i, (size_t)(l1 - i + 1));
        l1 -= i;
    }
    while (scale > 0 && l1 > 1 && d1[l1 - 1] == '0')
    {
        d1[--l1] = 0;
        scale--;
    }
    i = 0;
    while (i < l1 - 1 && d1[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d1, d1 + i, (size_t)(l1 - i + 1));
        l1 -= i;
    }
    if (l1 == 1 && d1[0] == '0')
    {
        s1 = 0;
        scale = 0;
    }
    n1 = scale;

    p2 = b;
    if (*p2 == '+' || *p2 == '-')
    {
        if (*p2 == '-')
            s2 = -1;
        p2++;
    }
    n2 = (int)strlen(p2);
    if (n2 <= 0)
        goto fail;
    dot = -1;
    for (i = 0; i < n2; i++)
    {
        if (p2[i] == '.')
        {
            if (dot != -1)
                goto fail;
            dot = i;
        }
        else if (p2[i] < '0' || p2[i] > '9')
            goto fail;
    }
    if (dot == 0 || dot == n2 - 1)
        goto fail;

    d2 = (char *)malloc((size_t)n2 + 1);
    if (!d2)
        goto fail;
    j = 0;
    for (i = 0; i < n2; i++)
        if (p2[i] != '.')
            d2[j++] = p2[i];
    d2[j] = 0;
    l2 = j;
    scale = (dot == -1 ? 0 : n2 - dot - 1);

    i = 0;
    while (i < l2 - 1 && d2[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d2, d2 + i, (size_t)(l2 - i + 1));
        l2 -= i;
    }
    while (scale > 0 && l2 > 1 && d2[l2 - 1] == '0')
    {
        d2[--l2] = 0;
        scale--;
    }
    i = 0;
    while (i < l2 - 1 && d2[i] == '0')
        i++;
    if (i > 0)
    {
        memmove(d2, d2 + i, (size_t)(l2 - i + 1));
        l2 -= i;
    }
    if (l2 == 1 && d2[0] == '0')
    {
        s2 = 0;
        scale = 0;
    }
    n2 = scale;

    if (s2 == 0)
        goto fail;

    if (s1 == 0)
    {
        outlen = (f == 0 ? 1 : f + 2);
        out = (char *)malloc((size_t)outlen + 1);
        if (!out)
            goto fail;
        if (f == 0)
        {
            out[0] = '0';
            out[1] = 0;
        }
        else
        {
            out[0] = '0';
            out[1] = '.';
            for (i = 0; i < f; i++)
                out[2 + i] = '0';
            out[2 + f] = 0;
        }
        free(d1);
        free(d2);
        return out;
    }

    nlen = l1 + n2 + f;
    dlen = l2 + n1;

    N = (char *)malloc((size_t)nlen + 1);
    D = (char *)malloc((size_t)dlen + 1);
    if (!N || !D)
        goto fail;

    memcpy(N, d1, (size_t)l1);
    for (i = 0; i < n2 + f; i++)
        N[l1 + i] = '0';
    N[nlen] = 0;

    memcpy(D, d2, (size_t)l2);
    for (i = 0; i < n1; i++)
        D[l2 + i] = '0';
    D[dlen] = 0;

    Q = (char *)malloc((size_t)nlen + 2);
    R = (char *)malloc((size_t)nlen + 2);
    if (!Q || !R)
        goto fail;

    qlen = 0;
    rlen = 1;
    R[0] = '0';
    R[1] = 0;

    for (i = 0; i < nlen; i++)
    {
        if (rlen == 1 && R[0] == '0')
        {
            R[0] = N[i];
            R[1] = 0;
            rlen = 1;
        }
        else
        {
            R[rlen++] = N[i];
            R[rlen] = 0;
        }

        j = 0;
        while (j < rlen - 1 && R[j] == '0')
            j++;
        if (j > 0)
        {
            memmove(R, R + j, (size_t)(rlen - j + 1));
            rlen -= j;
        }

        k = 0;
        while (1)
        {
            if (rlen > dlen)
                cmp = 1;
            else if (rlen < dlen)
                cmp = -1;
            else
            {
                cmp = 0;
                for (j = 0; j < rlen; j++)
                {
                    if (R[j] != D[j])
                    {
                        cmp = (R[j] > D[j] ? 1 : -1);
                        break;
                    }
                }
            }

            if (cmp < 0)
                break;

            borrow = 0;
            for (j = rlen - 1, scale = dlen - 1; j >= 0; j--, scale--)
            {
                int t = R[j] - '0' - borrow;
                int z = (scale >= 0 ? D[scale] - '0' : 0);
                if (t < z)
                {
                    t += 10;
                    borrow = 1;
                }
                else
                    borrow = 0;
                R[j] = (char)('0' + t - z);
            }

            j = 0;
            while (j < rlen - 1 && R[j] == '0')
                j++;
            if (j > 0)
            {
                memmove(R, R + j, (size_t)(rlen - j + 1));
                rlen -= j;
            }

            k++;
        }

        Q[qlen++] = (char)('0' + k);
    }
    Q[qlen] = 0;

    j = 0;
    while (j < qlen - 1 && Q[j] == '0')
        j++;
    if (j > 0)
    {
        memmove(Q, Q + j, (size_t)(qlen - j + 1));
        qlen -= j;
    }

    if (mode == 1)
    {
        if (!(rlen == 1 && R[0] == '0'))
        {
            dbl = (char *)malloc((size_t)rlen + 2);
            if (!dbl)
                goto fail;

            carry = 0;
            for (i = rlen - 1; i >= 0; i--)
            {
                int t = (R[i] - '0') * 2 + carry;
                dbl[i + 1] = (char)('0' + (t % 10));
                carry = t / 10;
            }

            if (carry)
            {
                dbl[0] = (char)('0' + carry);
                dblen = rlen + 1;
                dbl[dblen] = 0;
            }
            else
            {
                memmove(dbl, dbl + 1, (size_t)rlen);
                dblen = rlen;
                dbl[dblen] = 0;
            }

            j = 0;
            while (j < dblen - 1 && dbl[j] == '0')
                j++;
            if (j > 0)
            {
                memmove(dbl, dbl + j, (size_t)(dblen - j + 1));
                dblen -= j;
            }

            if (dblen > dlen)
                cmp = 1;
            else if (dblen < dlen)
                cmp = -1;
            else
            {
                cmp = 0;
                for (i = 0; i < dblen; i++)
                {
                    if (dbl[i] != D[i])
                    {
                        cmp = (dbl[i] > D[i] ? 1 : -1);
                        break;
                    }
                }
            }

            if (cmp >= 0)
            {
                carry = 1;
                for (i = qlen - 1; i >= 0 && carry; i--)
                {
                    int t = Q[i] - '0' + carry;
                    Q[i] = (char)('0' + (t % 10));
                    carry = t / 10;
                }
                if (carry)
                {
                    tmp = (char *)malloc((size_t)qlen + 2);
                    if (!tmp)
                        goto fail;
                    tmp[0] = '1';
                    memcpy(tmp + 1, Q, (size_t)qlen + 1);
                    free(Q);
                    Q = tmp;
                    qlen++;
                    tmp = NULL;
                }
            }

            free(dbl);
            dbl = NULL;
        }
    }

    sign = s1 * s2;
    if (qlen == 1 && Q[0] == '0')
        sign = 0;

    outlen = (sign < 0 ? 1 : 0) + (f == 0 ? qlen : (qlen > f ? qlen + 1 : f + 2));
    out = (char *)malloc((size_t)outlen + 1);
    if (!out)
        goto fail;

    j = 0;
    if (sign < 0)
        out[j++] = '-';

    if (f == 0)
    {
        memcpy(out + j, Q, (size_t)qlen);
        j += qlen;
    }
    else if (qlen > f)
    {
        memcpy(out + j, Q, (size_t)(qlen - f));
        j += qlen - f;
        out[j++] = '.';
        memcpy(out + j, Q + qlen - f, (size_t)f);
        j += f;
    }
    else
    {
        out[j++] = '0';
        out[j++] = '.';
        for (i = 0; i < f - qlen; i++)
            out[j++] = '0';
        memcpy(out + j, Q, (size_t)qlen);
        j += qlen;
    }
    out[j] = 0;

    free(d1);
    free(d2);
    free(N);
    free(D);
    free(Q);
    free(R);
    return out;

fail:
    free(d1);
    free(d2);
    free(N);
    free(D);
    free(Q);
    free(R);
    free(T);
    free(out);
    free(tmp);
    free(dbl);
    return NULL;
}
// 44.约瑟夫环-约瑟夫环问题描述：
//  有n个人围成一圈，编号从1到n。
//  从第一个人开始报数，每报到第m个数的人出列，然后从下一个人重新开始报数。
//  如此循环，直到所有人都出列。问最后剩下的人的编号是多少？
//  函数 Sol的作用是：给定n和m，返回最后剩下的人的编号。
int Sol(int n, int m)
{
    int p = 0, i;
    for (i = 2; i <= n; i++)
    {
        p = (p + m) % i;
    }
    return p + 1;
}
// 45.微积分（自行定义fx）[0,n]上的绝对值积分​ ∫
// 0
// n
// 	​

// ∣f(x)∣dx。
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
double n;
int main()
{
    scanf("%lf", &n); // 区间长度
    int i, ans = 0;
    for (i = 1; i <= 30000000; i++)
    {
        double x = 1. * rand() / RAND_MAX * n;
        double y = 1. * rand() / RAND_MAX * 2 - 1; // 函数值域
        double temp = f(x);                        // f(x)自行定义
        if (((temp >= 0) ^ (y >= 0)) == 0 && fabs(y) <= fabs(temp))
            ans++;
    }
    printf("%.2f", 1. * ans / 30000000 * n * 2);
    return 0;
}
// 46.高斯解方程：读入数据组数，再把增广矩阵录入
#include <stdio.h>
#include <math.h>
double eps = 1e-9;
double a[220][220], x[220]; // 系数矩阵，b
int equ, var;               // 方程数 未知数
void swap(double *a, double *b)
{
    double t = *a;
    *a = *b;
    *b = t;
}
int Gauss()
{
    int i, j, k, col, max_r;
    for (k = 0, col = 0; k < equ && col < var; k++, col++)
    {
        max_r = k;
        for (i = k + 1; i < equ; i++) // 寻找k列主元（k列所有数的最大值）
            if (fabs(a[i][col]) > fabs(a[max_r][col]))
                max_r = i; // 标记行号
        if (fabs(a[max_r][col]) < eps)
            return 0; // 一行全为0，无解
        if (k != max_r)
        {
            for (j = col; j < var; j++)
                swap(&a[k][j], &a[max_r][j]);
            swap(&x[k], &x[max_r]);
        } // 使i行i列位置是主元
        x[k] /= a[k][col];
        for (j = col + 1; j < var; j++)
            a[k][j] /= a[k][col];
        a[k][col] = 1; // 将k行归一化
        for (i = 0; i < equ; i++)
            if (i != k)
            {
                x[i] -= x[k] * a[i][col];
                for (j = col + 1; j < var; j++)
                    a[i][j] -= a[k][j] * a[i][col];
                a[i][col] = 0;
            }
    }
    for (i = 0; i < var; i++)
        printf("%.2f ", x[i]);
    return 1;
}
int main()
{
    int i, j;
    scanf("%d", &equ);
    var = equ;
    for (i = 0; i < equ; i++)
    {
        for (j = 0; j < var; j++)
        {
            scanf("%lf", &a[i][j]);
        }
        scanf("%lf", &x[i]);
    }
    if (!Gauss())
        printf("No Solution");
    return 0;
}
// 47.伴随矩阵、行列式的值、逆矩阵（按照代码注释走）
#include <stdio.h>
#include <string.h>
#include <math.h>

int a[7][7], n;
double a1[7][7], a2[7][7]; // a1: 伴随矩阵, a2: 逆矩阵
int flagr[7], flagc[7];    // 标记已使用的行和列

// 计算行列式的递归函数
double det(int col)
{
    double ans = 0;
    int i, row = 0;

    // 递归终止条件：1x1矩阵
    int cnt = 0, last_row = -1;
    for (i = 0; i < n; i++)
    {
        if (!flagr[i])
        {
            cnt++;
            last_row = i;
        }
    }
    if (cnt == 1)
    {
        // 找到唯一未标记的行
        for (i = 0; i < n; i++)
        {
            if (!flagc[i])
            {
                return a[last_row][i];
            }
        }
    }

    // 按当前列展开
    int current_row = 0;
    for (i = 0; i < n; i++)
    {
        if (flagr[i])
            continue;

        // 计算代数余子式的符号
        int sign = ((col + current_row) % 2 == 0) ? 1 : -1;

        // 标记当前行和列
        flagr[i] = 1;
        flagc[col] = 1;

        // 递归计算余子式
        int next_col = col + 1;
        while (next_col < n && flagc[next_col])
            next_col++;
        double minor = det(next_col);

        // 恢复标记
        flagr[i] = 0;
        flagc[col] = 0;

        // 累加
        ans += sign * a[i][col] * minor;
        current_row++;
    }

    return ans;
}

// 初始化标记数组
void initF()
{
    memset(flagr, 0, sizeof(flagr));
    memset(flagc, 0, sizeof(flagc));
}

int main()
{
    // 测试用例1: 2x2矩阵
    printf("输入矩阵维度n: ");
    scanf("%d", &n);

    printf("输入%d×%d矩阵元素:\n", n, n);
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &a[i][j]);

    printf("\n原矩阵:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%4d ", a[i][j]);
        printf("\n");
    }

    // 计算伴随矩阵
    printf("\n伴随矩阵:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            initF();
            // 计算(i,j)位置的代数余子式
            flagr[i] = 1; // 跳过第i行
            flagc[j] = 1; // 跳过第j列

            // 找到第一个未标记的列开始递归
            int start_col = 0;
            while (start_col < n && flagc[start_col])
                start_col++;

            // 计算余子式
            double minor = det(start_col);

            // 代数余子式 = (-1)^(i+j) * 余子式
            a1[i][j] = ((i + j) % 2 == 0 ? 1 : -1) * minor;
            printf("%8.2lf ", a1[i][j]);
        }
        printf("\n");
    }

    // 计算行列式
    initF();
    double detA = det(0);
    printf("\n行列式值: %.2lf\n", detA);

    if (fabs(detA) < 1e-10)
    {
        printf("行列式为0，矩阵不可逆！\n");
        return 0;
    }

    // 计算逆矩阵
    printf("\n逆矩阵:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            a2[i][j] = a1[j][i] / detA; // 注意：需要转置伴随矩阵
            printf("%8.4lf ", a2[i][j]);
        }
        printf("\n");
    }

    return 0;
}
// 48.分解质因数（答案从小到大储存在a数组里，自己调数组大小）
int cnt = 0;
int a[25];
void Fen(long long x)
{
    for (int i = 2; i <= sqrt(x); i++)
    {
        if (x % i == 0)
        {
            a[cnt] = i;
            cnt++;
            Fen(x / i);
            return;
        }
    }
    a[cnt] = x;
    cnt++;
    return;
}
// 49.（仅支持整数的）计算器：这是一个C语言实现的简单算术表达式求值器，支持整数、字符常量和四则运算（加减乘除），其中乘除优先级高于加减。

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define N 1005

// 全局变量定义
char expression[N];  // 存储表达式字符串
int operator_pos[N]; // 标记加减运算符的位置

int main()
{
    printf("请输入算术表达式（支持整数、字符常量和+ - * /）：\n");
    scanf("%s", expression + 1); // 从expression[1]开始存储
    expression[0] = '+';         // 在表达式开头添加一个'+'，方便统一处理
    int len = strlen(expression);

    // 步骤1：标记所有加减运算符的位置
    for (int i = 0; i < len; i++)
    {
        if (expression[i] == '+' || expression[i] == '-')
        {
            operator_pos[i] = 1; // 标记为加减运算符
        }
        else
        {
            operator_pos[i] = 0;
        }
    }

    int current_value = 0; // 当前乘除表达式的累计值
    int last_add_sub = 1;  // 上一个加减运算符：1表示加，2表示减
    int last_mul_div = 0;  // 当前乘除表达式中的运算符：0表示无，1表示乘，2表示除
    int temp_num = 0;      // 临时存储解析出的数值
    int index = 0;         // 当前处理的字符索引
    int result = 0;        // 最终结果

    // 步骤2：逐个字符解析表达式
    while (index < len)
    {
        if (operator_pos[index] == 1)
        { // 当前字符是加减运算符
            // 将上一个乘除表达式的结果加到最终结果中
            if (last_add_sub == 1)
            { // 上一个运算符是加
                result += current_value;
            }
            else
            { // 上一个运算符是减
                result -= current_value;
            }

            // 更新当前的加减运算符
            if (expression[index] == '+')
            {
                last_add_sub = 1;
            }
            else
            {
                last_add_sub = 2;
            }

            // 重置乘除表达式的状态
            current_value = 0;
            last_mul_div = 0;
            index++;
        }
        else
        { // 当前不是加减运算符，需要解析操作数
            // 解析一个操作数（整数或字符常量）
            if (expression[index] == '\'')
            {                                      // 字符常量，如 'a'
                index++;                           // 跳过开头的单引号
                temp_num = (int)expression[index]; // 获取字符的ASCII码
                index++;                           // 跳过字符
                index++;                           // 跳过结尾的单引号
            }
            else
            { // 无符号整数
                temp_num = 0;
                while (isdigit(expression[index]))
                {
                    temp_num = temp_num * 10 + (expression[index] - '0');
                    index++;
                }
            }

            // 处理乘除运算
            if (last_mul_div == 0)
            { // 当前乘除表达式的第一个操作数
                current_value = temp_num;

                // 查看后面是否紧跟乘除运算符
                if (expression[index] == '*')
                {
                    last_mul_div = 1; // 标记为乘法
                    index++;
                }
                else if (expression[index] == '/')
                {
                    last_mul_div = 2; // 标记为除法
                    index++;
                }
            }
            else
            { // 当前乘除表达式已经有操作数和运算符
                if (last_mul_div == 1)
                { // 乘法
                    current_value *= temp_num;
                }
                else if (last_mul_div == 2)
                { // 除法（整数除法）
                    if (temp_num != 0)
                    {
                        current_value /= temp_num;
                    }
                    else
                    {
                        printf("错误：除数为零！\n");
                        return 1;
                    }
                }

                // 查看后面是否还有连续的乘除运算符
                if (expression[index] == '*')
                {
                    last_mul_div = 1;
                    index++;
                }
                else if (expression[index] == '/')
                {
                    last_mul_div = 2;
                    index++;
                }
            }
        }
    }

    // 步骤3：处理最后一个乘除表达式
    if (last_add_sub == 1)
    {
        result += current_value;
    }
    else
    {
        result -= current_value;
    }

    // 输出结果
    printf("表达式: %s\n", expression + 1);
    printf("计算结果: %d\n", result);

    return 0;
}
// 50.霍纳法则（Horner's method，又称秦九韶算法）​ 来高效计算多项式值，只需一次循环即可完成。
//  输入格式
//  第一行：两个整数 n和 x
//  n：多项式的次数（最高次项的次数）
//  x：自变量取值
//  第二行：n+1个整数，表示多项式的系数
//  从低次项到高次项排列，即 a[0]是常数项，a[n]是最高次项系数
//  假设输入：
//  3 2
//  1 2 3 4
//  这表示计算多项式 P(x)=1+2x+3x^2+4x^3在 x=2处的值。
#include <stdio.h>
int a[20];
int main()
{
    int n, i, j, x;
    long long sum = 0;
    scanf("%d %d", &n, &x);
    for (i = 0; i <= n; i++)
        scanf("%d", &a[i]);
    for (i = n; i >= 0; i--)
        sum = sum * x + a[i];
    printf("%lld", sum);
    return 0;
}
// 51.查找后一个字串在前一个字串中出现几次
int numstr(const char str[], char substr[])
{
    char *p = strstr(str, substr);
    int cnt = 0;
    while (p)
    {
        ++cnt;
        p = strstr(p + 1, substr);
    }
    return cnt;
}
// 找字符
int numch(const char str[], char ch)
{
    char *p = strchr(str, ch);
    int cnt = 0;
    while (p)
    {
        ++cnt;
        p = strchr(p + 1, ch);
    }
    return cnt;
}
// 52.字符串转数字
int atoi(char s[])
{
    int i, n, sign;
    for (i = 0; s[i] == ' ' || s[i] == '\n' || s[i] == '\t'; i++)
        ; /* skip white space */
    sign = 1;
    if (s[i] == '+' || s[i] == '-')
        sign = (s[i++] == '+') ? 1 : -1;

    for (n = 0; s[i] >= '0' && s[i] <= '9'; i++)

        n = 10 * n + s[i] - '0';
    return (sign * n);
}
// （windows环境下有原库函数，评测机不一定有）原版本
int atoi(const char *nptr)
{
    return (int)atol(nptr);
}

long atol(const char *nptr)
{
    int c;      /* 当前要转换的字符(一个一个字符转换成数字) */
    long total; /* 当前转换结果 */
    int sign;   /* 标志转换结果是否带负号*/

    /*跳过空格，空格不进行转换*/
    while (isspace((int)(unsigned char)*nptr))
        ++nptr;

    c = (int)(unsigned char)*nptr++; // 获取一个字符准备转换
    sign = c;                        /*保存符号标示*/
    if (c == '-' || c == '+')
        c = (int)(unsigned char)*nptr++; /*跳过'+'、'-'号，不进行转换*/

    total = 0; // 设置转换结果为0

    while (isdigit(c))
    {                                    // 如果字符是数字
        total = 10 * total + (c - '0');  /* 根据ASCII码将字符转换为对应的数字，并且乘10累积到结果 */
        c = (int)(unsigned char)*nptr++; /* 取下一个字符 */
    }

    // 根据符号指示返回是否带负号的结果
    if (sign == '-')
        return -total;
    else
        return total;
}
// 52.1字符串转数字（windows环境下有原库函数，评测机不一定有）
char *itoa(int num, char *str, int radix)
{
    char index[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"; // 索引表
    unsigned unum;                                         // 存放要转换的整数的绝对值,转换的整数可能是负数
    int i = 0, j, k;                                       // i用来指示设置字符串相应位，转换之后i其实就是字符串的长度；转换后顺序是逆序的，有正负的情况，k用来指示调整顺序的开始位置;j用来指示调整顺序时的交换。

    // 获取要转换的整数的绝对值
    if (radix == 10 && num < 0) // 要转换成十进制数并且是负数
    {
        unum = (unsigned)-num; // 将num的绝对值赋给unum
        str[i++] = '-';        // 在字符串最前面设置为'-'号，并且索引加1
    }
    else
        unum = (unsigned)num; // 若是num为正，直接赋值给unum

    // 转换部分，注意转换后是逆序的
    do
    {
        str[i++] = index[unum % (unsigned)radix]; // 取unum的最后一位，并设置为str对应位，指示索引加1
        unum /= radix;                            // unum去掉最后一位

    } while (unum); // 直至unum为0退出循环

    str[i] = '\0'; // 在字符串最后添加'\0'字符，c语言字符串以'\0'结束。

    // 将顺序调整过来
    if (str[0] == '-')
        k = 1; // 如果是负数，符号不用调整，从符号后面开始调整
    else
        k = 0; // 不是负数，全部都要调整

    char temp;                         // 临时变量，交换两个值时用到
    for (j = k; j <= (i - 1) / 2; j++) // 头尾一一对称交换，i其实就是字符串的长度，索引最大值比长度少1
    {
        temp = str[j];               // 头部赋值给临时变量
        str[j] = str[i - 1 + k - j]; // 尾部赋值给头部
        str[i - 1 + k - j] = temp;   // 将临时变量的值(其实就是之前的头部值)赋给尾部
    }

    return str; // 返回转换后的字符串
}
// 53.链表相关

// 54.带括号四则运算*-*-*-*-*-*-*-注意，都会修改输入的字符串！！！
// 整数版本：出现除号/时,以整数相除进行运算,结果仍为整数,例如:5/3结果应为1，而不是像整数小数通吃的系统一样把答案存为1.67
#ifndef NVR_DELIMS
#define NVR_DELIMS " \t\r\n"
#endif

#ifndef NVR_STACK_MAX
#define NVR_STACK_MAX 4096
#endif

/* =========================
   依赖函数
   ========================= */

static int nvrisdelim(char c)
{
    return c != '\0' && strchr(NVR_DELIMS, c) != NULL;
}

static int nvrisalphaorunderscore(char c)
{
    return ((c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z') ||
            c == '_');
}

static int nvrisdigit(char c)
{
    return c >= '0' && c <= '9';
}

static int nvrisvar_body(char c)
{
    return nvrisalphaorunderscore(c) ||
           nvrisdigit(c) ||
           c == '-';
}

/* 单独一个 + - * / 才是二元运算符 */
static int nvrisoperator_token(const char *tok)
{
    if (tok == NULL)
        return 0;

    return tok[0] != '\0' &&
           tok[1] == '\0' &&
           (tok[0] == '+' ||
            tok[0] == '-' ||
            tok[0] == '*' ||
            tok[0] == '/');
}

/*
   数字 token：

   整数：
     123
     -123
     +123

   小数：
     1.23
     -1.23
     +1.23
     .5
     -.5
     1.

   规则：
   - 可有一个前导 + 或 -
   - 最多一个小数点
   - 至少有一个数字
*/
static int nvrisnumber_token(const char *tok)
{
    int i;
    int has_digit;
    int has_dot;

    if (tok == NULL || tok[0] == '\0')
        return 0;

    i = 0;
    has_digit = 0;
    has_dot = 0;

    if (tok[i] == '+' || tok[i] == '-')
    {
        i++;
        if (tok[i] == '\0')
            return 0;
    }

    while (tok[i] != '\0')
    {
        if (nvrisdigit(tok[i]))
        {
            has_digit = 1;
        }
        else if (tok[i] == '.')
        {
            if (has_dot)
                return 0;
            has_dot = 1;
        }
        else
        {
            return 0;
        }

        i++;
    }

    return has_digit;
}

/*
   变量 token：

   x
   xx
   x_x
   x1
   x-y
   -x
   -xx
   -x-x

   规则：
   - 可以有一个前导 -
   - 去掉前导 - 后，第一个字符必须是字母或 _
   - 后续字符可以是字母、数字、_、-
   - 单独的 "-" 不是变量，是运算符
*/
static int nvrisvariable_token(const char *tok)
{
    int i;

    if (tok == NULL || tok[0] == '\0')
        return 0;

    i = 0;

    if (tok[i] == '-')
    {
        i++;
        if (tok[i] == '\0')
            return 0;
    }

    if (!nvrisalphaorunderscore(tok[i]))
        return 0;

    i++;

    while (tok[i] != '\0')
    {
        if (!nvrisvar_body(tok[i]))
            return 0;
        i++;
    }

    return 1;
}

static int nvrisoperand_token(const char *tok)
{
    return nvrisnumber_token(tok) || nvrisvariable_token(tok);
}

static int nvrpriority(char op)
{
    if (op == '*' || op == '/')
        return 2;

    if (op == '+' || op == '-')
        return 1;

    return 0;
}

static char *nvrstrdup(const char *s)
{
    size_t len;
    char *p;

    if (s == NULL)
        return NULL;

    len = strlen(s);
    p = (char *)malloc(len + 1);
    if (p == NULL)
        return NULL;

    memcpy(p, s, len + 1);
    return p;
}

static void nvrfreestack(char **st, int *top)
{
    if (st == NULL || top == NULL)
        return;

    while (*top > 0)
    {
        (*top)--;
        free(st[*top]);
    }
}

static void nvrfreetokens(char **tokens, int count)
{
    int i;

    if (tokens == NULL)
        return;

    for (i = 0; i < count; i++)
        free(tokens[i]);

    free(tokens);
}

/*
   只按 NVR_DELIMS 拆 token。
   不会把 "(a+b)" 拆成 "(", "a", "+", "b", ")"。
   中缀要写成 "( a + b )"。
*/
static int nvrtokenize(const char *expr, char ***out_tokens, int *out_count)
{
    const char *p;
    const char *start;
    char **tokens;
    char **tmp;
    char *tok;
    size_t len;
    int count;
    int cap;
    int newcap;

    if (out_tokens != NULL)
        *out_tokens = NULL;
    if (out_count != NULL)
        *out_count = 0;

    if (expr == NULL || out_tokens == NULL || out_count == NULL)
        return 0;

    cap = 16;
    count = 0;

    tokens = (char **)malloc(sizeof(char *) * cap);
    if (tokens == NULL)
        return 0;

    p = expr;

    while (*p != '\0')
    {
        while (*p != '\0' && nvrisdelim(*p))
            p++;

        if (*p == '\0')
            break;

        start = p;

        while (*p != '\0' && !nvrisdelim(*p))
            p++;

        len = (size_t)(p - start);

        if (count >= NVR_STACK_MAX)
        {
            nvrfreetokens(tokens, count);
            return 0;
        }

        if (count >= cap)
        {
            newcap = cap * 2;
            if (newcap > NVR_STACK_MAX)
                newcap = NVR_STACK_MAX;

            tmp = (char **)realloc(tokens, sizeof(char *) * newcap);
            if (tmp == NULL)
            {
                nvrfreetokens(tokens, count);
                return 0;
            }

            tokens = tmp;
            cap = newcap;
        }

        tok = (char *)malloc(len + 1);
        if (tok == NULL)
        {
            nvrfreetokens(tokens, count);
            return 0;
        }

        memcpy(tok, start, len);
        tok[len] = '\0';

        tokens[count++] = tok;
    }

    *out_tokens = tokens;
    *out_count = count;
    return 1;
}

static char *nvrmake_infix(const char *a, char op, const char *b)
{
    size_t la;
    size_t lb;
    size_t need;
    char *s;

    la = strlen(a);
    lb = strlen(b);

    if (la > ((size_t)-1) - lb - 8)
        return NULL;

    /*
       "( a + b )"

       字符数：
       len(a) + len(b) + 7
       再加 '\0'，所以 malloc len(a) + len(b) + 8
    */
    need = la + lb + 8;

    s = (char *)malloc(need);
    if (s == NULL)
        return NULL;

    sprintf(s, "( %s %c %s )", a, op, b);
    return s;
}

static char *nvrmake_prefix(const char *a, char op, const char *b)
{
    size_t la;
    size_t lb;
    size_t need;
    char *s;

    la = strlen(a);
    lb = strlen(b);

    if (la > ((size_t)-1) - lb - 4)
        return NULL;

    /*
       "+ a b"

       字符数：
       len(a) + len(b) + 3
       再加 '\0'，所以 malloc len(a) + len(b) + 4
    */
    need = la + lb + 4;

    s = (char *)malloc(need);
    if (s == NULL)
        return NULL;

    sprintf(s, "%c %s %s", op, a, b);
    return s;
}

static char *nvrmake_postfix(const char *a, char op, const char *b)
{
    size_t la;
    size_t lb;
    size_t need;
    char *s;

    la = strlen(a);
    lb = strlen(b);

    if (la > ((size_t)-1) - lb - 4)
        return NULL;

    /*
       "a b +"

       字符数：
       len(a) + len(b) + 3
       再加 '\0'，所以 malloc len(a) + len(b) + 4
    */
    need = la + lb + 4;

    s = (char *)malloc(need);
    if (s == NULL)
        return NULL;

    sprintf(s, "%s %s %c", a, b, op);
    return s;
}

static int nvrappend_token(char **out, size_t *len, size_t *cap, const char *tok)
{
    size_t tok_len;
    size_t space_len;
    size_t need;
    size_t newcap;
    char *tmp;

    if (out == NULL || len == NULL || cap == NULL || tok == NULL)
        return 0;

    tok_len = strlen(tok);
    space_len = (*len > 0) ? 1 : 0;

    if (*len > ((size_t)-1) - space_len)
        return 0;

    if (tok_len > ((size_t)-1) - *len - space_len - 1)
        return 0;

    need = *len + space_len + tok_len + 1;

    if (need > *cap)
    {
        newcap = *cap;
        if (newcap == 0)
            newcap = 64;

        while (newcap < need)
        {
            if (newcap > ((size_t)-1) / 2)
                return 0;
            newcap *= 2;
        }

        tmp = (char *)realloc(*out, newcap);
        if (tmp == NULL)
            return 0;

        *out = tmp;
        *cap = newcap;
    }

    if (space_len)
    {
        (*out)[*len] = ' ';
        (*len)++;
    }

    memcpy(*out + *len, tok, tok_len);
    *len += tok_len;
    (*out)[*len] = '\0';

    return 1;
}

static int nvrappend_op(char **out, size_t *len, size_t *cap, char op)
{
    char tmp[2];

    tmp[0] = op;
    tmp[1] = '\0';

    return nvrappend_token(out, len, cap, tmp);
}

/* =========================
   4 个转换函数
   ========================= */

/*
   mtb：中缀转后缀

   输入：
     "a + b * c"
     "( a + b ) * c"

   输出：
     "a b c * +"
     "a b + c *"

   注意：
   - 输入不带 =
   - 输出不带 =
   - 括号必须是独立 token
*/
char *mtb(const char *infix)
{
    char **tokens;
    int count;
    char op_stack[NVR_STACK_MAX];
    int top;
    int i;
    int expect_operand;
    char *out;
    size_t out_len;
    size_t out_cap;

    tokens = NULL;
    count = 0;
    top = 0;
    expect_operand = 1;
    out = NULL;
    out_len = 0;
    out_cap = 64;

    if (!nvrtokenize(infix, &tokens, &count))
        return NULL;

    if (count == 0)
        goto fail;

    out = (char *)malloc(out_cap);
    if (out == NULL)
        goto fail;

    out[0] = '\0';

    for (i = 0; i < count; i++)
    {
        char *tok;

        tok = tokens[i];

        if (nvrisoperand_token(tok))
        {
            if (!expect_operand)
                goto fail;

            if (!nvrappend_token(&out, &out_len, &out_cap, tok))
                goto fail;

            expect_operand = 0;
        }
        else if (strcmp(tok, "(") == 0)
        {
            if (!expect_operand)
                goto fail;

            if (top >= NVR_STACK_MAX)
                goto fail;

            op_stack[top++] = '(';
            expect_operand = 1;
        }
        else if (strcmp(tok, ")") == 0)
        {
            int found_left;

            if (expect_operand)
                goto fail;

            found_left = 0;

            while (top > 0)
            {
                top--;

                if (op_stack[top] == '(')
                {
                    found_left = 1;
                    break;
                }

                if (!nvrappend_op(&out, &out_len, &out_cap, op_stack[top]))
                    goto fail;
            }

            if (!found_left)
                goto fail;

            expect_operand = 0;
        }
        else if (nvrisoperator_token(tok))
        {
            char op;

            if (expect_operand)
                goto fail;

            op = tok[0];

            while (top > 0 &&
                   op_stack[top - 1] != '(' &&
                   nvrpriority(op_stack[top - 1]) >= nvrpriority(op))
            {
                top--;

                if (!nvrappend_op(&out, &out_len, &out_cap, op_stack[top]))
                    goto fail;
            }

            if (top >= NVR_STACK_MAX)
                goto fail;

            op_stack[top++] = op;
            expect_operand = 1;
        }
        else
        {
            goto fail;
        }
    }

    if (expect_operand)
        goto fail;

    while (top > 0)
    {
        top--;

        if (op_stack[top] == '(')
            goto fail;

        if (!nvrappend_op(&out, &out_len, &out_cap, op_stack[top]))
            goto fail;
    }

    nvrfreetokens(tokens, count);
    return out;

fail:
    nvrfreetokens(tokens, count);
    free(out);
    return NULL;
}

/*
   btm：后缀转中缀

   输入：
     "a b c * +"

   输出：
     "( a + ( b * c ) )"

   注意：
   - 输入不带 =
   - 输出不带 =
   - 输出括号不保证最少，但语义正确
*/
char *btm(const char *postfix)
{
    char **tokens;
    int count;
    char *st[NVR_STACK_MAX];
    int top;
    int i;
    char *ret;

    tokens = NULL;
    count = 0;
    top = 0;
    ret = NULL;

    if (!nvrtokenize(postfix, &tokens, &count))
        return NULL;

    if (count == 0)
        goto fail;

    for (i = 0; i < count; i++)
    {
        char *tok;

        tok = tokens[i];

        if (nvrisoperator_token(tok))
        {
            char *a;
            char *b;
            char *s;

            if (top < 2)
                goto fail;

            b = st[--top];
            a = st[--top];

            s = nvrmake_infix(a, tok[0], b);

            free(a);
            free(b);

            if (s == NULL)
                goto fail;

            if (top >= NVR_STACK_MAX)
            {
                free(s);
                goto fail;
            }

            st[top++] = s;
        }
        else if (nvrisoperand_token(tok))
        {
            char *s;

            if (top >= NVR_STACK_MAX)
                goto fail;

            s = nvrstrdup(tok);
            if (s == NULL)
                goto fail;

            st[top++] = s;
        }
        else
        {
            goto fail;
        }
    }

    if (top != 1)
        goto fail;

    ret = st[0];
    top = 0;

    nvrfreetokens(tokens, count);
    return ret;

fail:
    nvrfreestack(st, &top);
    nvrfreetokens(tokens, count);
    return NULL;
}

/*
   ftb：前缀转后缀

   输入：
     "+ a * b c"

   输出：
     "a b c * +"

   注意：
   - 输入不带 =
   - 输出不带 =
*/
char *ftb(const char *prefix)
{
    char **tokens;
    int count;
    char *st[NVR_STACK_MAX];
    int top;
    int i;
    char *ret;

    tokens = NULL;
    count = 0;
    top = 0;
    ret = NULL;

    if (!nvrtokenize(prefix, &tokens, &count))
        return NULL;

    if (count == 0)
        goto fail;

    for (i = count - 1; i >= 0; i--)
    {
        char *tok;

        tok = tokens[i];

        if (nvrisoperator_token(tok))
        {
            char *a;
            char *b;
            char *s;

            if (top < 2)
                goto fail;

            /*
               前缀从右向左扫描：

               "+ a b"

               先压 b，再压 a。
               遇到 + 时，先弹出的是左操作数 a，
               再弹出的是右操作数 b。
            */
            a = st[--top];
            b = st[--top];

            s = nvrmake_postfix(a, tok[0], b);

            free(a);
            free(b);

            if (s == NULL)
                goto fail;

            if (top >= NVR_STACK_MAX)
            {
                free(s);
                goto fail;
            }

            st[top++] = s;
        }
        else if (nvrisoperand_token(tok))
        {
            char *s;

            if (top >= NVR_STACK_MAX)
                goto fail;

            s = nvrstrdup(tok);
            if (s == NULL)
                goto fail;

            st[top++] = s;
        }
        else
        {
            goto fail;
        }
    }

    if (top != 1)
        goto fail;

    ret = st[0];
    top = 0;

    nvrfreetokens(tokens, count);
    return ret;

fail:
    nvrfreestack(st, &top);
    nvrfreetokens(tokens, count);
    return NULL;
}

/*
   btf：后缀转前缀

   输入：
     "a b c * +"

   输出：
     "+ a * b c"

   注意：
   - 输入不带 =
   - 输出不带 =
*/
char *btf(const char *postfix)
{
    char **tokens;
    int count;
    char *st[NVR_STACK_MAX];
    int top;
    int i;
    char *ret;

    tokens = NULL;
    count = 0;
    top = 0;
    ret = NULL;

    if (!nvrtokenize(postfix, &tokens, &count))
        return NULL;

    if (count == 0)
        goto fail;

    for (i = 0; i < count; i++)
    {
        char *tok;

        tok = tokens[i];

        if (nvrisoperator_token(tok))
        {
            char *a;
            char *b;
            char *s;

            if (top < 2)
                goto fail;

            /*
               后缀从左向右扫描：

               "a b +"

               先压 a，再压 b。
               遇到 + 时，先弹出的是右操作数 b，
               再弹出的是左操作数 a。
            */
            b = st[--top];
            a = st[--top];

            s = nvrmake_prefix(a, tok[0], b);

            free(a);
            free(b);

            if (s == NULL)
                goto fail;

            if (top >= NVR_STACK_MAX)
            {
                free(s);
                goto fail;
            }

            st[top++] = s;
        }
        else if (nvrisoperand_token(tok))
        {
            char *s;

            if (top >= NVR_STACK_MAX)
                goto fail;

            s = nvrstrdup(tok);
            if (s == NULL)
                goto fail;

            st[top++] = s;
        }
        else
        {
            goto fail;
        }
    }

    if (top != 1)
        goto fail;

    ret = st[0];
    top = 0;

    nvrfreetokens(tokens, count);
    return ret;

fail:
    nvrfreestack(st, &top);
    nvrfreetokens(tokens, count);
    return NULL;
}


int answer(char *post, long long *ans)
{
    /*
    API：计算后缀表达式的值

    1. 输入格式
       - post 指向一个后缀表达式，例如：
           12 3 4 * +
       - token 之间用 NVR_DELIMS 分开
       - 表达式不带 =
       - 专门处理 mtb / ftb 等前面函数产生的后缀表达式

    2. 只允许：
       - 整数：
           123
           -123
           +123
       - 运算符：
           + - * /

    3. 不允许：
       - 小数：
           1.2
           .5
           1.
       - 变量：
           x
           a1
           -x
       - 其它非法 token

    4. 输出参数
       - ans：若计算成功，把结果写到 *ans

    5. 返回值
       - 1  ：成功
       - 0  ：表达式不合法
       - -1 ：除数为 0

    6. 说明
       - 使用 long long
       - 除法按 C 语言整数除法处理
       - 函数内部会修改 post，因为使用 strtok 分词
    */

    long long st[NVR_STACK_MAX];
    int top;
    char *p;

    if (post == NULL || ans == NULL)
        return 0;

    top = 0;

    p = strtok(post, NVR_DELIMS);

    while (p != NULL)
    {
        if (nvrisoperator_token(p))
        {
            long long a;
            long long b;
            long long r;

            if (top < 2)
                return 0;

            b = st[--top];
            a = st[--top];

            if (p[0] == '+')
            {
                r = a + b;
            }
            else if (p[0] == '-')
            {
                r = a - b;
            }
            else if (p[0] == '*')
            {
                r = a * b;
            }
            else
            {
                if (b == 0)
                    return -1;

                r = a / b;
            }

            if (top >= NVR_STACK_MAX)
                return 0;

            st[top++] = r;
        }
        else
        {
            int i;
            int has_digit;
            long long sign;
            long long val;

            /*
               这里只接受整数 token：

                 123
                 -123
                 +123

               不接受：
                 +
                 -
                 1.2
                 .5
                 1.
                 x
            */

            i = 0;
            has_digit = 0;
            sign = 1;
            val = 0;

            if (p[i] == '+' || p[i] == '-')
            {
                if (p[i] == '-')
                    sign = -1;

                i++;

                if (p[i] == '\0')
                    return 0;
            }

            while (p[i] != '\0')
            {
                if (!nvrisdigit(p[i]))
                    return 0;

                has_digit = 1;

                /*
                   这里不做溢出保护，行为与普通 long long 运算保持一致。
                */
                val = val * 10 + (long long)(p[i] - '0');

                i++;
            }

            if (!has_digit)
                return 0;

            if (top >= NVR_STACK_MAX)
                return 0;

            st[top++] = val * sign;
        }

        p = strtok(NULL, NVR_DELIMS);
    }

    if (top != 1)
        return 0;

    *ans = st[0];
    return 1;
}


// 方式1：分开调用
// char *rpnResult = rpn(expression);
// strcpy(dest, rpnResult);
// int result = answer(dest);

// 方式2：合并调用
// int result = answer(rpn(expression));

// 小数版本*-**-*-*-*-**-*-*-*-*-特别注意：如果你还想保留原后缀串，要先拷贝一份。
/* 中缀转后缀。
   calc 形如 "1+2*(3+4)="
   合法就返回一个新串（记得 free），失败返回 NULL
*/
/* 如果你真的只想用半角空格分 token，把这里改成 " " */

/* 算后缀表达式。
   postfix 会被 strtok 改掉
   返回 1 表示成功，0 表示表达式非法，-1 表示除零
*/
/*
   answer：计算后缀表达式，小数版本

   输入：
     "1 2 +"
     "5 3 /"
     "1.5 2.5 +"
     "2 .5 *"
     "-1.5 2 +"

   输出：
     通过 ans 返回计算结果。

   返回值：
      1  成功
      0  表达式非法，例如：
           - token 非法
           - 出现变量
           - 操作数数量不对
           - 栈溢出
     -1  除数为 0

   注意：
   - 输入不带 =
   - 只支持数字，不支持变量
   - 会修改输入字符串 post
*/
int answer(char *post, double *ans)
{
    double st[NVR_STACK_MAX];
    int top;
    char *tok;

    if (post == NULL || ans == NULL)
        return 0;

    top = 0;

    tok = strtok(post, NVR_DELIMS);

    while (tok != NULL)
    {
        if (nvrisoperator_token(tok))
        {
            double a;
            double b;
            double c;
            char op;

            if (top < 2)
                return 0;

            b = st[--top];
            a = st[--top];

            op = tok[0];

            if (op == '+')
            {
                c = a + b;
            }
            else if (op == '-')
            {
                c = a - b;
            }
            else if (op == '*')
            {
                c = a * b;
            }
            else if (op == '/')
            {
                if (b == 0.0)
                    return -1;

                c = a / b;
            }
            else
            {
                return 0;
            }

            if (top >= NVR_STACK_MAX)
                return 0;

            st[top++] = c;
        }
        else if (nvrisnumber_token(tok))
        {
            double x;
            char *endptr;

            /*
               nvrisnumber_token 已经检查过格式，
               这里用 strtod 转成 double。
            */
            x = strtod(tok, &endptr);

            if (endptr == tok || *endptr != '\0')
                return 0;

            if (top >= NVR_STACK_MAX)
                return 0;

            st[top++] = x;
        }
        else
        {
            /*
               变量、括号、非法字符都会进这里。
               例如：
                 x
                 a
                 1.2.3
                 abc
                 (
                 )
            */
            return 0;
        }

        tok = strtok(NULL, NVR_DELIMS);
    }

    if (top != 1)
        return 0;

    *ans = st[0];
    return 1;
}
/* 后缀还原成中缀。
   postfix 会被 strtok 改掉
   合法就返回一个新串（记得 free），失败返回 NULL
   括号不保证最少，但一定能算对，结尾会补 '='
*/

// 55.字符串查找替换大全
#include <string.h>
#include <ctype.h>
/*
    字符串匹配 / 替换函数集（考试手写版）

    一、统一约定
    1. mode = 0：区分大小写
       mode = 1：不区分大小写（这里只按 ASCII 英文字母处理）
       其他 mode 值都视为非法参数

    2. 普通字符串匹配类（不含通配符）：
       - pattern / oldstr 不允许为空串 ""
       - findfirst / findlast：
           找到返回下标
           找不到返回 -1
           参数非法返回 -2
       - findall_xxx：
           成功返回匹配个数
           参数非法返回 -1
           pos 数组容量不够返回 -2
       - replace_all：
           成功返回替换次数
           参数非法返回 -1
           dst 空间不够返回 -2

    3. 通配符模式规则（按你刚确认的方案 A）
       - ? 匹配恰好 1 个任意字符
       - 连续多个 ? 合法，例如：
           ?ab    合法
           ab?    合法
           a??b   合法
           ??ab   合法
           ab??   合法
           a???b  合法
       - 但如果整个模式串全是 ?，则非法，例如：
           ?      非法
           ??     非法
           ???    非法
       - * 匹配 1 个或多个任意字符
       - * 不能出现在开头
       - * 不能出现在结尾
       - * 不能连续出现
       - * 不能和 ? 紧挨在一起，即：
           ?* 非法
           *? 非法
       - 本实现按“* 和 ? 不能相邻”处理；
         如果中间隔着普通字符，则允许同一模式里同时出现 * 和 ?
       - * 采用“最短成功匹配优先”

    4. 替换函数说明
       - replace_all 只做普通子串替换，不处理通配符
       - wildcard_replace_no_overlap 做通配符不重叠替换
       - 建议 src 和 dst 不要传同一个数组，否则容易出错
*/

/*==================================================
  辅助函数 1：比较两个字符是否相等
  mode=0 区分大小写
  mode=1 不区分大小写
==================================================*/
static int char_equal(char a, char b, int mode)
{
    if (mode == 0)
        return a == b;
    return tolower((unsigned char)a) == tolower((unsigned char)b);
}

/*==================================================
  辅助函数 2：判断 pat 是否能在 s 的当前位置完整匹配
  这里只用于普通字符串匹配，不含通配符
  返回 1 表示能匹配，返回 0 表示不能匹配
==================================================*/
static int plain_match_at(const char *s, const char *pat, int pat_len, int mode)
{
    int i;
    for (i = 0; i < pat_len; i++)
    {
        if (s[i] == '\0')
            return 0;
        if (!char_equal(s[i], pat[i], mode))
            return 0;
    }
    return 1;
}

/*==================================================
  辅助函数 3：检查通配符模式是否合法
  合法规则：
  1) 模式串不能为空
  2) 整个模式串不能全是 ?
  3) * 不能在开头、不能在结尾
  4) * 不能连续
  5) * 不能和 ? 紧挨着
  返回 1 表示合法，返回 0 表示非法
==================================================*/
static int valid_wild_pattern(const char *pat)
{
    int len, i;
    int all_question = 1;

    if (pat == NULL || pat[0] == '\0')
        return 0;

    len = (int)strlen(pat);

    for (i = 0; i < len; i++)
    {
        if (pat[i] != '?')
            all_question = 0;

        if (pat[i] == '*')
        {
            if (i == 0 || i == len - 1)
                return 0;

            if (pat[i - 1] == '*' || pat[i + 1] == '*')
                return 0;

            if (pat[i - 1] == '?' || pat[i + 1] == '?')
                return 0;
        }
    }

    if (all_question)
        return 0;

    return 1;
}

/*==================================================
  辅助函数 4：从 s 开头开始，按通配符模式 pat 做匹配
  规则：
  - ? 匹配恰好 1 个字符
  - * 匹配 1 个或多个字符
  - * 按最短成功匹配优先

  返回值：
  >=0：表示匹配成功，返回“匹配长度”
   -1：表示匹配失败

  说明：
  这里匹配的是“前缀匹配”，也就是只要求 pat 能匹配 s 的开头一段，
  不要求把 s 整个字符串全部匹配完。
==================================================*/
static int wild_match_prefix(const char *s, const char *pat, int mode)
{
    int sub_len;
    int k;

    if (*pat == '\0')
        return 0;

    if (*s == '\0')
        return -1;

    if (*pat == '?')
    {
        sub_len = wild_match_prefix(s + 1, pat + 1, mode);
        if (sub_len < 0)
            return -1;
        return sub_len + 1;
    }

    if (*pat == '*')
    {
        k = 1; /* * 至少匹配 1 个字符 */
        while (s[k - 1] != '\0')
        {
            sub_len = wild_match_prefix(s + k, pat + 1, mode);
            if (sub_len >= 0)
                return k + sub_len; /* 最短成功匹配优先 */
            k++;
        }
        return -1;
    }

    if (!char_equal(*s, *pat, mode))
        return -1;

    sub_len = wild_match_prefix(s + 1, pat + 1, mode);
    if (sub_len < 0)
        return -1;

    return sub_len + 1;
}

/*==================================================
  函数名：findfirst
  功能：找 pattern 在 src 中第一次出现的位置（普通子串匹配）
  参数：
    src     - 原字符串
    pattern - 待查找子串，不能为空串
    mode    - 0 区分大小写，1 不区分大小写
  返回：
    >=0  第一次出现的下标
    -1   没找到
    -2   参数非法
==================================================*/
int findfirst(const char *src, const char *pattern, int mode)
{
    int n, m, i;

    if (src == NULL || pattern == NULL || pattern[0] == '\0')
        return -2;
    if (mode != 0 && mode != 1)
        return -2;

    n = (int)strlen(src);
    m = (int)strlen(pattern);

    for (i = 0; i <= n - m; i++)
    {
        if (plain_match_at(src + i, pattern, m, mode))
            return i;
    }

    return -1;
}

/*==================================================
  函数名：findlast
  功能：找 pattern 在 src 中最后一次出现的位置（普通子串匹配）
  参数：
    src     - 原字符串
    pattern - 待查找子串，不能为空串
    mode    - 0 区分大小写，1 不区分大小写
  返回：
    >=0  最后一次出现的下标
    -1   没找到
    -2   参数非法
==================================================*/
int findlast(const char *src, const char *pattern, int mode)
{
    int n, m, i;

    if (src == NULL || pattern == NULL || pattern[0] == '\0')
        return -2;
    if (mode != 0 && mode != 1)
        return -2;

    n = (int)strlen(src);
    m = (int)strlen(pattern);

    if (m > n)
        return -1;

    for (i = n - m; i >= 0; i--)
    {
        if (plain_match_at(src + i, pattern, m, mode))
            return i;
    }

    return -1;
}

/*==================================================
  函数名：findall_overlap
  功能：找出 pattern 在 src 中所有“允许重叠”的出现位置
  例：src="ababa", pattern="aba"
      结果位置为 0, 2
  参数：
    src          - 原字符串
    pattern      - 待查找子串，不能为空串
    mode         - 0 区分大小写，1 不区分大小写
    pos          - 存放结果下标的数组
    pos_capacity - pos 数组容量
  返回：
    >=0  匹配个数
    -1   参数非法
    -2   pos 数组容量不够
==================================================*/
int findall_overlap(const char *src, const char *pattern, int mode, int pos[], int pos_capacity)
{
    int n, m, i;
    int count = 0;

    if (src == NULL || pattern == NULL || pattern[0] == '\0')
        return -1;
    if (mode != 0 && mode != 1)
        return -1;
    if (pos_capacity < 0)
        return -1;
    if (pos_capacity > 0 && pos == NULL)
        return -1;

    n = (int)strlen(src);
    m = (int)strlen(pattern);

    for (i = 0; i <= n - m; i++)
    {
        if (plain_match_at(src + i, pattern, m, mode))
        {
            if (count >= pos_capacity)
                return -2;
            if (pos_capacity > 0)
                pos[count] = i;
            count++;
        }
    }

    return count;
}

/*==================================================
  函数名：findall_no_overlap
  功能：找出 pattern 在 src 中所有“不允许重叠”的出现位置
  例：src="ababa", pattern="aba"
      结果只有位置 0
  参数：
    src          - 原字符串
    pattern      - 待查找子串，不能为空串
    mode         - 0 区分大小写，1 不区分大小写
    pos          - 存放结果下标的数组
    pos_capacity - pos 数组容量
  返回：
    >=0  匹配个数
    -1   参数非法
    -2   pos 数组容量不够
==================================================*/
int findall_no_overlap(const char *src, const char *pattern, int mode, int pos[], int pos_capacity)
{
    int n, m, i;
    int count = 0;

    if (src == NULL || pattern == NULL || pattern[0] == '\0')
        return -1;
    if (mode != 0 && mode != 1)
        return -1;
    if (pos_capacity < 0)
        return -1;
    if (pos_capacity > 0 && pos == NULL)
        return -1;

    n = (int)strlen(src);
    m = (int)strlen(pattern);

    i = 0;
    while (i <= n - m)
    {
        if (plain_match_at(src + i, pattern, m, mode))
        {
            if (count >= pos_capacity)
                return -2;
            if (pos_capacity > 0)
                pos[count] = i;
            count++;
            i += m; /* 不允许重叠，直接跳过整个 pattern */
        }
        else
        {
            i++;
        }
    }

    return count;
}

/*==================================================
  函数名：replace_all
  功能：把 src 中所有匹配到的普通子串 oldstr 替换成 newstr
  说明：
    - 这里只做普通替换，不处理通配符
    - 替换采用“不重叠”方式，从左到右扫描
    - mode 只影响“匹配是否成功”，不影响 newstr 的写入内容
  参数：
    src     - 原字符串
    oldstr  - 要替换掉的旧子串，不能为空串
    newstr  - 替换成的新子串，可以为空串（表示删除）
    mode    - 0 区分大小写，1 不区分大小写
    dst     - 输出结果字符串
    dstsize - dst 数组总容量（包含 '\0'）
  返回：
    >=0  替换次数
    -1   参数非法
    -2   dst 空间不够
==================================================*/
int replace_all(const char *src, const char *oldstr, const char *newstr,
                int mode, char *dst, int dstsize)
{
    int i = 0;
    int k = 0;
    int m, t;
    int count = 0;

    if (src == NULL || oldstr == NULL || newstr == NULL || dst == NULL)
        return -1;
    if (oldstr[0] == '\0')
        return -1;
    if (mode != 0 && mode != 1)
        return -1;
    if (dstsize <= 0)
        return -1;

    m = (int)strlen(oldstr);
    t = (int)strlen(newstr);

    while (src[i] != '\0')
    {
        if (plain_match_at(src + i, oldstr, m, mode))
        {
            if (k + t >= dstsize)
                return -2;

            memcpy(dst + k, newstr, t);
            k += t;
            i += m;
            count++;
        }
        else
        {
            if (k + 1 >= dstsize)
                return -2;

            dst[k++] = src[i++];
        }
    }

    dst[k] = '\0';
    return count;
}
/*
    字符串匹配 / 替换函数集（考试手写版）

    一、统一约定
    1. mode = 0：区分大小写
       mode = 1：不区分大小写（这里只按 ASCII 英文字母处理）
       其他 mode 值都视为非法参数

    2. 普通字符串匹配类（不含通配符）：
       - pattern / oldstr 不允许为空串 ""
       - findfirst / findlast：
           找到返回下标
           找不到返回 -1
           参数非法返回 -2
       - findall_xxx：
           成功返回匹配个数
           参数非法返回 -1
           pos 数组容量不够返回 -2
       - replace_all：
           成功返回替换次数
           参数非法返回 -1
           dst 空间不够返回 -2

    3. 通配符模式规则（按你刚确认的方案 A）
       - ? 匹配恰好 1 个任意字符
       - 连续多个 ? 合法，例如：
           ?ab    合法
           ab?    合法
           a??b   合法
           ??ab   合法
           ab??   合法
           a???b  合法
       - 但如果整个模式串全是 ?，则非法，例如：
           ?      非法
           ??     非法
           ???    非法
       - * 匹配 1 个或多个任意字符
       - * 不能出现在开头
       - * 不能出现在结尾
       - * 不能连续出现
       - * 不能和 ? 紧挨在一起，即：
           ?* 非法
           *? 非法
       - 本实现按“* 和 ? 不能相邻”处理；
         如果中间隔着普通字符，则允许同一模式里同时出现 * 和 ?
       - * 采用“最短成功匹配优先”

    4. 替换函数说明
       - replace_all 只做普通子串替换，不处理通配符
       - wildcard_replace_no_overlap 做通配符不重叠替换
       - 建议 src 和 dst 不要传同一个数组，否则容易出错
*/

/*==================================================
  可配置通配符
  说明：
    1. ONE  表示“匹配任意 1 个字符”
    2. MORE 表示“匹配任意多个字符（可为 0 个）”
    3. 如果想换通配符，只改下面两行再重新编译即可
  例如：
    #define ONE  '#'
    #define MORE '@'
==================================================*/
#define ONE '?'
#define MORE '*'

#if ONE == MORE
#error "ONE and MORE must be different."
#endif

/*==================================================
  内部函数：lower_ascii
  功能：把 ASCII 大写字母转成小写；其他字符原样返回
  参数：
    c - 输入字符
  返回：
    转换后的字符
==================================================*/
static char lower_ascii(char c)
{
    if (c >= 'A' && c <= 'Z')
        return (char)(c - 'A' + 'a');
    return c;
}

/*==================================================
  内部函数：ch_equal_mode
  功能：按 mode 比较两个字符是否相等
  参数：
    a    - 字符 1
    b    - 字符 2
    mode - 0 区分大小写，1 不区分大小写
  返回：
    1 相等
    0 不相等
==================================================*/
static int ch_equal_mode(char a, char b, int mode)
{
    if (mode == 0)
        return a == b;
    return lower_ascii(a) == lower_ascii(b);
}

/*==================================================
  内部函数：validwildpattern
  功能：检查通配符模式串是否合法
  说明：
    为避免“不重叠查找/替换”出现零长度死循环，
    本实现规定：
      1. pattern 不能为空串
      2. pattern 不能整体匹配空串
    因此，像 MORE、MOREMORE 这类“全由 MORE 组成”的模式
    视为非法。
  参数：
    pattern - 通配符模式串
  返回：
    1 合法
    0 非法
==================================================*/
static int validwildpattern(const char *pattern)
{
    int i;
    int has_non_more = 0;

    if (pattern == NULL)
        return 0;
    if (pattern[0] == '\0')
        return 0;

    for (i = 0; pattern[i] != '\0'; i++)
    {
        if (pattern[i] != MORE)
        {
            has_non_more = 1;
            break;
        }
    }

    return has_non_more;
}

/*==================================================
  内部函数：wildmatch_prefix
  功能：判断 pattern 能否从 src 的当前起点开始匹配成功
  说明：
    1. 只做“前缀匹配”，即必须从 src[0] 开始匹配
    2. ONE  匹配任意 1 个字符
    3. MORE 匹配任意多个字符
    4. 对 MORE，采用“最短成功匹配优先”
  参数：
    src     - 当前待匹配的源串位置
    pattern - 当前模式串位置
    mode    - 0 区分大小写，1 不区分大小写
  返回：
    >=0  匹配成功时的匹配长度
    -1   匹配失败
==================================================*/
static int wildmatch_prefix_core(const char *src,
                                 const char *pattern,
                                 const char *pattern_begin,
                                 int mode)
{
    int sub_len;
    int k;

    if (*pattern == '\0')
        return 0;

    if (*pattern == MORE)
    {
        /*
            @ 在模式末尾：直接吞掉 src 后面所有内容
            例如 //@ 可以匹配 // 后所有字符
        */
        if (*(pattern + 1) == '\0')
        {
            return (int)strlen(src);
        }

        /*
            @ 在模式中间：最短成功匹配优先
            例如 //@// 匹配到最近的下一个 //
        */
        for (k = 0;; k++)
        {
            sub_len = wildmatch_prefix_core(src + k,
                                            pattern + 1,
                                            pattern_begin,
                                            mode);
            if (sub_len >= 0)
                return k + sub_len;

            if (src[k] == '\0')
                break;
        }

        return -1;
    }

    if (*pattern == ONE)
    {
        int left_edge = (pattern == pattern_begin);
        int right_edge = (*(pattern + 1) == '\0');

        /*
            ? 在模式开头：允许匹配 0 个字符优先
            例如 ?abc 可以匹配 abc，也可以匹配 xabc
        */
        if (left_edge && !right_edge)
        {
            sub_len = wildmatch_prefix_core(src,
                                            pattern + 1,
                                            pattern_begin,
                                            mode);
            if (sub_len >= 0)
                return sub_len;
        }

        /*
            ? 在边缘，且 src 已经没有字符时，允许匹配 0 个字符
            例如 //? 可以匹配 //
        */
        if (*src == '\0')
        {
            if (left_edge || right_edge)
            {
                return wildmatch_prefix_core(src,
                                             pattern + 1,
                                             pattern_begin,
                                             mode);
            }

            return -1;
        }

        /*
            普通情况：? 匹配 1 个字符
            例如 //? 匹配 //x
        */
        sub_len = wildmatch_prefix_core(src + 1,
                                        pattern + 1,
                                        pattern_begin,
                                        mode);
        if (sub_len < 0)
            return -1;

        return 1 + sub_len;
    }

    if (*src == '\0')
        return -1;

    if (!ch_equal_mode(*src, *pattern, mode))
        return -1;

    sub_len = wildmatch_prefix_core(src + 1,
                                    pattern + 1,
                                    pattern_begin,
                                    mode);
    if (sub_len < 0)
        return -1;

    return 1 + sub_len;
}

static int wildmatch_prefix(const char *src, const char *pattern, int mode)
{
    return wildmatch_prefix_core(src, pattern, pattern, mode);
}

/*==================================================
  函数名：findallwildoverlap
  功能：找出通配符模式 pattern 在 src 中所有“允许重叠”的匹配起点
  通配符规则：
    ONE  匹配任意 1 个字符
    MORE 匹配任意多个字符
    MORE 按“最短成功匹配优先”
  参数：
    src          - 原字符串
    pattern      - 通配符模式串
    mode         - 0 区分大小写，1 不区分大小写
    pos          - 存放结果下标的数组
    pos_capacity - pos 数组容量
  返回：
    >=0  匹配个数
    -1   参数非法
    -2   pos 数组容量不够
==================================================*/
int findallwildoverlap(const char *src, const char *pattern,
                       int mode, int pos[], int pos_capacity)
{
    int i;
    int count = 0;
    int match_len;

    if (src == NULL || pattern == NULL)
        return -1;
    if (mode != 0 && mode != 1)
        return -1;
    if (!validwildpattern(pattern))
        return -1;
    if (pos_capacity < 0)
        return -1;
    if (pos_capacity > 0 && pos == NULL)
        return -1;

    for (i = 0; src[i] != '\0'; i++)
    {
        match_len = wildmatch_prefix(src + i, pattern, mode);
        if (match_len >= 0)
        {
            if (count >= pos_capacity)
                return -2;

            if (pos_capacity > 0)
                pos[count] = i;

            count++;
        }
    }

    return count;
}

/*==================================================
  函数名：findallwildnooverlap
  功能：找出通配符模式 pattern 在 src 中所有“不允许重叠”的匹配起点
  说明：
    1. 一旦某个位置匹配成功，就按该次匹配长度整体跳过
    2. 匹配长度按“最短成功匹配优先”确定
    3. 本实现禁止 pattern 整体匹配空串，以避免死循环
  参数：
    src          - 原字符串
    pattern      - 通配符模式串
    mode         - 0 区分大小写，1 不区分大小写
    pos          - 存放结果下标的数组
    pos_capacity - pos 数组容量
  返回：
    >=0  匹配个数
    -1   参数非法
    -2   pos 数组容量不够
==================================================*/
int findallwildnooverlap(const char *src, const char *pattern,
                         int mode, int pos[], int pos_capacity)
{
    int i = 0;
    int count = 0;
    int match_len;

    if (src == NULL || pattern == NULL)
        return -1;
    if (mode != 0 && mode != 1)
        return -1;
    if (!validwildpattern(pattern))
        return -1;
    if (pos_capacity < 0)
        return -1;
    if (pos_capacity > 0 && pos == NULL)
        return -1;

    while (src[i] != '\0')
    {
        match_len = wildmatch_prefix(src + i, pattern, mode);
        if (match_len >= 0)
        {
            if (count >= pos_capacity)
                return -2;

            if (pos_capacity > 0)
                pos[count] = i;

            count++;
            i += match_len; /* 不允许重叠，跳过本次匹配段 */
        }
        else
        {
            i++;
        }
    }

    return count;
}

/*==================================================
  函数名：wildcardreplacenooverlap
  功能：按通配符模式 pattern 匹配 src，并做“不重叠替换”
  说明：
    1. 匹配规则使用 ONE 和 MORE
    2. MORE 按“最短成功匹配优先”
    3. 每次匹配成功后，用 newstr 替换整段匹配内容
    4. 然后继续向后扫描，不允许重叠
    5. mode 只影响“是否匹配成功”，不影响 newstr 的写入内容
    6. 本实现禁止 pattern 整体匹配空串，以避免死循环
  参数：
    src     - 原字符串
    pattern - 通配符模式串
    newstr  - 替换成的新字符串，可以为空串
    mode    - 0 区分大小写，1 不区分大小写
    dst     - 输出结果字符串
    dstsize - dst 数组总容量（包含 '\0'）
  返回：
    >=0  替换次数
    -1   参数非法
    -2   dst 空间不够
==================================================*/
int wildcardreplacenooverlap(const char *src, const char *pattern,
                             const char *newstr, int mode,
                             char *dst, int dstsize)
{
    int i = 0;
    int k = 0;
    int newlen;
    int count = 0;
    int match_len;

    if (src == NULL || pattern == NULL || newstr == NULL || dst == NULL)
        return -1;
    if (mode != 0 && mode != 1)
        return -1;
    if (!validwildpattern(pattern))
        return -1;
    if (dstsize <= 0)
        return -1;

    newlen = (int)strlen(newstr);

    while (src[i] != '\0')
    {
        match_len = wildmatch_prefix(src + i, pattern, mode);
        if (match_len >= 0)
        {
            if (k + newlen >= dstsize)
                return -2;

            memcpy(dst + k, newstr, (size_t)newlen);
            k += newlen;
            i += match_len;
            count++;
        }
        else
        {
            if (k + 1 >= dstsize)
                return -2;

            dst[k++] = src[i++];
        }
    }

    dst[k] = '\0';
    return count;
}
/*
API:
    int replace(const char *src, char **dst,
                char *olds[], char *news[],
                int count, int mode);

功能:
    对 src 做多模式字面串替换，结果由函数内部 malloc 到 *dst。
    不原地替换，不修改 src / olds / news 内容。

参数:
    src   : 输入字符串，不能为 NULL
    dst   : 输出字符串地址。要求:
            1) dst 本身不能为 NULL
            2) *dst 必须为 NULL
            函数成功后 *dst 指向新分配的结果串，调用者负责 free(*dst)
    olds  : 旧串数组，olds[i] 不能为 NULL，且不能是空串 ""
    news  : 新串数组，news[i] 不能为 NULL；可以为 ""，表示删除
    count : 模式个数，count >= 0
    mode  : 0 = 区分大小写
            1 = 仅 ASCII 字母不区分大小写

规则:
    1) 从左到右一遍扫描 src
    2) 在某一位置如果多个 olds 同时匹配:
       - 先选匹配长度最长的
       - 若长度相同，选下标最小的
    3) 在当前 mode 下，若存在重复/冲突 olds，直接报错，不做替换
       例如:
         mode=1: "ab" 和 "AB" 冲突
         mode=0: "AB" 和 "AB" 冲突
    4) news[i] 允许为空串，表示删掉匹配片段

返回值:
    >= 0 : 实际替换次数
    < 0  : 错误码

错误码:
    -1 : 参数错误
    -2 : mode 非法
    -3 : olds[i] 为空串
    -4 : olds 在当前 mode 下存在冲突/重复
    -5 : 内存分配失败
    -6 : 长度溢出
*/
#define REPLACE_ERR_ARG -1
#define REPLACE_ERR_MODE -2
#define REPLACE_ERR_EMPTY_OLD -3
#define REPLACE_ERR_CONFLICT -4
#define REPLACE_ERR_ALLOC -5
#define REPLACE_ERR_OVERFLOW -6

static int ensure_capacity(char **buf, size_t *cap, size_t need)
{
    size_t newcap;
    char *tmp;

    if (need <= *cap)
    {
        return 0;
    }

    newcap = (*cap == 0) ? 16 : *cap;

    while (newcap < need)
    {
        if (newcap > (size_t)-1 / 2)
        {
            newcap = need;
            break;
        }
        newcap *= 2;
    }

    if (newcap < need)
    {
        return REPLACE_ERR_OVERFLOW;
    }

    tmp = (char *)realloc(*buf, newcap);
    if (tmp == NULL)
    {
        return REPLACE_ERR_ALLOC;
    }

    *buf = tmp;
    *cap = newcap;
    return 0;
}

int replace(const char *src, char **dst, char *olds[], char *news[], int count, int mode)
{
    int i, j;
    int match;
    int best;
    int ret;
    int replace_times;
    size_t k;
    size_t p;
    size_t src_len;
    size_t out_len;
    size_t cap;
    size_t need;
    size_t old_len;
    size_t new_len;
    size_t best_len;
    char *out;
    char a, b;

    if (src == NULL || dst == NULL)
    {
        return REPLACE_ERR_ARG;
    }
    if (*dst != NULL)
    {
        return REPLACE_ERR_ARG;
    }
    if (count < 0)
    {
        return REPLACE_ERR_ARG;
    }
    if (mode != 0 && mode != 1)
    {
        return REPLACE_ERR_MODE;
    }
    if (count > 0 && (olds == NULL || news == NULL))
    {
        return REPLACE_ERR_ARG;
    }

    /* 检查 olds/news 合法性 */
    for (i = 0; i < count; i++)
    {
        if (olds[i] == NULL || olds[i][0] == '\0')
        {
            return REPLACE_ERR_EMPTY_OLD;
        }
        if (news[i] == NULL)
        {
            return REPLACE_ERR_ARG;
        }
    }

    /* 检查冲突：
       mode=0: 完全相同算冲突
       mode=1: 忽略 ASCII 大小写后相同算冲突
    */
    for (i = 0; i < count; i++)
    {
        for (j = i + 1; j < count; j++)
        {
            old_len = strlen(olds[i]);
            if (old_len != strlen(olds[j]))
            {
                continue;
            }

            match = 1;
            for (k = 0; k < old_len; k++)
            {
                a = olds[i][k];
                b = olds[j][k];

                if (mode == 1)
                {
                    if (a >= 'A' && a <= 'Z')
                        a = (char)(a - 'A' + 'a');
                    if (b >= 'A' && b <= 'Z')
                        b = (char)(b - 'A' + 'a');
                }

                if (a != b)
                {
                    match = 0;
                    break;
                }
            }

            if (match)
            {
                return REPLACE_ERR_CONFLICT;
            }
        }
    }

    src_len = strlen(src);
    if (src_len > (size_t)-1 - 1)
    {
        return REPLACE_ERR_OVERFLOW;
    }

    cap = src_len + 1;
    out = (char *)malloc(cap);
    if (out == NULL)
    {
        return REPLACE_ERR_ALLOC;
    }

    out_len = 0;
    replace_times = 0;
    p = 0;

    while (p < src_len)
    {
        best = -1;
        best_len = 0;

        /* 找当前位置最优匹配：
           1. 最长匹配优先
           2. 长度相同则下标小的优先
        */
        for (i = 0; i < count; i++)
        {
            old_len = strlen(olds[i]);

            if (old_len == 0)
            {
                continue;
            }
            if (old_len > src_len - p)
            {
                continue;
            }

            match = 1;
            for (k = 0; k < old_len; k++)
            {
                a = src[p + k];
                b = olds[i][k];

                if (mode == 1)
                {
                    if (a >= 'A' && a <= 'Z')
                        a = (char)(a - 'A' + 'a');
                    if (b >= 'A' && b <= 'Z')
                        b = (char)(b - 'A' + 'a');
                }

                if (a != b)
                {
                    match = 0;
                    break;
                }
            }

            if (match && old_len > best_len)
            {
                best = i;
                best_len = old_len;
            }
        }

        if (best >= 0)
        {
            new_len = strlen(news[best]);

            if (out_len > (size_t)-1 - new_len - 1)
            {
                free(out);
                return REPLACE_ERR_OVERFLOW;
            }

            need = out_len + new_len + 1;
            ret = ensure_capacity(&out, &cap, need);
            if (ret < 0)
            {
                free(out);
                return ret;
            }

            if (new_len > 0)
            {
                memcpy(out + out_len, news[best], new_len);
                out_len += new_len;
            }

            p += best_len;
            replace_times++;
        }
        else
        {
            if (out_len > (size_t)-1 - 2)
            {
                free(out);
                return REPLACE_ERR_OVERFLOW;
            }

            need = out_len + 2;
            ret = ensure_capacity(&out, &cap, need);
            if (ret < 0)
            {
                free(out);
                return ret;
            }

            out[out_len++] = src[p++];
        }
    }

    out[out_len] = '\0';
    *dst = out;
    return replace_times;
}

/*
功能：
    对 src 做多模式普通字符串替换（不是通配符版本），结果 malloc 到 *dst。

参数：
    src       : 原字符串
    dst       : 输出字符串地址，进入函数时 *dst 必须为 NULL
    old_cols  : olds 每一行的列数（每个旧串占多少 char）
    new_cols  : news 每一行的列数（每个新串占多少 char）
    olds      : 二维数组拍平后的首地址，例如传 &olds[0][0]
    news      : 二维数组拍平后的首地址，例如传 &news[0][0]
    count     : 模式串个数
    mode      : 0=区分大小写，1=不区分大小写（仅ASCII字母）

规则：
    1) olds[i] 对应替换成 news[i]
    2) 一次扫描完成，替换出的新内容不再继续扫描
    3) 同一位置多个 old 同时匹配时：最长匹配优先；若长度相同，下标小的优先
    4) olds[i] 不能为空串
    5) news[i] 可以为空串，表示删除
    6) mode=1 时，若 olds 中存在“忽略大小写后相同”的串，返回冲突错误
    7) mode=0 时，若 olds 中存在完全相同的串，返回冲突错误
    8) olds/news 每一行都必须在各自行宽内以 '\0' 结尾
    9) count=0 合法，此时仅复制 src 到 *dst

返回：
    >= 0 : 实际替换次数
    <  0 : 错误码
*/
#define REPLACE_ERR_ARG (-1)
#define REPLACE_ERR_MODE (-2)
#define REPLACE_ERR_EMPTY_OLD (-3)
#define REPLACE_ERR_CONFLICT (-4)
#define REPLACE_ERR_ALLOC (-5)
#define REPLACE_ERR_OVERFLOW (-6)

/* 扩容：保证 *buf 至少有 need 字节容量 */
static int ensure_capacity(char **buf, size_t *cap, size_t need)
{
    char *p;
    size_t newcap;

    if (need <= *cap)
    {
        return 0;
    }

    newcap = (*cap == 0) ? 64 : *cap;

    while (newcap < need)
    {
        if (newcap > ((size_t)-1) / 2)
        {
            newcap = need;
            break;
        }
        newcap *= 2;
    }

    p = (char *)realloc(*buf, newcap);
    if (p == NULL)
    {
        return -1;
    }

    *buf = p;
    *cap = newcap;
    return 0;
}

int replace2d(const char *src, char **dst,
              size_t old_cols, size_t new_cols,
              const char *olds, const char *news,
              int count, int mode)
{
    size_t *old_lens;
    size_t *new_lens;
    size_t src_len;
    size_t cap;
    size_t out_len;
    char *out;
    int replace_count;
    int ret;
    size_t i, j, k;

    old_lens = NULL;
    new_lens = NULL;
    out = NULL;
    cap = 0;
    out_len = 0;
    replace_count = 0;
    ret = 0;

    if (src == NULL || dst == NULL || *dst != NULL || count < 0)
    {
        return REPLACE_ERR_ARG;
    }
    if (mode != 0 && mode != 1)
    {
        return REPLACE_ERR_MODE;
    }
    if (count > 0)
    {
        if (olds == NULL || news == NULL || old_cols == 0 || new_cols == 0)
        {
            return REPLACE_ERR_ARG;
        }
    }

    if ((size_t)count > 0)
    {
        if ((size_t)count > ((size_t)-1) / sizeof(size_t))
        {
            return REPLACE_ERR_OVERFLOW;
        }

        old_lens = (size_t *)malloc((size_t)count * sizeof(size_t));
        new_lens = (size_t *)malloc((size_t)count * sizeof(size_t));
        if (old_lens == NULL || new_lens == NULL)
        {
            free(old_lens);
            free(new_lens);
            return REPLACE_ERR_ALLOC;
        }

        /* 计算每行字符串长度，并检查是否在各自行宽内以 '\0' 结束 */
        for (i = 0; i < (size_t)count; ++i)
        {
            const char *oldp = olds + i * old_cols;
            const char *newp = news + i * new_cols;
            size_t len_old = 0;
            size_t len_new = 0;

            while (len_old < old_cols && oldp[len_old] != '\0')
            {
                ++len_old;
            }
            if (len_old == old_cols)
            {
                ret = REPLACE_ERR_ARG;
                goto fail;
            }
            if (len_old == 0)
            {
                ret = REPLACE_ERR_EMPTY_OLD;
                goto fail;
            }

            while (len_new < new_cols && newp[len_new] != '\0')
            {
                ++len_new;
            }
            if (len_new == new_cols)
            {
                ret = REPLACE_ERR_ARG;
                goto fail;
            }

            old_lens[i] = len_old;
            new_lens[i] = len_new;
        }

        /* 检查 olds 是否冲突 */
        for (i = 0; i < (size_t)count; ++i)
        {
            const char *a = olds + i * old_cols;
            for (j = i + 1; j < (size_t)count; ++j)
            {
                const char *b = olds + j * old_cols;

                if (old_lens[i] != old_lens[j])
                {
                    continue;
                }

                for (k = 0; k < old_lens[i]; ++k)
                {
                    char ca = a[k];
                    char cb = b[k];

                    if (mode == 1)
                    {
                        if (ca >= 'A' && ca <= 'Z')
                            ca = (char)(ca - 'A' + 'a');
                        if (cb >= 'A' && cb <= 'Z')
                            cb = (char)(cb - 'A' + 'a');
                    }

                    if (ca != cb)
                    {
                        break;
                    }
                }

                if (k == old_lens[i])
                {
                    ret = REPLACE_ERR_CONFLICT;
                    goto fail;
                }
            }
        }
    }

    src_len = strlen(src);
    cap = (src_len + 1 > 64) ? (src_len + 1) : 64;
    out = (char *)malloc(cap);
    if (out == NULL)
    {
        ret = REPLACE_ERR_ALLOC;
        goto fail;
    }

    i = 0;
    while (i < src_len)
    {
        int best_idx = -1;
        size_t best_len = 0;

        for (j = 0; j < (size_t)count; ++j)
        {
            const char *oldp = olds + j * old_cols;
            size_t len = old_lens[j];

            if (i + len > src_len)
            {
                continue;
            }

            for (k = 0; k < len; ++k)
            {
                char ca = src[i + k];
                char cb = oldp[k];

                if (mode == 1)
                {
                    if (ca >= 'A' && ca <= 'Z')
                        ca = (char)(ca - 'A' + 'a');
                    if (cb >= 'A' && cb <= 'Z')
                        cb = (char)(cb - 'A' + 'a');
                }

                if (ca != cb)
                {
                    break;
                }
            }

            if (k == len)
            {
                if (len > best_len)
                {
                    best_len = len;
                    best_idx = (int)j;
                }
            }
        }

        if (best_idx >= 0)
        {
            const char *newp = news + (size_t)best_idx * new_cols;
            size_t nlen = new_lens[best_idx];

            if (ensure_capacity(&out, &cap, out_len + nlen + 1) != 0)
            {
                ret = REPLACE_ERR_ALLOC;
                goto fail;
            }

            if (nlen > 0)
            {
                memcpy(out + out_len, newp, nlen);
                out_len += nlen;
            }

            i += best_len;
            ++replace_count;
        }
        else
        {
            if (ensure_capacity(&out, &cap, out_len + 2) != 0)
            {
                ret = REPLACE_ERR_ALLOC;
                goto fail;
            }
            out[out_len++] = src[i++];
        }
    }

    out[out_len] = '\0';
    *dst = out;

    free(old_lens);
    free(new_lens);
    return replace_count;

fail:
    free(out);
    free(old_lens);
    free(new_lens);
    return ret;
}
// 56.字符串小工具函数
// 56.1去除首尾空白，原地修改
void trim(char *s)
{
    int i = 0, j = 0;
    int len = strlen(s);

    while (isspace((unsigned char)s[i]))
        i++;

    while (len > i && isspace((unsigned char)s[len - 1]))
        len--;

    while (i < len)
        s[j++] = s[i++];

    s[j] = '\0';
}
// 56.2去除首尾空白+多个空格压缩为1个，原地修改
void squeeze_spaces(char *s)
{
    int i = 0, j = 0;
    int in_space = 1; // 开头当作已经在空白区，这样能去掉前导空白

    while (s[i] != '\0')
    {
        if (isspace((unsigned char)s[i]))
        {
            if (!in_space)
            {
                s[j++] = ' ';
                in_space = 1;
            }
        }
        else
        {
            s[j++] = s[i];
            in_space = 0;
        }
        i++;
    }

    if (j > 0 && s[j - 1] == ' ')
        j--;

    s[j] = '\0';
}
// 56.3string.h库函数妙用
// strtok函数
/*strtok 用来把一个字符串按“分隔符”拆成一段一段的 token。

函数原型：
char *strtok(char *str, const char *delim);
str：第一次传你要切的原字符串
delim：分隔符集合
返回值：当前切出来的那一段字符串首地址；如果没有了，返回 NULL*/
int exps(void)
{
    char authors[] = "Sarah Cohen,James T Hamilton,Fred Turner";
    char *p = strtok(authors, ",");

    while (p != NULL)
    {
        trim(p); // 去首尾空格
        printf("[%s]\n", p);
        p = strtok(NULL, ",");
    }
}
// strtol函数
int y()
{
    char s[] = "2007. Title";
    char *end;
    long y = strtol(s, &end, 10);
    /*结果：

    y = 2007
    *end = '.'
    x 是读出来的数
    end 指向“第一个没被当成数字读进去的字符”
    可以解析单个正负号
    从开头解析，对象前面必须是无或者空格
    long int* read=fr（初始必须赋值，避免野指针）;
    while (*wr != '\0')
    *read = strtol(wr, &wr, 10);
    实现不断读入；

    */
}
/*
### 快速查找表

| 功能 | 函数 | 所属模块 |
|------|------|:--------:|
| 首次出现位置 | `findfirst` | A |
| 末次出现位置 | `findlast` | A |
| 全部位置（允许重叠） | `findall_overlap` | A |
| 全部位置（不允许重叠） | `findall_no_overlap` | A |
| 全部替换（普通子串） | `replace_all` | A |
| 通配符全部位置（允许重叠） | `findallwildoverlap` | B |
| 通配符全部位置（不允许重叠） | `findallwildnooverlap` | B |
| 通配符替换（不允许重叠） | `wildcardreplacenooverlap` | B |
| 多模式替换（`char*[]` 版） | `replace` | C |
| 多模式替换（2D 数组版） | `replace2d` | D |
| 去除首尾空白 | `trim` | E |
| 压缩空格 + 去首尾 | `squeeze_spaces` | E |
*/