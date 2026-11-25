#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ========== �������� ==========
#define WORDLEN 100          // ���ʳ���
#define TABLELEN 100005      // ��ϣ������

// ========== ��ϣ����ṹ����������ַ��������ͻ��==========
typedef struct _WordTable {
    char word[WORDLEN];              // ����
    int count;                       // ��Ƶ
    struct _WordTable *link;         // �����ͻ���������������
} WordTable, *PWordTable;

// ========== ȫ�ֱ��� ==========
PWordTable wordTable[TABLELEN] = {NULL};  // ��ʼ����ϣ��Ϊ��

// ========== �ַ�����ϣ������SDBM �㷨��==========
// ��ϣֵӳ�䵽 0~size ֮��
unsigned int SDBMHash(char *str, unsigned int size) {
    unsigned int hash = 0;
    while (*str) {
        hash = (*str++) + (hash << 6) + (hash << 16) - hash;
    }
    return (hash % size);
}

// ========== ���ļ��ж��뵥�� ==========
// ���� 1 ��ʾ��ȷ����һ�����ʣ����� 0 ��ʾ����
int getWord(FILE *fp, char word[]) {
    int c, i = 0;
    
    // ����ǰ��ķ�Ӣ���ַ�
    while (!isalpha(c = fgetc(fp))) {
        if (c == EOF) return 0;
    }
    
    // �����ֵĵ�һ��Ӣ����ĸ���� word ��
    word[i++] = tolower(c);
    
    // ������ȡ�����ַ�
    while ((c = fgetc(fp)) != EOF) {
        if (isalpha(c)) {
            // ����ĸ���������� word ��
            word[i++] = tolower(c);
        } else {
            // �������Ӣ����ĸ�����˳�
            break;
        }
    }
    
    // word ���\0��ȷ���ַ�������
    word[i] = '\0';
    
    return 1;
}

// ========== ��ϣ���в��ҵ��ʣ��������������� ==========
// ���ص��ʵ�λ��
PWordTable searchAndInsertWord(char word[]) {
    int hash = SDBMHash(word, TABLELEN);  // �����ַ�����ϣֵ
    PWordTable p = wordTable[hash];        // ���ݹ�ϣֵ�õ�λ��
    PWordTable r = p;                      // ָ���ϣ�����ͻ�����ı�βԪ��
    
    // ������������
    while (p != NULL) {
        if (strcmp(p->word, word) == 0) {
            // �ҵ�λ�ã����������ȣ������ +1���ٷ��ظ�λ��
            p->count++;
            return p;
        } else {
            r = p;
            p = p->link;
        }
    }
    
    // û�ҵ����򽫵��ʲ��뵽��ǰ��ϣ�������λ��
    p = (PWordTable)malloc(sizeof(WordTable));
    strcpy(p->word, word);
    p->count = 1;
    p->link = NULL;
    
    if (r == NULL) {
        // ��ǰ��ϣ����û��Ԫ�أ���ֱ�Ӳ�����λ��
        wordTable[hash] = p;
    } else {
        // �����г�ͻ���ӵ���β
        r->link = p;
    }
    
    return p;
}

// ========== ������ ==========
int main() {
    char filename[WORDLEN], word[WORDLEN];
    FILE *fp;
    int i, count;
    PWordTable p;
    
    // �����ļ���
    scanf("%s", filename);
    fp = fopen(filename, "r");
    
    if (fp == NULL) {
        perror("Can't open the file!\n");
        return -1;
    }
    
    // ��ȡ�ļ��еĵ���
    while (getWord(fp, word)) {
        // ��ѯ���߲����µ��ʣ����е��������� 1
        searchAndInsertWord(word);
    }
    
    // �����ϣ����ǰ 5 ���ǿձ����еĵ���
    // ͬһ�������еĵ�����ͬһ�����
    for (i = 0, count = 0; i < TABLELEN && count < 5; i++) {
        p = wordTable[i];
        if (p != NULL) {
            // ��������� +1
            if (count > 0) printf("\n");
            count++;
            
            // ���ĳ���ǿ����д洢�ĵ���
            while (p != NULL) {
                printf("%s:%d ", p->word, p->count);
                p = p->link;
            }
        }
    }
    printf("\n");
    
    fclose(fp);
    return 0;
}

