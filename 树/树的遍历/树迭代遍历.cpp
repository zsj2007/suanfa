#include<stdio.h>
#include<stdlib.h>
typedef struct BiTNode{
	int num;
	BiTNode* lchild,rchild;
	
}BiTNode,* BiTree; 
BiTree stack[MAX];
int top=-1;
void PreOrder(BiTree s);
{
	if(s==NULL)
	return ;
	push(s);
	while(!isEmpty())
	{
	
		BiTree tmp=	pop();
		printf("%d",tmp->num);
		if(tmp->rchild!=NULL)
		push(tmp->rchild);
		if(tmp->lchild)
		push(tmp->lchild)
	
	}
	
 } 

void MeOrder(BiTree s)
{
	if(s==NULL)
	return ;
	push(s);
	BiTree tmp=s->lchild;
	while(!isEmpty()||tmp!=NULL)
	while(tmp!=NULL)
	{
		push(tmp);
		tmp=tmp->lchild;
	}
tmp=pop();
	printf("%d",tmp->num);
	tmp=tmp->rchild;
}

// 栈元素：存节点 + 标记
typedef struct
{
    BiTree node;
    int flag;   // 0未访问  1已访问
}StNode;

#define MAXSIZE 100
typedef struct
{
    StNode data[MAXSIZE];
    int top;
}Stack;

// 栈基础操作不变
void InitStack(Stack *s)
{
    s->top = -1;
}
int StackEmpty(Stack *s)
{
    return s->top == -1;
}
int Push(Stack *s, BiTree t, int f)
{
    if(s->top >= MAXSIZE-1) return 0;
    s->data[++s->top].node = t;
    s->data[s->top].flag = f;
    return 1;
}
int Pop(Stack *s, BiTree *t, int *f)
{
    if(StackEmpty(s)) return 0;
    *t = s->data[s->top].node;
    *f = s->data[s->top].flag;
    s->top--;
    return 1;
}

// 后序迭代遍历
void PostOrderIter(BiTree root)
{
    if(root == NULL) return;
    Stack s;
    InitStack(&s);
    
    // 根节点先入栈，标记0未访问
    Push(&s, root, 0);

    while(!StackEmpty(&s))
    {
        BiTree cur;
        int flag;
        Pop(&s, &cur, &flag);

        if(flag == 0)
        {
            // 没访问过：重新把自己入栈，标记为已访问
            Push(&s, cur, 1);
            // 栈后进先出：先压右，再压左
            if(cur->rchild)
                Push(&s, cur->rchild, 0);
            if(cur->lchild)
                Push(&s, cur->lchild, 0);
        }
        else
        {
            // 已访问过：左右都处理完了，直接打印根
            printf("%d ", cur->data);
        }
    }
}
思路原理
后序：左 → 右 → 根
迭代不好直接一路走，用经典思路：
用一个标记栈，记录节点有没有被访问过
没访问过：重新入栈（标记已访问），再先压右、再压左
已访问过：直接打印
核心逻辑一句话
弹出 flag=0：说明左右还没遍历
把自己重新压回去，改成 flag=1
先压右孩子、再压左孩子（栈后进先出，保证左先处理）
弹出 flag=1：左右都搞定了，直接输出当前节点
完美符合：左 → 右 → 根
配合你那棵三层树，极简走一遍逻辑
入栈顺序技巧：
没访问过 → 回压自己 (1) → 压右 → 压左
最后弹出打印顺序自然就是：左 右 根
跑出来结果就是：
4 5 2 6 7 3 1
总结三种迭代口诀
前序：弹出就打印 → 先压右、后压左
中序：一路左到底入栈 → 出栈打印 → 走右
后序：flag 标记，0 回压自己 + 压右左，1 直接打印
int main()
{
    printf("前序输入建树，空节点-1：\n");
    BiTree root = CreateTree();

    printf("前序迭代遍历：");
    PreOrderIter(root);
    printf("\n");

    printf("中序迭代遍历：");
    InOrderIter(root);
    printf("\n");

    return 0;
}
