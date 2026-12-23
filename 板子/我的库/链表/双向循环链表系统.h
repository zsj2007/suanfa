/*[用户层 / 外部业务代码]
  │
  ├── 基础管理
  │    ├── initlist            (无依赖)
  │    ├── getlength           (无依赖)
  │    └── goover              (无依赖)
  │
  ├── 基础增删改
  │    ├── append      ──> 标准库: malloc
  │    ├── insert      ──> (只挂链，不 malloc 不 free)
  │    ├── dele        ──> (只摘链，不 malloc 不 free)
  │    └── findprev    (static, 死代码, 未被任何函数调用)
  │
  ├── 条件删除
  │    └── specialdel  ──> 依赖: 用户回调 f()
  │                       ──> 标准库: free (free elem + free node)
  │
  ├── 有序插入
  │    └── smartappend ──> 依赖: 用户回调 cmp()
  │           │            ──> 标准库: malloc
  │           └── insert
  │
  └── 排序子系统
       └── sort        ──> 依赖: 用户回调 cmp()
              │            ──> 标准库: malloc, free
              │
              └── quicksort_elem_array (static)
                     │
                     └── swap_elem_ptr (static)*/
/* delete() 的 mode */
#define DEL_SELF 0 /* 删除 elem 自己 */
#define DEL_NEXT 1 /* 删除 elem 的后继结点 */
#define DEL_PREV 2 /* 删除 elem 的前驱结点 */

/* insert() 的 mode */
#define INS_BEFORE 0 /* 在 elem 前插入 newnode */
#define INS_AFTER 1  /* 在 elem 后插入 newnode */

typedef struct _elemtype
{
    int _dummy; /* 占位字段，使用时请替换 */
} elemtype, *elemtypeptr;

/*
链表结点类型（循环双向链表）
elem : 指向数据元素
link : 指向下一个结点
prev : 指向上一个结点

在循环双向链表中：
    若链表非空，则
        tail->link == first
        first->prev == tail
*/
typedef struct _node
{
    elemtypeptr elem;
    struct _node *link;
    struct _node *prev;
} node, *nodeptr;

/*
链表管理结构（循环双向链表）

成员说明：
    first : 头结点指针
    tail  : 尾结点指针
    len   : 当前链表长度

结构不变式：
    1. 空表时：
         first == NULL
         tail  == NULL
         len   == 0
    2. 非空时：
         first != NULL
         tail  != NULL
         len   > 0
         tail->link == first
         first->prev == tail
*/
typedef struct _list
{
    nodeptr first;
    nodeptr tail;
    int len;
} list, *listptr;

/* 前置声明：因为 smartappend() 会调用 insert() */
nodeptr insert(listptr L, nodeptr elem, nodeptr newnode, int mode);

/*
函数名：initlist
功能：初始化一条循环双向链表
参数：
    L —— 指向链表管理结构的指针
返回值：无
*/
void initlist(listptr L)
{
    if (L == NULL)
        return;

    L->first = NULL;
    L->tail = NULL;
    L->len = 0;
}

/*
函数名：append
功能：把一个元素指针 ty 作为新结点追加到循环链表尾部
参数：
    L  —— 要操作的链表
    ty —— 指向一个 elemtype 的指针
返回值：
    成功：返回新结点指针
    失败：返回 NULL
*/
nodeptr append(listptr L, elemtypeptr ty)
{
    nodeptr p;

    if (L == NULL || ty == NULL)
        return NULL;

    p = (nodeptr)malloc(sizeof(node));
    if (p == NULL)
        return NULL;

    p->elem = ty;

    if (L->first == NULL)
    {
        /* 空表：新结点既是头也是尾，并且前后都指向自己 */
        p->link = p;
        p->prev = p;
        L->first = p;
        L->tail = p;
    }
    else
    {
        /* 非空：尾插，并保持循环双向关系 */
        p->link = L->first;
        p->prev = L->tail;

        L->tail->link = p;
        L->first->prev = p;
        L->tail = p;
    }

    L->len++;
    return p;
}

/* =========================================================
 * smartappend() 的 mode
 * ========================================================= */
