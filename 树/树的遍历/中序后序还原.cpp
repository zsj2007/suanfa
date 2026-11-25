序 + 中序 还原二叉树（C 语言 同套路，只改一处）
先记死顺序：
后序：左 → 右 → 根
中序：左 → 根 → 右
核心区别（就这一点）
前序是区间第一个当根；
后序是区间最后一个当根。
其他：找根位置、算左子树长度、划分区间 完全一样。
完整可直接运行代码
c
运行
#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode
{
    int data;
    struct BiTNode *lchild, *rchild;
}BiTNode, *BiTree;

// post后序数组，in中序数组
// [pl,pr]后序区间  [il,ir]中序区间
BiTree buildByPostIn(int post[], int in[], int pl, int pr, int il, int ir)
{
    if(pl > pr || il > ir)
        return NULL;

    // 唯一区别：后序最后一个是根
    int rootVal = post[pr];
    BiTree root = (BiTree)malloc(sizeof(BiTNode));
    root->data = rootVal;
    root->lchild = root->rchild = NULL;

    // 中序找根位置k
    int k;
    for(k = il; k <= ir; k++)
    {
        if(in[k] == rootVal)
            break;
    }

    // 左子树节点个数
    int leftLen = k - il;

    // 递归建左、右子树
    // 左子树：后序[pl, pl+leftLen-1]   中序[il, k-1]
    root->lchild = buildByPostIn(post, in, pl, pl+leftLen-1, il, k-1);

    // 右子树：后序[pl+leftLen, pr-1]   中序[k+1, ir]
    root->rchild = buildByPostIn(post, in, pl+leftLen, pr-1, k+1, ir);

    return root;
}

// 中序遍历验证
void inOrder(BiTree root)
{
    if(!root) return;
    inOrder(root->lchild);
    printf("%d ", root->data);
    inOrder(root->rchild);
}

int main()
{
    // 还是这棵树
    // 后序：4 5 2 6 7 3 1
    // 中序：4 2 5 1 6 3 7
    int post[] = {4,5,2,6,7,3,1};
    int in[]   = {4,2,5,1,6,3,7};
    int n = 7;

    BiTree root = buildByPostIn(post, in, 0, n-1, 0, n-1);
    printf("后序+中序还原后中序遍历：");
    inOrder(root);

    return 0;
}
输出：
plaintext
后序+中序还原后中序遍历：4 2 5 1 6 3 7
完全正确 ?
帮你对比记忆（一张表搞定）
表格
组合	根的位置	左子树后序区间	右子树后序区间
前序 + 中序	前序 pl	pl+1 ~ pl+len	pl+len+1 ~ pr
后序 + 中序	后序 pr	pl ~ pl+len-1	pl+len ~ pr-1
套路：
抓根 → 中序劈左右
算左子树长度 leftLen = k - il
按长度划分子区间，递归左右
