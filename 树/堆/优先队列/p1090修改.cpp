#include<stdio.h>
int heap[10005];
int n;
void swap(int* a,int *b)
{
	int temp=*b;
	*b=*a;
	*a=temp;
}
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

void insert(int x) {
    n++;
    heap[n] = x;
    shift_up(n);
}
void delete_min() {
    
    heap[1] = heap[n];
    n--;
    shift_down(1);
}

int main()
{
	scanf("%d",&n);
	int i;
	int m=n;
	int sum=0;
	for(i=1;i<=n;i++)
	scanf("%d",&heap[i]);
	
	build_heap();
	for(i=0;i<m-1;i++)
	{
		int tmp=0;
		tmp+=heap[1];
		delete_min();
		tmp+=heap[1];
		delete_min();
		sum+=tmp;
		
	insert(tmp);
	
	}
	printf("%d",sum);
}
