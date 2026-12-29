#include <stdio.h>

#define N 100005

typedef struct {
    int x;
    int y;
} Node;

// 比较函数指针
typedef int (*Cmp)(Node, Node);

// 大根堆：x 越大优先级越高，x 相同时 y 越大越优先
int cmpMax(Node a, Node b) {
    if (a.x != b.x)
        return a.x > b.x;
    return a.y > b.y;
}

// 小根堆：x 越小优先级越高，x 相同时 y 越小越优先
int cmpMin(Node a, Node b) {
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}

void swap(Node *a, Node *b) {
    Node t = *a;
    *a = *b;
    *b = t;
}

/* ==================== 堆的基本操作 ==================== */

// 上浮
void up(Node a[], int i, Cmp cmp) {
    while (i > 1 && cmp(a[i], a[i / 2])) {
        swap(&a[i], &a[i / 2]);
        i /= 2;
    }
}

// 下沉
void down(Node a[], int n, int i, Cmp cmp) {
    while (i * 2 <= n) {
        int j = i * 2;

        // 选择优先级更高的子节点
        if (j + 1 <= n && cmp(a[j + 1], a[j]))
            j++;

        if (!cmp(a[j], a[i]))
            break;

        swap(&a[i], &a[j]);
        i = j;
    }
}

// O(n) 建堆
void buildHeap(Node a[], int n, Cmp cmp) {
    for (int i = n / 2; i >= 1; i--)
        down(a, n, i, cmp);
}

/* ==================== 优先队列 ==================== */

typedef struct {
    Node a[N];
    int sz;
    Cmp cmp;
} PriorityQueue;

// 初始化
void init(PriorityQueue *q, Cmp cmp) {
    q->sz = 0;
    q->cmp = cmp;
}

// 插入元素
void push(PriorityQueue *q, Node x) {
    q->a[++q->sz] = x;
    up(q->a, q->sz, q->cmp);
}

// 删除堆顶
void pop(PriorityQueue *q) {
    q->a[1] = q->a[q->sz--];
    down(q->a, q->sz, 1, q->cmp);
}

// 查询堆顶
Node top(PriorityQueue *q) {
    return q->a[1];
}

// 元素数量
int size(PriorityQueue *q) {
    return q->sz;
}

// 判断是否为空
int empty(PriorityQueue *q) {
    return q->sz == 0;
}

/* ==================== 堆排序 ==================== */

void heapSort(Node a[], int n, Cmp cmp) {
    buildHeap(a, n, cmp);

    for (int i = n; i > 1; i--) {
        swap(&a[1], &a[i]);
        down(a, i - 1, 1, cmp);
    }
}

/* ==================== 使用示例 ==================== */

PriorityQueue maxHeap;
PriorityQueue minHeap;

Node a[N];

int main() {
    int n;
    scanf("%d", &n);

    // 初始化大根堆、小根堆
    init(&maxHeap, cmpMax);
    init(&minHeap, cmpMin);

    for (int i = 1; i <= n; i++) {
        scanf("%d%d", &a[i].x, &a[i].y);

        push(&maxHeap, a[i]);
        push(&minHeap, a[i]);
    }

    // 大根堆：从大到小输出
    printf("MaxHeap:\n");

    while (!empty(&maxHeap)) {
        Node t = top(&maxHeap);
        printf("%d %d\n", t.x, t.y);
        pop(&maxHeap);
    }

    // 小根堆：从小到大输出
    printf("MinHeap:\n");

    while (!empty(&minHeap)) {
        Node t = top(&minHeap);
        printf("%d %d\n", t.x, t.y);
        pop(&minHeap);
    }

    // 大根堆排序：升序
    heapSort(a, n, cmpMax);

    printf("Ascending:\n");
    for (int i = 1; i <= n; i++)
        printf("%d %d\n", a[i].x, a[i].y);

    // 小根堆排序：降序
    heapSort(a, n, cmpMin);

    printf("Descending:\n");
    for (int i = 1; i <= n; i++)
        printf("%d %d\n", a[i].x, a[i].y);

    return 0;
}//前两个是优先队列，后两个是排序