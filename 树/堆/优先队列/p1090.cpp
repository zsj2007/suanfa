#include<stdio.h>
#include<stdlib.h>
int sum=0;
int num[10000];
int n;
int up(const void*a,const void*b);
int front=0;
int rear;
int main()
{
	scanf("%d",&n);
	int i=0;
	rear=n-1; 
	for(i=0;i<n;i++)
	{
		scanf("%d",&num[i]);
	}
	qsort(num,n,sizeof(int),up);
	while(front<rear)
	{
		int temp=front+1;
		num[temp]=num[front]+num[++front];
		sum=sum+num[temp];
	}
	
	printf("%d",sum);
	
	return 0;
	
 } 
 int up(const void*a,const void*b)
 {
 	int* a1=(int*) a;
 		int* b1=(int* )b;
	 if(*a1>*b1)
	 return 1;
	 else
	 return -1; 
 }//x
 
 
 #include<stdio.h>

// 全局变量
int heap[100005];   // 堆数组，开大一点
int size = 0;       // 当前堆的大小

// 上浮调整（插入时用）
void push(int x) {
    heap[++size] = x;           // 放到末尾
    int i = size;
    while(i > 1 && heap[i] < heap[i/2]) {  // 比父节点小就上浮
        int temp = heap[i];
        heap[i] = heap[i/2];
        heap[i/2] = temp;
        i = i / 2;
    }
}

// 弹出堆顶（返回最小值）
int pop() {
    int ret = heap[1];          // 保存堆顶
    heap[1] = heap[size--];     // 末尾元素移到堆顶
    int i = 1;
    while(i * 2 <= size) {      // 有孩子就继续下沉
        int j = i * 2;          // 左孩子
        // 选更小的孩子
        if(j + 1 <= size && heap[j+1] < heap[j])
            j++;
        // 如果比孩子小，就不用调整了
        if(heap[i] <= heap[j]) 
            break;
        // 交换
        int temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
        i = j;
    }
    return ret;
}

int main() {
    int n;
    scanf("%d", &n);
    
    // 把所有果子插入堆
    int i;
    for(i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        push(x);
    }
    
    int sum = 0;
    
    // 合并 n-1 次
    while(size > 1) {
        // 取出最小的两堆
        int a = pop();
        int b = pop();
        
        // 合并
        int new_pile = a + b;
        sum += new_pile;
        
        // 新堆放回
        push(new_pile);
    }
    
    printf("%d\n", sum);
    
    return 0;
}
