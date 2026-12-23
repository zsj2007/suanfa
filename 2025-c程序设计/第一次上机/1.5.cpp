#include <stdio.h>
#include <string.h>

int main()
{
    // 从标准输入中读取学科数量和学生数量
    int n, m;
    scanf("%d%d", &n, &m);

    for(int i = 0; i < n; ++i) // 循环处理 n 个学科
    {
        // 读取本次循环处理的学科名称
        char sub_name[60];         // 该学科名称
        scanf("%s", sub_name);     // 从标准输入中读取该学科名称

        // 根据该学科名称，建立该学科成绩表的文件名字符串，即 *.txt，使用strcpy和strcat
        char sub_filename[60];
        strcpy(sub_filename, sub_name);
        strcat(sub_filename, ".txt"); 

        // 根据文件名，打开该学科成绩表文件sub_file
        FILE *sub_file = fopen(sub_filename, "r"); // 打开文件方式使用读方式（参数中mode字符串为"r"）
        if(!sub_file) continue;    // 如果该文件不存在，说明该学科成绩表遗失了，不处理即可

        for(int j = 0; j < m; ++j) // 循环处理该学科成绩表中的 m 名同学
        {
        	char stu_name[100];
        	int score;
        	fscanf(sub_file,"%s%d",stu_name,&score);
        	char text_name[200];
        	strcpy(text_name,stu_name);
        	strcat(text_name,".txt");
        	FILE *stu=fopen(text_name,"a");
        	fprintf(stu,"%s %d\n",sub_name,score);
        	fclose(stu);
        	
        	
        	
        	
        	
            // 以下内容需要你来完成

            /*1. 从文件sub_file中，使用fscanf读取本次循环处理的学生的名字和该科成绩

            2. 根据该学生名字，建立该学生成绩表的文件名字符串 *.txt，建议仿照上面建立学科成绩表的文件名字符串的方式

            3. 根据文件名，使用fopen打开该学生成绩表文件stu_file，打开方式使用追加方式（参数中mode字符串为"a"）

            4. 使用fprintf，将该学科名称和该同学该学科的成绩输出至该学生成绩表文件stu_file，记得换行！

            5. 关闭该学生成绩表文件stu_file*/
        }

        // 关闭该学科成绩表文件，该学科处理结束
        fclose(sub_file);
    }

    return 0;
}
