#include <stdio.h>

long long heap[10000005];
int n;

// ? 修复1：交换指针指向的值
void swap(long long* a, long long *b) {
    long long temp = *a;
    *a = *b;
    *b = temp;
}

// ? 修复2：向下调整加循环
void shift_down(int i) {
    while (i * 2 <= n) {
        int j = i * 2;
        if (j + 1 <= n && heap[j + 1] < heap[j]) {
            j++;
        }
        if (heap[i] <= heap[j]) break;
        swap(&heap[i], &heap[j]);
        i = j;
    }
}

// ? 修复3：建堆用正确的 shift_down
void build_heap() {
    for (int j = n / 2; j >= 1; j--) {
        shift_down(j);
    }
}

// 向上调整（插入时用）
void shift_up(int i) {
    while (i > 1) {
        int parent = i / 2;
        if (heap[i] < heap[parent]) {
            swap(&heap[i], &heap[parent]);
            i = parent;
        } else {
            break;
        }
    }
}

// 插入
void insert(long long x) {
    n++;
    heap[n] = x;
    shift_up(n);
}

// ? 修复4：删除加边界检查
void delete_min() {
    if (n == 0) return;
    heap[1] = heap[n];
    n--;
    shift_down(1);
}

int main() {
    scanf("%d", &n);
    int m=n;
   	long long  sum = 0;
    
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &heap[i]);
    }
    
    // ? 建小顶堆
    build_heap();
    
    for (int i = 0; i < m - 1; i++) {
        long long  tmp = 0;
        tmp += heap[1];
        delete_min();
        tmp += heap[1];
        sum += tmp;
        delete_min(); 
	
        insert(tmp);
    }
    
    printf("%lld", sum);
    return 0;
}

