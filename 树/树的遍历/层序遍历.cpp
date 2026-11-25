#include <stdio.h>
#include <stdlib.h>

// 二叉树节点
typedef struct BiTNode
{
    int data;
    struct BiTNode *lchild, *rchild;
}BiTNode, *BiTree;

#define MAXSIZE 100

// 队列存 树节点指针
typedef struct
{
    BiTree data[MAXSIZE];
    int front, rear,count;
}Queue;

// 初始化队列
void InitQueue(Queue *q)
{
    q->front = q->rear = 0;
}

// 判断队空
int IsEmpty(Queue* q)
{
    return q->front == q->rear;
}
int IsFull(Queue* q)
{
	return q->count==MAXSIZE; 
}

// 入队
int EnQueue(Queue *q, BiTree t)
{
    if(IsFull(q))
        return 0;
    q->data[q->rear] = t;
    q->rear = (q->rear + 1) % MAXSIZE;
    return 1;
}

// 出队
int DeQueue(Queue *q, BiTree *t)
{
    if(IsEmpty(q))
        return 0;
    *t = q->data[q->front];
    q->front = (q->front + 1) % MAXSIZE;
    return 1;
}

BiTree CreateTree()
{
    int val;
    scanf("%d", &val);
    if(val == -1)
        return NULL;
    BiTree T = (BiTree)malloc(sizeof(BiTNode));
    T->data = val;
    T->lchild = CreateTree();
    T->rchild = CreateTree();
    return T;
}

// 层序遍历：按一层一层输出
void LevelOrder(BiTree root)
{
    if(root == NULL)
        return;

    Queue q;
    InitQueue(&q);
    // 根节点先入队
    EnQueue(&q, root);

    // 只要队列不为空就循环
    while(!IsEmpty(&q))
    {
        BiTree cur;
        DeQueue(&q, &cur);
		if(cur!=NULL)
		{
			printf("%d",cur->data);
			EnQueue(&q,cur->lchild);
			EnQueue(&q,cur->rchild);
		}
        // ========= 你在这里写核心逻辑 =========
        // 1. 访问当前节点：打印 cur->data
        // 2. 有左孩子，左孩子入队
        // 3. 有右孩子，右孩子入队



        // ======================================
    }
}

int main()
{
    printf("前序输入建树，空节点-1：\n");
    BiTree root = CreateTree();
    printf("层序遍历结果：");
    LevelOrder(root);
    return 0;
}
