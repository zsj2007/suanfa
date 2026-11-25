/*[用户层 / 外部业务代码]
  │
  ├── 基础管理
  │    ├── initlist           (无外部依赖，纯赋值)
  │    ├── getlength          (无外部依赖，直接返回 L->len)
  │    ├── printlist_simple   ──> 依赖标准库: printf
  │    └── freelist           ⚠️ 本系统未提供，用户需自行遍历 free
  │
  ├── 基础增删
  │    ├── append             ──> 依赖标准库: malloc
  │    ├── insert             ──> 依赖标准库: malloc
  │    ├── dele               ──> 间接依赖: unlink_and_free_node → free
  │    └── findprev           ⚠️ 本系统未提供，用户需自行遍历
  │
  ├── 高级业务 (依赖用户自定义回调)
  │    ├── specialdel         ──> 依赖: 用户函数 f(), 间接依赖 free
  │    └── smartappend        ──> 依赖: 用户函数 cmp(), 标准库 malloc
  │
  └── 排序子系统
       └── sort               ──> 依赖: 用户函数 cmp()
             │
             └── merge_sort_nodes (static, 递归)
                   ├── split_half        (static, 快慢指针找中点)
                   └── merge_sorted_nodes (static)
                         └── 依赖: 用户函数 cmp()*/
/* =========================================================
 * elemtype 由业务层自己定义。
 * 这里先做前向声明即可，因为本文件只保存/释放 elem 指针，
 * 不访问 elem 内部字段。
 * ========================================================= */
typedef struct _elemtype
{
    //.....;
    ;
} elemtype, *elemtypeptr;


/* =========================================================
 * 双向链表结点
 * elem   : 指向外部数据元素
 * frlink : 后继
 * bklink : 前驱
 * ========================================================= */
typedef struct _node
{
    elemtypeptr elem;
    struct _node *frlink;
    struct _node *bklink;
} node, *nodeptr;

/* =========================================================
 * 链表管理结构
 * first : 头指针
 * tail  : 尾指针
 * len   : 当前结点数
 * ========================================================= */
typedef struct _list
{
    nodeptr first;
    nodeptr tail;
    int len;
} list, *listptr;


/* =========================================================
 * 内部辅助函数：判断结点 p 是否属于链表 L
 * 返回：
 *   1 -> 属于
 *   0 -> 不属于 / 参数非法
 * 时间复杂度：O(n)
 * ========================================================= */
static int node_belongs_to_list(listptr L, nodeptr p)
{
    nodeptr cur;

    if (L == NULL || p == NULL)
        return 0;

    for (cur = L->first; cur != NULL; cur = cur->frlink)
    {
        if (cur == p)
            return 1;
    }

    return 0;
}


/* =========================================================
 * 内部辅助函数：把结点 x 从链表 L 中摘掉并释放
 * 说明：
 *   1) 会 free(x->elem) 和 free(x)
 *   2) 会维护 first / tail / len
 *   3) 调用者需保证 x 一定属于 L
 * ========================================================= */
static void unlink_and_free_node(listptr L, nodeptr x)
{
    if (L == NULL || x == NULL)
        return;

    if (x->bklink != NULL)
        x->bklink->frlink = x->frlink;
    else
        L->first = x->frlink;

    if (x->frlink != NULL)
        x->frlink->bklink = x->bklink;
    else
        L->tail = x->bklink;

    free(x->elem);
    free(x);

    L->len--;

    if (L->len == 0)
    {
        L->first = NULL;
        L->tail = NULL;
    }
}


/* =========================================================
 * 函数名：initlist
 * 功能：初始化一条链表
 * 参数：
 *   L —— 指向链表管理结构的指针
 * 返回值：无
 * 说明：
 *   初始化后：
 *     first = NULL
 *     tail  = NULL
 *     len   = 0
 * ========================================================= */
void initlist(listptr L)
{
    if (L == NULL)
        return;

    L->first = NULL;
    L->tail = NULL;
    L->len = 0;
}


/* =========================================================
 * 函数名：append
 * 功能：把一个元素指针 ty 作为新结点追加到链表尾部
 * 参数：
 *   L  —— 要操作的链表
 *   ty —— 指向一个 elemtype 的指针
 * 返回值：
 *   成功：返回新结点指针
 *   失败：返回 NULL
 * 说明：
 *   1) 不管链表是否为空，都可以直接调用
 *   2) 本函数只负责“把 ty 挂进链表结点”
 *   3) 时间复杂度 O(1)
 * ========================================================= */
