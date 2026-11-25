#include <stdio.h>
#include <stdlib.h>

long long heap[100005];
int size = 0;

void swap(long long *a, long long *b)
{
    long long temp = *a;
    *a = *b;
    *b = temp;
}

void push(long long x)
{
    heap[++size] = x;
    int i = size;
    while (i>1&&heap[i] > heap[i / 2])
    {
        swap(&heap[i], &heap[i / 2]);
        i /= 2;
    }
}

void pop()
{
    heap[1]=heap[size];
    size--;
    int i=1;
    while (i*2<=size)
    {
        int j=i*2;

        if (j+1<=size&&heap[j+1]>heap[j])
        {
            j++;
        }
        if (heap[i]>= heap[j])
        {
            break;
        }
        swap(&heap[i], &heap[j]);
        i = j;
    }
}

int main()
{
    int n, op;
    long long x;
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%lld", &x);
            push(x);
        }
        else if (op==2)
        {
            pop();
        }
        else if (op==3)
        {
            printf("%lld\n", heap[1]);
        }
    }
    int first = 1;
    while (size>0)
    {
        if (!first)
        {
            printf(" ");
        }

        printf("%lld", heap[1]);
        first = 0;
        pop();
    }
    printf("\n");
    return 0;
}