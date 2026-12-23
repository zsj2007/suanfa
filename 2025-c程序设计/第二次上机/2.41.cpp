#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include<stdlib.h>
//全局宏，定义单词长度和单词表长度
#define WORDLEN 55
#define TABLELEN 10005

typedef struct _WordRec //结构体，存储单词和数量
{
char word[WORDLEN];
int count;
} WordRec, *PWordRec;
WordRec wordTable[TABLELEN]; //单词数量
int total = 0; //单词数量
//从文件中读入一个有效的单词（小写形式），存入word，如无有效单词，返回0，否则返回1
//int getWord(FILE *fp, char word[]);
int searchWord(char word[]); //查询单词表中是否存在单词word，返回位置下标，如果没找到则返回-1
int insertWord(char word[]); //在单词表的最后位置插入单词word，返回插入位置；如果插入失败，返回-1
int cmp(const void *p1, const void *p2); //排序的比较函数，先按次数从大到小，相同次数按字典序


/*int getWord(FILE *fp, char word[])
{
int c, i = 0;
while(!isalpha(c=fgetc(fp))) //忽略前面的非英文字符
if(c == EOF) 
return 0;
word[i++] = tolower(c); //将出现的第一个英文字母存入word中
while((c=fgetc(fp))!=EOF) //继续读取后续字符
{
if(!isalpha(c)) //如果不是英文字母，则退出
break;
word[i++] = tolower(c); //是字母，继续存入word中
}
word[i]='\0'; //word最后补\0，确保字符完整
return 1;
}
BeihangSoft.cn*/

int searchWord(char word[])
{
int i;
for(i=0; i<total; i++) //从前往后，查询单词表
if(strcmp(word, wordTable[i].word)==0)
return i; //如果找到该单词，则返回位置
return -1; //没找到该单词，返回-1
}
int insertWord(char word[])
{
strcpy(wordTable[total].word, word); //在单词表的最后插入新单词
wordTable[total].count = 1; //有新单词，数量记为1
total++;
return total;
}


int cmp(const void *p1, const void *p2)
{
//先将空指针类型，强制转换为实际数据类型
PWordRec w1 = (PWordRec) p1;
PWordRec w2 = (PWordRec) p2;
int ans;
//先按照单词出现的次数，从大到小排

ans = strcmp(w1->word, w2->word);
return -ans;
}
int main()
{

int pos, i;
char word[60];
while(fgets(word,60,stdin)!=NULL) // 读取文件中的一个单词
{
	word[strcspn(word,"\n")]='\0';
pos = searchWord(word); //在单词表中查询单词
if(pos >= 0)
wordTable[pos].count ++; //找到，次数加1
else
insertWord(word); //没找到，则将新单词插入单词表
}
qsort(wordTable, total, sizeof(WordRec), cmp);
for(i=0; i<total; i++) //输出结果
printf("%s %d\n", wordTable[i].word, wordTable[i].count);
return 0;
}