nodeptr append(listptr L, elemtypeptr ty)
{
    nodeptr p;

    if (L == NULL || ty == NULL)
        return NULL;

    p = (nodeptr)malloc(sizeof(node));
    if (p == NULL)
        return NULL;

    p->elem = ty;
    p->frlink = NULL;
    p->bklink = L->tail;

    if (L->tail != NULL)
        L->tail->frlink = p;
    else
        L->first = p;

    L->tail = p;
    L->len++;

    return p;
}
void printlist_simple(listptr L)
{
    nodeptr p;

    if (L == NULL) {
        printf("(null)\n");
        return;
    }

    printf("len = %d\n", L->len);

    for (p = L->first; p != NULL; p = p->frlink) {
        elemtypeptr e =p->elem;

        /* ===== 这里按你的业务字段自己改 ===== */
        /* 例如：printf("size=%d\n", e->size); */
        /* 例如：printf("{size=%d, price=%.2f}\n", e->size, e->price); */
    }
}
/*
 * Insert one element into an already sorted doubly linked list.
 *
 * Ordering rule:
 *   cmp(a, b) < 0  => a should appear before b
 *   cmp(a, b) == 0 => a and b are equivalent in ordering
 *   cmp(a, b) > 0  => a should appear after b
 *
 * Precondition:
 *   The list must already be sorted according to the same cmp.
 *
 * mode:
 *   0 => insert at the first legal position
 *        (before the first node x such that cmp(x->elem, ty) >= 0)
 *   1 => insert at the last legal position
 *        (after the last node x such that cmp(x->elem, ty) <= 0)
 *
 * Return:
 *   Pointer to the newly inserted node on success, or NULL on failure.
 *
 * Complexity:
 *   Time  O(n)
 *   Space O(1)
 */
nodeptr smartappend(listptr L,
                    elemtypeptr ty,
                    int (*cmp)(const elemtype *, const elemtype *),
                    int mode)
{
    nodeptr cur, s;

    if (L == NULL || ty == NULL || cmp == NULL)
        return NULL;

    if (mode != 0 && mode != 1)
        return NULL;

    s = (nodeptr)malloc(sizeof(node));
    if (s == NULL)
        return NULL;

    /* 沿用你原来的存储方式：结点直接保存 ty */
    s->elem   = ty;
    s->frlink = NULL;
    s->bklink = NULL;

    /* 空链表 */
    if (L->first == NULL) {
        L->first = s;
        L->tail  = s;
        L->len++;
        return s;
    }

    cur = L->first;

    if (mode == 0) {
        /* 第一个合法位置：跳过所有严格小于 ty 的结点 */
        while (cur != NULL && cmp(cur->elem, ty) < 0) {
            cur = cur->frlink;
        }
    } else {
        /* 最后一个合法位置：跳过所有小于等于 ty 的结点 */
        while (cur != NULL && cmp(cur->elem, ty) <= 0) {
            cur = cur->frlink;
        }
    }

    if (cur == NULL) {
        /* 插到表尾 */
        s->bklink = L->tail;
        L->tail->frlink = s;
        L->tail = s;
    } else if (cur->bklink == NULL) {
        /* 插到表头 */
        s->frlink = cur;
        cur->bklink = s;
        L->first = s;
    } else {
        /* 插到中间：cur->bklink 与 cur 之间 */
        s->frlink = cur;
        s->bklink = cur->bklink;
        cur->bklink->frlink = s;
        cur->bklink = s;
    }

    L->len++;
    return s;
}
/* =========================================================
 * 函数名：getlength
 * 功能：返回链表当前长度
 * 参数：
 *   L —— 要查询的链表
 * 返回值：
 *   链表长度（int）
 * 说明：
 *   由于管理结构中维护了 len，因此时间复杂度为 O(1)
 *
 * 这里做了一个防御式处理：
 *   若 L == NULL，则返回 0
 * ========================================================= */
int getlength(listptr L)
{
    if (L == NULL)
        return 0;

    return L->len;
}


