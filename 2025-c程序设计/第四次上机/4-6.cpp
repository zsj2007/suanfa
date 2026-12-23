#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int r;                // 推理评分
    int s;                // 模型参数量
    char n[21];           // 模型名称（最多20字符 + '\0'）
} Model;

// 比较函数：从夯到拉排序
int cmp(const void* a, const void* b) {
    const Model* pa = (const Model*)a;
    const Model* pb = (const Model*)b;

    // 1️⃣ 第一关键字：r 降序
    if (pa->r != pb->r)
        return pb->r - pa->r;   // b.r > a.r → 正 → b 在前 ✓

    // 2️⃣ 第二关键字：s 升序（r 相同时，s 越小越夯）
    if (pa->s != pb->s)
        return pa->s - pb->s;   // a.s < b.s → 负 → a 在前 ✓

    // 3️⃣ 第三关键字：n 字典序升序
    return strcmp(pa->n, pb->n);
    // strcmp(a, b) < 0 表示 a < b → a 在前 ✓
}

int main() {
    int m;
    scanf("%d", &m);

    Model* models = (Model*)malloc(m * sizeof(Model));

    for (int i = 0; i < m; i++) {
        scanf("%d %d %s", &models[i].r, &models[i].s, models[i].n);
    }

    qsort(models, m, sizeof(Model), cmp);

    for (int i = 0; i < m; i++) {
        printf("%s\n", models[i].n);
    }

    free(models);
    return 0;
}