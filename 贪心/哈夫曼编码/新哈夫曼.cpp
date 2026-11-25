#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== 节点 ========== */
typedef struct Node {
    int  freq;
    char data;
    struct Node *left;
    struct Node *right;
} Node;

/* ========== 全局：最小堆 ========== */
Node* heap[1000];      // 存指针
int   heap_size = 0;   // 当前堆大小

/* ========== 堆操作 ========== */
void swap(Node** a, Node** b) {
    Node* t = *a;
    *a = *b;
    *b = t;
}

void shift_down(int i) {
    while (2 * i <= heap_size) {
        int j = 2 * i;
        if (j + 1 <= heap_size && heap[j + 1]->freq < heap[j]->freq)
            j++;
        if (heap[i]->freq <= heap[j]->freq)
            break;
        swap(&heap[i], &heap[j]);
        i = j;
    }
}

void shift_up(int i) {
    while (i > 1 && heap[i / 2]->freq > heap[i]->freq) {
        swap(&heap[i / 2], &heap[i]);
        i /= 2;
    }
}

void heap_insert(Node* node) {
    heap[++heap_size] = node;
    shift_up(heap_size);
}

Node* heap_delete_min() {
    Node* min = heap[1];
    heap[1] = heap[heap_size--];
    shift_down(1);
    return min;          // 返回指针 ?
}

void build_heap() {
    for (int i = heap_size / 2; i >= 1; i--)
        shift_down(i);
}

/* ========== 创建节点（堆上）========== */
Node* create_node(int freq, char data) {
    Node* node = (Node*)malloc(sizeof(Node));  // ← 堆上！
    node->freq  = freq;
    node->data  = data;
    node->left  = NULL;
    node->right = NULL;
    return node;
}

/* ========== 构建哈夫曼树 ========== */
Node* build_huffman_tree() {
    while (heap_size > 1) {
        Node* a = heap_delete_min();       // a → 堆节点
        Node* b = heap_delete_min();       // b → 堆节点

        Node* z = create_node(a->freq + b->freq, '\0');
        z->left  = a;     // ← 直接赋指针值 ?
        z->right = b;     // ← 直接赋指针值 ?

        heap_insert(z);
    }
    return heap_delete_min();   // 根节点
}

/* ========== 遍历树，生成编码 ========== */
void generate_codes(Node* node, char* code, int depth,
                    char codes[256][100]) {
    if (!node) return;

    // 叶子
    if (!node->left && !node->right) {
        code[depth] = '\0';
        strcpy(codes[(unsigned char)node->data], code);
        printf("  '%c' (freq=%d)  →  %s\n",
               node->data, node->freq, code);
        return;
    }
    // 左 0
    code[depth] = '0';
    generate_codes(node->left, code, depth + 1, codes);

    // 右 1
    code[depth] = '1';
    generate_codes(node->right, code, depth + 1, codes);
}

/* ========== 编码一个字符串 ========== */
void encode_string(const char* s, char codes[256][100]) {
    printf("编码: ");
    for (int i = 0; s[i]; i++)
        printf("%s", codes[(unsigned char)s[i]]);
    printf("\n");
}

/* ========== main ========== */
int main() {
    int n;
    printf("字符种类数: ");
    scanf("%d", &n);

    printf("每行输入: 频率 字符 (如: 45 a)\n");
    for (int i = 0; i < n; i++) {
        int  f;
        char c;
        scanf("%d %c", &f, &c);
        Node* leaf = create_node(f, c);   // ← malloc → 堆上
        heap[++heap_size] = leaf;         // ← 堆地址放入数组
    }

    build_heap();

    // 构建树
    Node* root = build_huffman_tree();

    // 生成编码表
    char codes[256][100] = {{0}};
    char buf[256];
    printf("\n哈夫曼编码:\n");
    generate_codes(root, buf, 0, codes);

    // 示范编码
    printf("\n输入待编码字符串: ");
    char input[1000];
    scanf("%s", input);
    encode_string(input, codes);

    return 0;
}
