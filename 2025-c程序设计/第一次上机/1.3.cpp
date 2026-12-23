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

    int n = j + 1;

    for (int round = 0; round < n - 1; round++)
    {
        for (int i = 0; i < n - 1 - round; i++)
            if (strlen(p[i]) < strlen(p[i + 1]) || (strlen(p[i]) == strlen(p[i + 1]) && strcmp(p[i], p[i + 1]) < 0))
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
    k=j; 
    for (k = 0; k <= j; k++)
    {
        printf("%d:%d:%s\n", idx[k], strlen(p[k]), *p[k]);
    }

    return 0;
}