/* =========================================================
 * 函数名：specialdel
 * 功能：
 *   按判断函数 f 的标准，删除链表中所有“不符合要求”的结点
 * 参数：
 *   L —— 要操作的链表
 *   f —— 判断函数：
 *        返回 1 -> 保留
 *        返回 0 -> 删除
 * 返回值：无
 * 说明：
 *   1) 自动维护 first / tail / len
 *   2) 被删除结点的 elem 和 node 都会被 free
 *   3) 若删除后链表为空，则 first/tail 置 NULL，len 为 0
 * ========================================================= */
void specialdel(listptr L, int (*f)(elemtypeptr))
{
    nodeptr cur, next;

    if (L == NULL || f == NULL)
        return;

    cur = L->first;
    while (cur != NULL)
    {
        next = cur->frlink;

        if (f(cur->elem) == 0)
            unlink_and_free_node(L, cur);

        cur = next;
    }
}


/* =========================================================
 * 函数名：dele
 * 功能：
 *   删除链表 L 中与结点 p 相关的某个结点
 * 参数：
 *   L    —— 要操作的链表
 *   p    —— 参照结点，要求 p 必须是 L 中某个结点
 *   mode —— 删除模式
 *           0：删除 p 自己
 *           1：删除 p 前面的结点
 *           2：删除 p 后面的结点
 * 返回值：
 *   成功：返回 0
 *   失败：返回 -1
 * 说明：
 *   1) 自动维护 first / tail / len
 *   2) 被删除结点的 elem 和 node 都会被 free
 *   3) p必须保证在链表里面。
 *   4) 若删前驱但 p 无前驱，返回 -1
 *   5) 若删后继但 p 无后继，返回 -1
 *   6) 若 L 为空、L 为 NULL、p 为 NULL、mode 非法，也返回 -1
 * 时间复杂度：
 *   O(1)
 * ========================================================= */
int dele(listptr L, nodeptr p, int mode)
{
    nodeptr target;

    if (L == NULL || p == NULL)
        return -1;

    if (mode != 0 && mode != 1 && mode != 2)
        return -1;

    if (mode == 0)
        target = p;
    else if (mode == 1)
        target = p->bklink;
    else
        target = p->frlink;

    if (target == NULL)
        return -1;

    unlink_and_free_node(L, target);
    return 0;
}


/* =========================================================
 * 函数名：insert
 * 功能：
 *   在结点 p 的前面或后面插入一个新结点，
 *   新结点中挂接的数据元素指针为 q
 * 参数：
 *   L    —— 要操作的链表
 *   p    —— 参照结点（调用者保证 p 是 L 中合法结点）
 *   q    —— 已由外部申请并赋值好的 elemtypeptr
 *   mode —— 插入模式
 *           -1：插到 p 前面
 *            1：插到 p 后面
 * 返回值：
 *   成功：返回 0
 *   失败：返回 -1
 * 说明：
 *   1) q 由外部申请；本函数只负责新建 node 并把 q 挂进去
 *   2) 自动维护 first / tail / len
 *   3) 不再检查 p 是否属于 L，调用者必须保证 p 合法
 *   4) 若 malloc 新结点失败，返回 -1
 *   5) 若 mode 非法，返回 -1
 *   6) 若 L / q 为 NULL，返回 -1
 *   7) 若链表为空，则忽略 p 和 mode，直接插入为首结点
 * 时间复杂度：
 *   O(1)
 * ========================================================= */
int insert(listptr L, nodeptr p, elemtypeptr q, int mode)
{
    nodeptr x;

    if (L == NULL || q == NULL)
        return -1;

    /* 兜底：空链表时直接建立第一个结点 */
    if (L->first == NULL)
    {
        x = (nodeptr)malloc(sizeof(node));
        if (x == NULL)
            return -1;

        x->elem = q;
        x->frlink = NULL;
        x->bklink = NULL;

        L->first = x;
        L->tail = x;
        L->len = 1;
        return 0;
    }

    /* 非空表时，p 必须合法，mode 必须正确 */
    if (p == NULL)
        return -1;

    if (mode != -1 && mode != 1)
        return -1;

    x = (nodeptr)malloc(sizeof(node));
    if (x == NULL)
        return -1;

    x->elem = q;

    if (mode == -1)
    {
        /* 插到 p 前面 */
        x->bklink = p->bklink;
        x->frlink = p;

        if (p->bklink != NULL)
            p->bklink->frlink = x;
        else
            L->first = x;

        p->bklink = x;
    }
    else
    {
        /* 插到 p 后面 */
        x->frlink = p->frlink;
        x->bklink = p;

        if (p->frlink != NULL)
            p->frlink->bklink = x;
        else
            L->tail = x;

        p->frlink = x;
    }

    L->len++;
    return 0;
}


