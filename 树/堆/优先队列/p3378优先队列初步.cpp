#include <stdio.h>

#define MAXN 1000010
#define INF 0x3f3f3f3f
int heap[MAXN];  // 堆数组（从索引1开始）
int n;           // 堆大小

// 交换两个数
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 向下调整（核心操作）
// 将节点 i 向下调整，使其满足堆性质
void heapify(int i) {
    while (i * 2 <= n) {  // 有左孩子
        int j = i * 2;     // 左孩子
        
        // 选左右孩子中较大的
        if (j + 1 <= n && heap[j + 1] > heap[j]) {
            j++;  // 右孩子更大
        }
        
        // 如果当前节点已经最大，停止调整
        if (heap[i] >= heap[j]) break;
        
        // 交换并继续向下
        swap(&heap[i], &heap[j]);
        i = j;
    }
}

// 建堆
void build_heap() {
    // 从最后一个非叶子节点开始调整
    for (int i = n / 2; i >= 1; i--) {
        heapify(i);
    }
}

// 堆排序主函数
void heap_sort() {
    build_heap();  // 1. 建堆    
    // 2. 排序
    int size = n;
    while (size > 1) {
        swap(&heap[1], &heap[size]);  // 交换堆顶和末尾
        size--;                        // 堆大小减1
        n = size;
        heapify(1);                   // 重新调整堆顶
    }
    n = size;  // 恢复 n
}

int main() {
    // 读入数据（从索引1开始）
    int op;
    int m;
    int k=0; 
    scanf("%d",&m);
    for(int j=0;j<m;j++)
    {
    	
	scanf("%d",&op);
	if(op==1) 
    {
    	k++;
    	
	scanf("%d", &heap[k]);
	n=k;
	heap_sort();
	}
	if(op==2)
	{
	if(k>=1)
	printf("%d\n",heap[1]);
	else
	printf("0\n");}
	if(op==3)
	{
	heap[1]=INF;
	n=k;
	heap_sort();
	if(k>0)
	k--;	
	}
}
   
    
    return 0;
}
//一个堆应该时时刻刻满足其性质，即保证父节点对子节点的单调，这使得在做交换
//堆顶堆滴元素之后，必须要循环下移
//同理，在维护优先队列的时候，循环移动确保堆性质也是必要的 
