#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORDLEN   100
#define TABLELEN  100005

/* 哈希表节点结构（链地址法） */
typedef struct _WordTable {
    char word[WORDLEN];
    int count;
    struct _WordTable *link;
} WordTable, *PWordTable;

/* 哈希表：指针数组，每个元素指向一个链表头 */
PWordTable wordTable[TABLELEN] = {NULL};

/* ========== 字符串哈希函数：SDBMHash ========== */
unsigned int SDBMHash(char *str, unsigned int size) {
    unsigned int hash = 0;
    while (*str) {
        hash = (*str++) + (hash << 6) + (hash << 16) - hash;
    }
    return (hash % size);
}

/* ========== 从文件读取一个单词（转小写）========== */
int getWord(FILE *fp, char word[]) {
    int c, i = 0;

    /* 跳过非英文字符 */
    while (!isalpha(c = fgetc(fp)))
        if (c == EOF) return 0;

    /* 第一个字母转小写存 */
    word[i++] = tolower(c);

    /* 继续读后续连续字母 */
    while ((c = fgetc(fp)) != EOF) {
        if (isalpha(c))
            word[i++] = tolower(c);
        else
            break;
    }

    word[i] = '\0';
    return 1;
}

/* ========== 查找或插入单词 ========== */
PWordTable searchAndInsertWord(char word[]) {
    int hash = SDBMHash(word, TABLELEN);
    PWordTable p = wordTable[hash];   /* 取桶链表头 */
    PWordTable r = p;                 /* r 跟踪 p 的前驱 */

    /* 遍历链表，查找是否已存在 */
    while (p != NULL) {
        if (strcmp(p->word, word) == 0) {
            p->count++;               /* 找到 → 次数 +1 */
            return p;
        }
        r = p;
        p = p->link;
    }

    /* 没找到 → 创建新节点（尾插法） */
    p = (PWordTable)malloc(sizeof(WordTable));
    strcpy(p->word, word);
    p->count = 1;
    p->link = NULL;

    if (r == NULL)               /* 空桶 → 直接设头 */
        wordTable[hash] = p;
    else                         /* 非空 → 接到链表尾 */
        r->link = p;

    return p;   /* 课件原为 return r，已修正为返回新节点 */
}

/* ========== 主函数 ========== */
int main() {
    char filename[WORDLEN], word[WORDLEN];
    FILE *fp;
    int i, count;
    PWordTable p;

    scanf("%s", filename);
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Can't open the file");
        return -1;
    }

    while (getWord(fp, word))
        searchAndInsertWord(word);
    fclose(fp);

    /* 输出前5个非空桶中的所有单词 */
    for (i = 0, count = 0; i < TABLELEN && count < 5; i++) {
        p = wordTable[i];
        if (p != NULL) {
            if (count > 0) printf("\n");
            count++;
            while (p != NULL) {
                printf("%s:%d ", p->word, p->count);
                p = p->link;
            }
        }
    }
    printf("\n");

    return 0;
}