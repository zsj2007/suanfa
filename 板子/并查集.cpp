int find(int a)
{
    int root = a;

    // 第一次遍历：找到根节点
    while(fa[root] != root)
        root = fa[root];

    // 第二次遍历：将路径上的节点全部直接连接到根
    while(fa[a] != a)
    {
        int p = fa[a];
        fa[a] = root;
        a = p;
    }

    return root;
}