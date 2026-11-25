#include <stdio.h>
#include <stdlib.h>

// 二叉树节点
typedef struct BiTNode
{
    int data;
    struct BiTNode *lchild, *rchild;
}BiTNode, *BiTree;
/*2. 递归版 DFS（最简单，就是前序遍历）
DFS 标准思路：
访问当前节点
递归左子树
递归右子树
*/ 
// 标准 DFS 递归写法（等价前序）
void DFS(BiTree root)
{
    // 递归终止条件：空节点直接返回
    if(root == NULL)
        return;

    // 1. 访问当前节点
    printf("%d ", root->data);

    // 2. 深度优先：先往左边一路钻到底
    DFS(root->lchild);

    // 3. 左边走完，再走右边
    DFS(root->rchild);
}

// 前序输入建树 -1 为空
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

int main()
{
    // 三层满二叉树：1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1
    printf("请前序输入建树，空节点输-1：\n");
    BiTree root = CreateTree();

    printf("DFS 遍历结果：");
    DFS(root);
    return 0;
}
