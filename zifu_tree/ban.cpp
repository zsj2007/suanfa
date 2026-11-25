#include <stdio.h>
#include <string.h>
#include <string>
using namespace std;

/* ==========================================================
   一、字典树：只做两件事 —— 插入一个词、查一个前缀出现几次
   ========================================================== */

int ch[1000005][26];   // ch[u][c] = 节点 u 走字符 c 到节点几, 0 表示没有这条路
int cnt[1000005];      // 有多少个词经过这个节点
int tot = 0;           // 已经用到第几个节点, 根是 0

void trie_insert(string s) {
    int u = 0;                         // 从根开始
    for (int i = 0; i < (int)s.size(); i++) {
        int c = s[i] - 'a';            // 字符变成 0..25
        if (ch[u][c] == 0) {           // 没有这条路
            tot = tot + 1;             // 开一个新节点
            ch[u][c] = tot;
        }
        u = ch[u][c];                  // 走过去
        cnt[u] = cnt[u] + 1;           // 这个节点被经过一次
    }
}

int trie_query(string s) {
    int u = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        int c = s[i] - 'a';
        if (ch[u][c] == 0) return 0;   // 半路断了
        u = ch[u][c];
    }
    return cnt[u];
}

/* ==========================================================
   二、字符串哈希：只做两件事 —— 预处理一个串、取任意子串的哈希
   用 unsigned long long 自然溢出, 不用写 % MOD
   ========================================================== */

unsigned long long h[1000005];    // h[i] = 前 i 个字符的哈希
unsigned long long pw[1000005];   // pw[i] = B 的 i 次方
unsigned long long B = 131;

void hash_build(string s) {
    h[0] = 0;
    pw[0] = 1;
    for (int i = 1; i <= (int)s.size(); i++) {
        h[i] = h[i-1] * B + (s[i-1] - 'a' + 1);   // 注意 +1, 不让字符变成 0
        pw[i] = pw[i-1] * B;
    }
}

unsigned long long hash_get(int l, int r) {   // 取第 l 到 r 个字符（从 1 开始）
    return h[r] - h[l-1] * pw[r-l+1];
}