/* =========================================================
 * 下面是 sort 的内部辅助函数
 * 采用“归并排序”，稳定，适合链表
 * ========================================================= */

/* 把链表从中间拆成两段，返回后半段表头 */
static nodeptr split_half(nodeptr head)
{
    nodeptr slow, fast, second;

    slow = head;
    fast = head;

    while (fast->frlink != NULL && fast->frlink->frlink != NULL)
    {
        slow = slow->frlink;
        fast = fast->frlink->frlink;
    }

    second = slow->frlink;
    slow->frlink = NULL;

    if (second != NULL)
        second->bklink = NULL;

    return second;
}


/* 合并两个有序双向链表，返回新表头；稳定 */
static nodeptr merge_sorted_nodes(nodeptr a, nodeptr b,
                                  int (*cmp)(const elemtype *, const elemtype *))
{
    nodeptr head = NULL;
    nodeptr tail = NULL;
    nodeptr pick;

    while (a != NULL && b != NULL)
    {
        if (cmp(a->elem, b->elem) <= 0)
        {
            pick = a;
            a = a->frlink;
        }
        else
        {
            pick = b;
            b = b->frlink;
        }

        pick->bklink = tail;

        if (tail != NULL)
            tail->frlink = pick;
        else
            head = pick;

        tail = pick;
    }

    while (a != NULL)
    {
        pick = a;
        a = a->frlink;

        pick->bklink = tail;

        if (tail != NULL)
            tail->frlink = pick;
        else
            head = pick;

        tail = pick;
    }

    while (b != NULL)
    {
        pick = b;
        b = b->frlink;

        pick->bklink = tail;

        if (tail != NULL)
            tail->frlink = pick;
        else
            head = pick;

        tail = pick;
    }

    if (tail != NULL)
        tail->frlink = NULL;

    return head;
}


/* 归并排序主体：返回排序后的新表头 */
static nodeptr merge_sort_nodes(nodeptr head,
                                int (*cmp)(const elemtype *, const elemtype *))
{
    nodeptr second;

    if (head == NULL || head->frlink == NULL)
    {
        if (head != NULL)
            head->bklink = NULL;
        return head;
    }

    second = split_half(head);

    head = merge_sort_nodes(head, cmp);
    second = merge_sort_nodes(second, cmp);

    return merge_sorted_nodes(head, second, cmp);
}


/* =========================================================
 * 函数名：sort
 * 功能：
 *   按比较函数 cmp 对链表 L 做"原地稳定排序"
 * 参数：
 *   L   —— 待排序链表
 *   cmp —— 比较函数：
 *          cmp(a, b) < 0  => a 在 b 前
 *          cmp(a, b) = 0  => 二者相等
 *          cmp(a, b) > 0  => b 在 a 前
 *
 *   其中 a、b 均为 elemtype* 类型（直接传 elem 指针的值）
 *
 * 返回值：
 *   0  —— 成功
 *  -1  —— 参数非法（L == NULL 或 cmp == NULL）
 *
 * 说明：
 *   1) 只重连结点，不拷贝 elem 数据
 *   2) 稳定排序
 *   3) 排序后自动维护 first / tail
 *   4) len 不变
 *
 * 时间复杂度：O(n log n)
 * 额外空间：O(log n)（递归栈）
 * ========================================================= */
int sort(listptr L, int (*cmp)(const elemtype *, const elemtype *))
{
    nodeptr cur;

    if (L == NULL || cmp == NULL)
        return -1;

    if (L->first == NULL || L->first->frlink == NULL)
        return 0;

    L->first = merge_sort_nodes(L->first, cmp);
    L->first->bklink = NULL;

    cur = L->first;
    while (cur->frlink != NULL)
        cur = cur->frlink;

    L->tail = cur;
    return 0;
}