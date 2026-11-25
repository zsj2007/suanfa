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
void PreOrder(BiTree T)
{
    // 递归出口：空树直接返回
    if(T == NULL)
        return;

    // =====================
    // 在这里你自己写前序遍历核心
    // 前序规则：根 -> 左 -> 右
    else{
    	printf("%d ",T->data);
    	PreOrder(T->lchild);
    	PreOrder(T->rchild);
	} }
// 层序遍历：按一层一层输出
BiTree LevelOrder()
{
	
	
    
    Queue q;
    InitQueue(&q);
    // 根节点先入队
    int w;
    scanf("%d",&w);
    BiTree root; 
    if(w==-1)
    return NULL;
    else
    {
	 root=(BiTree)malloc(sizeof(BiTNode)); 
	root->data=w;
	root->lchild=NULL;
	root->rchild=NULL;
    EnQueue(&q, root);}
    

    // 只要队列不为空就循环
    while(!IsEmpty(&q))
    {
        BiTree cur;
        DeQueue(&q, &cur);
		
		if(cur!=NULL)
		{
			
		
			int tmp,temp;
			scanf("%d",&tmp);
			scanf("%d",&temp);
			if(tmp==-1)
			{
				cur->lchild=NULL;
			}
			else
			{
				BiTree b=(BiTree)malloc(sizeof(BiTNode)); 
				b->data=tmp;
				b->lchild=NULL;
				b->rchild=NULL;
				cur->lchild=b; 
			}
			if(temp==-1)
			{
				cur->rchild=NULL;
			}
			else
			{
			BiTree b=(BiTree)malloc(sizeof(BiTNode)); 
				b->data=temp;
					b->lchild=NULL;
				b->rchild=NULL;
				cur->rchild=b;
			}
			
			if(cur->lchild != NULL)
    EnQueue(&q, cur->lchild);

if(cur->rchild != NULL)
    EnQueue(&q, cur->rchild);}
			else
			continue;}
		
        // ========= 你在这里写核心逻辑 =========
        // 1. 访问当前节点：打印 cur->data
        // 2. 有左孩子，左孩子入队
        // 3. 有右孩子，右孩子入队



        // ======================================
    
    return root;
}

int main()
{
    printf("前序输入建树，空节点-1：\n");
    BiTree root = LevelOrder();
    printf("层序遍历结果：");
    PreOrder(root);
    return 0;
}
