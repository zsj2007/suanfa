#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode
{
    int data;
    struct BiTNode *lchild, *rchild;
}BiTNode, *BiTree;

// pre：前序数组  in：中序数组
// pl,pr：前序区间 [pl, pr]
// il,ir：中序区间 [il, ir]
BiTree build(int pre[], int in[], int pl, int pr, int il, int ir)
{
    // 递归终止：区间没元素了
    if(pl > pr || il > ir)
        return NULL;

    // 1. 前序第一个就是根
    int rootVal = pre[pl];
    BiTree root = (BiTree)malloc(sizeof(BiTNode));
    root->data = rootVal;
    root->lchild = NULL;
    root->rchild = NULL;

    // 2. 在中序里找到根的下标 k
    int k;
    for(k = il; k <= ir; k++)
    {
        if(in[k] == rootVal)
            break;
    }

    // 3. 左边元素个数：k - il
    int leftLen = k - il;

    // 4. 递归建左子树、右子树
    // 左子树：前序[pl+1, pl+leftLen]   中序[il, k-1]
    root->lchild = build(pre, in, pl+1, pl+leftLen, il, k-1);

    // 右子树：前序[pl+leftLen+1, pr]   中序[k+1, ir]
    root->rchild = build(pre, in, pl+leftLen+1, pr, k+1, ir);

    return root;
}
void inOrder(BiTree root)
{
    if(!root) return;
    inOrder(root->lchild);
    printf("%d ", root->data);
    inOrder(root->rchild);
}
int main()
{
    int pre[] = {1,2,4,5,3,6,7};
    int in[]  = {4,2,5,1,6,3,7};
    int n = 7;

    BiTree root = build(pre, in, 0, n-1, 0, n-1);
    
    printf("还原后中序遍历：");
    inOrder(root);
    return 0;} 
    手动模拟：前序 + 中序 还原二叉树（一步一步拆区间）
就用这棵三层满二叉树：plaintext        1
      /   \
     2     3
    / \   / \
   4  5  6   7

已知：

前序 pre：[1, 2, 4, 5, 3, 6, 7]
中序 in：  [4, 2, 5, 1, 6, 3, 7]

下标从 0 开始，总长度 n=7

初始调用
build(pre, in, pl=0, pr=6, il=0, ir=6)
第一步

根值：pre[pl] = pre[0] = 1
去中序找 1 的位置：k=4
左子树节点个数：leftLen=k?il=4


中序划分：

左子树中序：[il,k?1]=[0,3] → 4,2,5
右子树中序：[k+1,ir]=[5,6] → 6,3,7


前序划分：左子树前序：[pl+1,pl+leftLen]=[1,4] → 2,4,5右子树前序：[pl+leftLen+1,pr]=[5,6] → 3,6,7


现在：根是 1，左子树由 pre[1~4] + in[0~3] 建；右子树由 pre[5~6] + in[5~6] 建。

递归建左子树：build (1,4, 0,3)
pre：2,4,5  in：4,2,5

根：pre[1] = 2
中序找 2：k=1（在本轮子区间内）
leftLen = 1

分出：

左：4
右：5

于是 2 的左孩子是 4，右孩子是 5。

递归建右子树：build (5,6, 5,6)
pre：3,6,7  in：6,3,7

根：pre[5] = 3
中序找到 3，劈开
左是 6，右是 7

于是 3 的左孩子 6，右孩子 7。

瞬间还原出整棵树plaintext        1
      /   \
     2     3
    / \   / \
   4  5  6   7


万能流程背下来（考试直接默写）

前序区间第一个数 → 当前根
去中序数组找到根的下标 k
计算左子树长度 len=k?il
划分区间：
左子树：前序 [pl+1,pl+len]，中序 [il,k?1]
右子树：前序 [pl+len+1,pr]，中序 [k+1,ir]


左右分别递归建树，挂到根的 lchild、rchild