#define SMART_FIRST 0 /* 插到第一个 >= ty 的位置前（重复值靠前） */
#define SMART_LAST  1 /* 插到最后一个 <= ty 的位置后（重复值靠后） */

/* =========================================================
 * 内部依赖：交换两个 elem 指针
 * ========================================================= */
static void swap_elem_ptr(elemtypeptr *a, elemtypeptr *b)
{
    elemtypeptr tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

/* =========================================================
 * 内部依赖：对 elem 指针数组做快速排序
 * ========================================================= */
static void quicksort_elem_array(elemtypeptr arr[],
                                 int left,
                                 int right,
                                 int (*cmp)(elemtypeptr, elemtypeptr))
{
    int i, j;
    elemtypeptr pivot;

    if (left >= right)
        return;

    i = left;
    j = right;
    pivot = arr[left + (right - left) / 2];

    while (i <= j)
    {
        while (cmp(arr[i], pivot) < 0)
            ++i;

        while (cmp(arr[j], pivot) > 0)
            --j;

        if (i <= j)
        {
            swap_elem_ptr(&arr[i], &arr[j]);
            ++i;
            --j;
        }
    }

    if (left < j)
        quicksort_elem_array(arr, left, j, cmp);

    if (i < right)
        quicksort_elem_array(arr, i, right, cmp);
}

/* =========================================================
 * 函数名：sort
 * 功能：按 cmp 的规则，对循环双向链表进行排序
 * ========================================================= */
int sort(listptr L, int (*cmp)(elemtypeptr, elemtypeptr))
{
    int i, n;
    nodeptr p;
    elemtypeptr *buf;

    if (L == NULL || cmp == NULL)
        return 0;

    n = L->len;
    if (n <= 1)
        return 1;

    buf = (elemtypeptr *)malloc(sizeof(elemtypeptr) * n);
    if (buf == NULL)
        return 0;

    /* 取出链表中所有 elem 指针 */
    p = L->first;
    for (i = 0; i < n; ++i)
    {
        buf[i] = p->elem;
        p = p->link;
    }

    /* 快排 */
    quicksort_elem_array(buf, 0, n - 1, cmp);

    /* 写回原链表 */
    p = L->first;
    for (i = 0; i < n; ++i)
    {
        p->elem = buf[i];
        p = p->link;
    }

    free(buf);

    /* 兜底维护循环双向关系 */
    if (L->len > 0)
    {
        L->tail->link = L->first;
        L->first->prev = L->tail;
    }

    return 1;
}

/* =========================================================
 * 函数名：smartappend
 * 功能：
 *   向“已经有序”的循环双向链表中插入一个新元素，
 *   插入后继续保持有序。
 * ========================================================= */
nodeptr smartappend(listptr L,
                    elemtypeptr ty,
                    int (*cmp)(elemtypeptr, elemtypeptr),
                    int mode)
{
    int i;
    nodeptr cur;
    nodeptr newnode;
    nodeptr ret;

    if (L == NULL || ty == NULL || cmp == NULL)
        return NULL;

    /* 先创建一个游离结点 */
    newnode = (nodeptr)malloc(sizeof(node));
    if (newnode == NULL)
        return NULL;

    newnode->elem = ty;
    newnode->link = NULL;
    newnode->prev = NULL;

    /* 空表：直接作为首结点插入 */
    if (L->len == 0)
    {
        newnode->link = newnode;
        newnode->prev = newnode;
        L->first = newnode;
        L->tail = newnode;
        L->len = 1;
        return newnode;
    }

    switch (mode)
    {
    case SMART_FIRST:
        /*
         * 找第一个满足：
         *   cmp(cur->elem, ty) >= 0
         * 的结点，插到它前面
         */
        cur = L->first;
        for (i = 0; i < L->len; ++i)
        {
            if (cmp(cur->elem, ty) >= 0)
            {
                ret = insert(L, cur, newnode, INS_BEFORE);
                if (ret == NULL)
                    free(newnode);
                return ret;
            }
            cur = cur->link;
        }

        /*
         * 若一圈走完都没找到，说明所有元素都 < ty
         * 直接尾插
         */
        ret = insert(L, L->tail, newnode, INS_AFTER);
        if (ret == NULL)
            free(newnode);
        return ret;

    case SMART_LAST:
        /*
         * 找第一个满足：
         *   cmp(cur->elem, ty) > 0
         * 的结点，插到它前面
         *
         * 这样就等价于：
         *   插到最后一个 <= ty 的元素后面
         */
        cur = L->first;
        for (i = 0; i < L->len; ++i)
        {
            if (cmp(cur->elem, ty) > 0)
            {
                ret = insert(L, cur, newnode, INS_BEFORE);
                if (ret == NULL)
                    free(newnode);
                return ret;
            }
            cur = cur->link;
        }

        /*
         * 若一圈走完都没找到，说明所有元素都 <= ty
         * 直接尾插
         */
        ret = insert(L, L->tail, newnode, INS_AFTER);
        if (ret == NULL)
            free(newnode);
        return ret;

    default:
        free(newnode);
        return NULL;
    }
}

/*
函数名：getlength
功能：返回链表当前长度
*/
int getlength(listptr L)
{
    if (L == NULL)
        return 0;

    return L->len;
}

/*
函数名：specialdel
功能：
    按照判断函数 f 的标准，删除循环双向链表中所有“不符合要求”的结点
参数：
    L —— 要操作的链表
    f —— 判断函数，形式为 int f(elemtypeptr)
         若返回 1，表示该元素保留
         若返回 0，表示该元素删除
返回值：无
*/
void specialdel(listptr L, int (*f)(elemtypeptr))
{
    int count;
    nodeptr p, next;

    if (L == NULL || f == NULL || L->len == 0)
        return;

    count = L->len;
    p = L->first;

    while (count-- > 0 && L->len > 0)
    {
        next = p->link;

        if (f(p->elem) == 0)
        {
            /* 只剩一个结点时，直接删空整表 */
            if (L->len == 1)
            {
                //free(p->elem);
                free(p);
                L->first = NULL;
                L->tail = NULL;
                L->len = 0;
                return;
            }

            /* 摘链 */
            p->prev->link = p->link;
            p->link->prev = p->prev;

            if (p == L->first)
                L->first = p->link;

            if (p == L->tail)
                L->tail = p->prev;

            free(p->elem);
            free(p);
            L->len--;
        }

        p = next;
    }

    /* 再次兜底维护循环关系 */
    if (L->len > 0)
    {
        L->tail->link = L->first;
        L->first->prev = L->tail;
    }
}

/* =========================================================
 * 依赖函数：查找 target 的前驱结点
 *
 * 说明：
 *   在循环双向链表中，前驱可以直接 O(1) 取得。
 *   这里不再扫描校验 target 是否属于 L。
 *   调用方必须保证 target 是 L 中合法结点。
 * ========================================================= */
static nodeptr findprev(listptr L, nodeptr target)
{
    if (L == NULL || L->len == 0 || target == NULL)
        return NULL;

    return target->prev;
}

/* =========================================================
 * goover：从指定开始结点出发，遍历循环链表一圈
 * ========================================================= */
nodeptr goover(nodeptr start, nodeptr cur)
{
    if (start == NULL)
        return NULL;

    /* 第一次进入遍历，返回起点 */
    if (cur == NULL)
        return start;

    /* 若下一个结点又回到起点，说明已经走完一圈 */
    if (cur->link == start)
        return NULL;

    return cur->link;
}

/* =========================================================
 * dele：从循环双向链表中“弹出”一个结点
 *
 * 说明：
 *   1. 只摘链，不 free node，也不 free elem
 *   2. 被弹出的结点会被断链：returned_node->link = NULL, prev = NULL
 *   3. 为了保证 O(1)，这里不再扫描校验 elem 是否属于 L
 * ========================================================= */
nodeptr dele(listptr L, nodeptr elem, int mode)
{
    nodeptr target;      /* 真正要删除的结点 */
    nodeptr prev_target; /* target 的前驱，用于重新接链 */

    if (L == NULL || L->len == 0 || elem == NULL)
        return NULL;

    switch (mode)
    {
    case DEL_SELF:
        target = elem;
        prev_target = target->prev;
        break;

    case DEL_NEXT:
        target = elem->link;
        prev_target = elem;
        break;

    case DEL_PREV:
        target = elem->prev;
        prev_target = target->prev;
        break;

    default:
        return NULL;
    }

    /* 只有一个结点：允许删成空表 */
    if (L->len == 1)
    {
        L->first = NULL;
        L->tail = NULL;
        L->len = 0;

        target->link = NULL;
        target->prev = NULL;
        return target;
    }

    /* 常规摘链 */
    prev_target->link = target->link;
    target->link->prev = prev_target;

    if (target == L->first)
        L->first = target->link;

    if (target == L->tail)
        L->tail = prev_target;

    L->len--;

    /* 保持循环性质 */
    L->tail->link = L->first;
    L->first->prev = L->tail;

    /* 断开被弹出结点 */
    target->link = NULL;
    target->prev = NULL;

    return target;
}

/* =========================================================
 * insert：向循环双向链表中插入一个“已有结点”
 *
 * 功能：
 *   1. 若链表非空：
 *      - mode = INS_BEFORE：把 newnode 插到 elem 前面
 *      - mode = INS_AFTER ：把 newnode 插到 elem 后面
 *   2. 若链表为空：
 *      - 忽略 elem 和 mode
 *      - 直接把 newnode 挂成单结点循环双向链表
 *
 * 参数：
 *   L       —— 要操作的链表
 *   elem    —— 参考结点
 *              非空表时：必须是 L 中合法结点
 *              空表时：允许为 NULL，函数会忽略它
 *   newnode —— 要插入的结点
 *              必须是“游离结点”，即未挂在其他链表中
 *   mode    —— 插入模式
 *              INS_BEFORE：插到 elem 前面
 *              INS_AFTER ：插到 elem 后面
 *              空表时：该参数被忽略
 *
 * 返回值：
 *   成功：返回 newnode
 *   失败：返回 NULL
 *
 * 说明：
 *   1. 本函数不申请内存，也不释放内存，只负责挂链
 *   2. 为保证 O(1)，非空表时不再扫描检查 elem 是否属于 L
 *   3. 调用方必须保证：
 *        - 非空表时 elem 为 L 中合法结点
 *        - newnode 为未挂链的独立结点
 *   4. 会自动维护：
 *        - first
 *        - tail
 *        - len
 *        - 循环关系（tail->link == first, first->prev == tail）
 *   5. 若 L 为 NULL 或 newnode 为 NULL，返回 NULL
 *   6. 若 mode 非法，返回 NULL
 *
 * 时间复杂度：
 *   始终为 O(1)
 * ========================================================= */
nodeptr insert(listptr L, nodeptr elem, nodeptr newnode, int mode)
{
    nodeptr prev_elem;

    if (L == NULL || newnode == NULL)
        return NULL;

    /* 空表：直接建成单结点循环双向链表，忽略 elem 和 mode */
    if (L->len == 0)
    {
        newnode->link = newnode;
        newnode->prev = newnode;
        L->first = newnode;
        L->tail = newnode;
        L->len = 1;
        return newnode;
    }

    /* 非空表时，参考结点必须有效 */
    if (elem == NULL)
        return NULL;

    switch (mode)
    {
    case INS_AFTER:
        newnode->link = elem->link;
        newnode->prev = elem;

        elem->link->prev = newnode;
        elem->link = newnode;

        if (elem == L->tail)
            L->tail = newnode;

        L->len++;
        return newnode;

    case INS_BEFORE:
        prev_elem = elem->prev;

        newnode->link = elem;
        newnode->prev = prev_elem;

        prev_elem->link = newnode;
        elem->prev = newnode;

        if (elem == L->first)
            L->first = newnode;

        L->len++;
        return newnode;

    default:
        return NULL;
    }
}
int cmp(elemtypeptr a, elemtypeptr b)
{
    /* 第一关键字：分数降序（b - a） */
    if (a->score < b->score) return  1;   /* a < b 时返回正数 = 降序 */
    if (a->score > b->score) return -1;

    /* 第二关键字：姓名升序 */
    return strcmp(a->name, b->name);
}