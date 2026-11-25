#include <stdio.h>
#include <string.h>
int i;
int k;
char s[10000][101];
char* p[10000];
int idx[10000];
int main()
{


    int j = 0;
    while (gets(s[j]) != NULL)
    {
        p[j] = s[j];
        idx[j] = j + 1;
        j++;
    }

    int n = j ;  //那三个模拟想一遍，三个数据，j跑到了3 

    for (int round = 0; round < n - 1; round++) //n是有效元素的个数 
    {
        for (int i = 0; i < n - 1 - round; i++)
            if (strlen(p[i]) > strlen(p[i + 1]) || (strlen(p[i]) == strlen(p[i + 1]) && strcmp(p[i], p[i + 1]) > 0))
            {
                char* tmp;
                int temp;
                tmp = p[i];
                p[i] = p[i + 1];
                temp = idx[i];
                p[i + 1] = tmp;
                idx[i] = idx[i + 1];
                idx[i + 1] = temp;
            }




    }
     
    for (k = 0; k < j; k++)
    {
        printf("%d:%d:%s\n", idx[k], strlen(p[k]), p[k]);   //%s读取一个char*指针，一直读到\0 
    }

    return 0;
}

//使用模板，每个循环的参数是否匹配 
