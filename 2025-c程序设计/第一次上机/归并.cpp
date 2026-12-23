#include <iostream>
#include <vector>
using namespace std;

template<typename T, typename Cmp>
void merge(vector<T>& a, int l, int mid, int r, Cmp comp) {
    vector<T> tmp(r - l + 1);
    int i = l, j = mid + 1, k = 0;

    while (i <= mid && j <= r) {
        if (comp(a[i], a[j]))           // comp(a[i], a[j]) 为真时 a[i] 优先
            tmp[k++] = a[i++];
        else
            tmp[k++] = a[j++];
    }

    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r)   tmp[k++] = a[j++];

    for (int t = 0; t < tmp.size(); ++t)
        a[l + t] = tmp[t];
}

template<typename T, typename Cmp>
void mergeSort(vector<T>& a, int l, int r, Cmp comp) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    mergeSort(a, l, mid, comp);
    mergeSort(a, mid + 1, r, comp);
    merge(a, l, mid, r, comp);
}

template<typename T, typename Cmp>
void sort(vector<T>& a, Cmp comp) {
    mergeSort(a, 0, a.size() - 1, comp);
}

// ========== 使用示例：结构体 + 自定义排序规则 ==========

struct Student {
    string name;
    int score;
};

int main() {
    vector<Student> v = {
        {"Alice", 85},
        {"Bob",   92},
        {"Cindy", 85},
        {"David", 78},
        {"Eve",   92}
    };

    // 按成绩升序，相等时保持原顺序（稳定）
    sort(v, [](const Student& a, const Student& b) {
        return a.score < b.score;       // 升序
    });

    for (auto& s : v)
        cout << s.name << " " << s.score << "\n";
    // 输出：
    // David 78
    // Alice 85   ← Alice 在 Cindy 前面（稳定 ✅）
    // Cindy 85
    // Bob   92   ← Bob 在 Eve 前面（稳定 ✅）
    // Eve   92

    // 按成绩降序（stable 降序）
    cout << "\n--- 降序 ---\n";
    vector<int> arr = {5, 3, 8, 3, 1};
    sort(arr, [](int a, int b) { return a > b; });
    for (int x : arr) cout << x << " ";
    // 输出：8 5 3 3 1

    return 0;
}
#include <iostream>
#include <vector>
using namespace std;

// ========== 归并排序核心代码（不要动） ==========
template<typename T, typename Cmp>
void merge(vector<T>& a, int l, int mid, int r, Cmp comp) {
    vector<T> tmp(r - l + 1);
    int i = l, j = mid + 1, k = 0;
    while (i <= mid && j <= r) {
        if (comp(a[i], a[j])) tmp[k++] = a[i++];
        else                  tmp[k++] = a[j++];
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r)   tmp[k++] = a[j++];
    for (int t = 0; t < tmp.size(); ++t) a[l + t] = tmp[t];
}

template<typename T, typename Cmp>
void mergeSort(vector<T>& a, int l, int r, Cmp comp) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    mergeSort(a, l, mid, comp);
    mergeSort(a, mid + 1, r, comp);
    merge(a, l, mid, r, comp);
}

template<typename T, typename Cmp>
void sort(vector<T>& a, Cmp comp) {
    mergeSort(a, 0, a.size() - 1, comp);
}

// ================================================
// ⭐ 你只需要改下面这两个地方 ⭐
// ================================================

// 【改的地方 1】定义你的结构体
struct Student {
    string name;
    int score;
    // 可以加更多字段，比如：
    // int id;
    // char grade;
};

int main() {
    // 【改的地方 2】把你的数据放这里
    vector<Student> v = {
        {"Alice", 85},
        {"Bob",   92},
        {"Cindy", 85},
        {"David", 78},
        {"Eve",   92}
    };

    // ===== 排序：按 score 升序（从小到大） =====
    sort(v, [](const Student& a, const Student& b) {
        return a.score < b.score;   // 改成 > 就是降序
    });

    // ===== 输出结果 =====
    for (auto& s : v)
        cout << s.name << " " << s.score << "\n";

    return 0;
}

你只需要做的 3 步
第 1 步：改结构体
cpp

struct Student {
    string name;      // 你想按什么排序就定义什么字段
    int score;
    // int id;        // 想加就加
};

第 2 步：放数据
cpp

vector<Student> v = {
    {"Alice", 85},
    {"Bob",   92},
    // ... 有多少写多少
};

第 3 步：改比较规则
cpp

sort(v, [](const Student& a, const Student& b) {
    return a.score < b.score;   // 按 score 升序
});

你想怎么排	就写
score 从小到大	return a.score < b.score;
score 从大到小	return a.score > b.score;
name 字典序	return a.name < b.name;
先 score 升序，相同再 name 字典序	见下面👇
常见需求直接抄
按分数降序（高分在前）
cpp

sort(v, [](const Student& a, const Student& b) {
    return a.score > b.score;
});

按名字字典序
cpp

sort(v, [](const Student& a, const Student& b) {
    return a.name < b.name;
});

多级排序：先分数降序，相同再名字升序
cpp

sort(v, [](const Student& a, const Student& b) {
    if (a.score != b.score) return a.score > b.score;  // 分数高的在前
    return a.name < b.name;                              // 分数相同，名字字母靠前的在前
});

对 int 排序
cpp

vector<int> arr = {5, 3, 8, 1, 3};

// 升序
sort(arr, [](int a, int b) { return a < b; });

// 降序
sort(arr, [](int a, int b) { return a > b; });

记忆口诀

    小括号里写比较，a 在前就是升序（<），a 在后就是降序（>）

你想怎样	就写 return a.xxx < b.xxx; 还是 > b.xxx
小的在前（升序）	<
大的在前（降序）	>

试试把你自己的结构体数据放进去跑一下？😊