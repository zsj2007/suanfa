#include <stdio.h>
#include <stdlib.h>

// 1. 定义二叉树节点
typedef struct BiTNode
{
    int data;
    struct BiTNode *lchild, *rchild;
}BiTNode, *BiTree;

// 2. 递归创建二叉树 【用户输入数据建树】
// 输入规则：前序输入，-1 表示空节点
BiTree CreateTree()
{
    int val;
    scanf("%d", &val);
    
    // 读到 -1 为空，终止
    if(val == -1)
    {
        return NULL;
    }
    // 申请节点
    BiTree T = (BiTree)malloc(sizeof(BiTNode));
    T->data = val;
    // 递归建左、右子树
    T->lchild = CreateTree();                    
    T->rchild = CreateTree();
    return T;
}

// 3. 前序递归遍历 【框架给你，核心你自己写】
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
	} 
    //中序
	/*
	 PreOrder(T->lchild);
    printf("%d ",T->data);
    PreOrder(T->rchild);*/
    //后序
	/*
	 PreOrder(T->lchild);
	 PreOrder(T->rchild);
	  printf("%d ",T->data);*/
    // =====================
}

int main()
{
    printf("请输入二叉树节点，前序输入，空节点用 -1 代替：\n");
    BiTree root = CreateTree();

    printf("前序遍历结果：");
    PreOrder(root);

    return 0;
}
