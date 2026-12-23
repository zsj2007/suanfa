#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct node {
    int data;
    struct node* pre;
    struct node* next;
} node;

node* backup[1000005];   // 存档数组
node* used[1000005];     // 内存记录
int usecnt = 0;
node* now;               // 当前指针

// 创建节点
node* newnode(int x, node* pre) {
    node* p = (node*)malloc(sizeof(node));
    p->data = x;
    p->pre = pre;
    p->next = NULL;
    used[usecnt++] = p;  // 记录内存
    return p;
}

// FORWARD 操作
void forward(int x) {
    node* p = newnode(x, now);
    now->next = p;       // 连接后继
    now = p;             // 移动当前指针
}

// BACK 操作
void back() {
    if(now->pre != NULL) {
        now = now->pre;
    }
}

// SAVE 操作
void save(int x) {
    backup[x] = now;
}

// LOAD 操作
void load(int x) {
    if(backup[x] == NULL) {
        // 返回起点（需要特殊处理）
        while(now->pre != NULL) now = now->pre;
    } else {
        now = backup[x];
    }
}

int main() {
    int q;
    scanf("%d", &q);
    memset(backup, 0, sizeof(backup));
    memset(used, 0, sizeof(used));
    
    // 创建起点
    now = newnode(0, NULL);
    
    while(q--) {
        char op[10];
        scanf("%s", op);
        if(op[0] == 'F') {
            int x; scanf("%d", &x);
            forward(x);
        } else if(op[0] == 'B') {
            back();
        } else if(op[0] == 'S') {
            int x; scanf("%d", &x);
            save(x);
        } else if(op[0] == 'L') {
            int x; scanf("%d", &x);
            load(x);
        }
        printf("%d\n", now->data);
    }
    
    // 释放内存
    for(int i = 0; i < usecnt; i++) {
        free(used[i]);
    }
    return 0;
}

