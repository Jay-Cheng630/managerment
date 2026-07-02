#include <stdio.h>   // 标准输入输出函数库，提供打印、读取、文件操作等基础功能
#include <stdlib.h>  // 标准工具库，提供内存申请、系统命令、程序退出等功能
#include <string.h>  // 字符串函数库，提供字符串复制、比较、求长度等功能

// 宏定义：表格样式统一管理，修改格式只需改一处
#define HEADER1 "       -----------------------------COURSE------------------------------------  \n"
#define HEADER2 "     |  课程编号  |    课程名称    | 学分 | 学时 |  任课教师  | 课程类型 | \n"
#define HEADER3 "     |------------|----------------|------|------|------------|----------| "
#define FORMAT  "        |  %-8s  |  %-12s  | %4.1f | %4d |  %-8s  |  %-6s  |\n"
#define DATA    p->data.num, p->data.name, p->data.credit, p->data.hours, p->data.teacher, p->data.type
#define END     "       ----------------------------------------------------------------------- \n"

int saveflag = 0;  // 全局标记：1表示数据有修改未存盘，0表示数据已同步到文件

// 课程信息结构体：打包存储一门课程的全部属性
struct course
{
    char num[10];     // 课程编号：字符串，最多存9个字符+1个结束符
    char name[20];    // 课程名称：字符串，最多存19个字符
    float credit;     // 课程学分：浮点数，支持0.5学分这类小数
    int hours;        // 课程学时：整数
    char teacher[15]; // 任课教师：字符串，最多存14个字符
    char type[10];    // 课程类型：字符串，如"必修""选修"，最多存9个字符
};

// 链表节点结构体：构成链式存储的基本单元
typedef struct node
{
    struct course data;  // 数据域：存放课程的具体信息
    struct node *next;   // 指针域：存下一个节点的内存地址，把节点串成链
} Node, *Link;
// typedef作用：给类型起别名
// Node = struct node  （节点结构体类型）
// Link = struct node* （指向节点的指针类型）

// 函数提前声明：告诉编译器有这些函数存在，避免编译报错
void menu();
void printheader();
void Disp(Link l);
void stringinput(char *t, int lens, char *notice);
float numberinput_float(char *notice, float min, float max);
int numberinput_int(char *notice, int min, int max);
void Add(Link l);
void Save(Link l);
void Qur(Link l);
void Del(Link l);
void Modify(Link l);
void Insert(Link l);
void Tongji(Link l);
void Sort(Link l);
void Wrong();
Link loadFile();

// 函数1：打印主菜单界面
void menu()
{
    system("cls");   // 调用Windows系统清屏命令，清空之前的屏幕内容
    printf("                 Course Information Management System \n");
    printf("     *************************Menu********************************\n");
    printf("     *  1 录入课程信息             2 删除课程信息             *\n");
    printf("     *  3 查询课程信息             4 修改课程信息             *\n");
    printf("     *  5 插入课程信息             6 统计课程信息             *\n");
    printf("     *  7 排序课程信息             8 保存课程信息             *\n");
    printf("     *  9 显示课程信息             0 退出管理系统             *\n");
    printf("     *************************************************************\n");
}

// 函数2：打印表格表头
void printheader()
{
    printf(HEADER1);  // 打印表格顶部装饰线
    printf(HEADER2);  // 打印每一列的列名
    printf(HEADER3);  // 打印列名和数据之间的分隔线
}

// 函数3：遍历链表，显示所有课程记录
void Disp(Link l)
{
    Node *p = l->next;  // 定义指针p，指向链表第一个有效节点（跳过头节点）
    if (p == NULL)      // 如果p是空指针，说明链表没有数据
    {
        printf("\n=====> 暂无课程记录！\n");
        return;         // 直接结束函数，不往下执行
    }
    printheader();      // 先打印表格表头
    while (p != NULL)   // 循环：只要p不为空，就一直打印
    {
        printf(FORMAT, DATA);  // 按格式打印当前节点的课程数据
        p = p->next;           // p移动到下一个节点
    }
    printf(END);  // 打印表格底部装饰线
}

// 函数4：带长度校验的字符串输入
// 参数：t=存储输入的数组地址，lens=最大允许长度，notice=提示文字
void stringinput(char *t, int lens, char *notice)
{
    char temp[100];  // 临时大数组，先接收用户输入
    while (1)        // 死循环：输入合法才退出
    {
        printf("%s", notice);   // 打印提示语
        scanf("%s", temp);      // 从键盘读取字符串，存入临时数组
        if (strlen(temp) >= lens)  // strlen求字符串长度，超过限制则报错重输
        {
            printf("输入过长，最多输入%d个字符，请重新输入！\n", lens-1);
        }
        else  // 输入长度合法
        {
            strcpy(t, temp);  // 把临时数组的内容复制到目标地址
            break;            // 退出循环
        }
    }
}

// 函数5：带范围校验的浮点数输入（用于输入学分）
float numberinput_float(char *notice, float min, float max)
{
    float num;  // 存储输入的数字
    while (1)
    {
        printf("%s", notice);
        // scanf返回成功读取的变量个数，不等于1说明输入的不是数字
        if (scanf("%f", &num) != 1)
        {
            printf("输入格式错误，请输入数字！\n");
            while(getchar() != '\n');  // 清空输入缓冲区里的错误内容，防止死循环
        }
        else if (num < min || num > max)  // 数字超出允许范围
        {
            printf("数值必须在%.1f到%.1f之间，请重新输入！\n", min, max);
        }
        else  // 输入合法
        {
            break;
        }
    }
    return num;  // 把合法的数字返回给调用者
}

// 函数6：带范围校验的整数输入（用于输入学时）
int numberinput_int(char *notice, int min, int max)
{
    int num;
    while (1)
    {
        printf("%s", notice);
        if (scanf("%d", &num) != 1)
        {
            printf("输入格式错误，请输入整数！\n");
            while(getchar() != '\n');
        }
        else if (num < min || num > max)
        {
            printf("数值必须在%d到%d之间，请重新输入！\n", min, max);
        }
        else
        {
            break;
        }
    }
    return num;
}

// 函数7：添加课程（尾插法：新节点加到链表末尾）
void Add(Link l)
{
    Node *p, *temp;
    temp = l;  // temp指针从头节点出发，找链表最后一个节点
    while (temp->next != NULL)
    {
        temp = temp->next;  // 一直往后移，直到next为空（到达尾部）
    }

    // malloc申请一块内存，大小是一个节点的大小，返回内存地址
    p = (Node*)malloc(sizeof(Node));
    if (!p)  // 如果p是空指针，说明内存申请失败
    {
        printf("\n=====> 内存申请失败！\n");
        return;
    }

    // 依次输入课程的每一项信息
    stringinput(p->data.num, 10, "请输入课程编号：");
    stringinput(p->data.name, 20, "请输入课程名称：");
    p->data.credit = numberinput_float("请输入课程学分(0.5-10)：", 0.5, 10);
    p->data.hours = numberinput_int("请输入课程学时(1-200)：", 1, 200);
    stringinput(p->data.teacher, 15, "请输入任课教师：");
    stringinput(p->data.type, 10, "请输入课程类型(必修/选修)：");

    p->next = NULL;    // 新节点是尾节点，指针域置空
    temp->next = p;    // 原来的尾节点指向新节点，完成拼接
    saveflag = 1;      // 数据变了，标记为“未保存”
    printf("\n=====> 课程添加成功！\n");
}

// 函数8：保存数据到文件（二进制写入）
void Save(Link l)
{
    FILE *fp;  // 文件指针，用来操作文件
    Node *p = l->next;
    // fopen打开文件，wb=二进制写入模式，会清空文件原有内容
    fp = fopen("course.dat", "wb");
    if (fp == NULL)  // 打开失败（比如权限不足）
    {
        printf("\n=====> 打开文件失败！\n");
        return;
    }

    while (p != NULL)  // 遍历链表，逐个节点写入文件
    {
        // fwrite：把内存里的数据写入文件
        // 参数：数据地址、每个数据大小、写入个数、文件指针
        fwrite(p, sizeof(Node), 1, fp);
        p = p->next;
    }
    fclose(fp);  // 写完必须关闭文件，防止数据丢失
    saveflag = 0;  // 保存完成，标记为“已保存”
    printf("\n=====> 数据已保存到文件！\n");
}

// 函数9：按课程编号查询课程
void Qur(Link l)
{
    char searchNum[10];  // 存要查询的编号
    Node *p = l->next;
    int found = 0;  // 找到标记：0没找到，1找到了

    stringinput(searchNum, 10, "请输入要查询的课程编号：");

    while (p != NULL)  // 遍历链表挨个比对
    {
        // strcmp字符串比较：两个字符串完全相等返回0
        if (strcmp(p->data.num, searchNum) == 0)
        {
            printheader();
            printf(FORMAT, DATA);  // 打印找到的课程
            printf(END);
            found = 1;
            break;  // 找到就不用继续找了
        }
        p = p->next;
    }

    if (found == 0)
    {
        printf("\n=====> 未找到编号为%s的课程！\n", searchNum);
    }
}

// 函数10：按课程编号删除课程
void Del(Link l)
{
    char delNum[10];
    Node *p = l, *q;  // p是前驱节点，q是要检查的节点
    int found = 0;

    stringinput(delNum, 10, "请输入要删除的课程编号：");

    while (p->next != NULL)
    {
        q = p->next;  // q指向当前要检查的节点
        if (strcmp(q->data.num, delNum) == 0)  // 找到要删除的节点
        {
            p->next = q->next;  // 前驱节点直接连到下下个节点，跳过q
            free(q);  // 释放q的内存，防止内存泄漏
            found = 1;
            saveflag = 1;
            break;
        }
        p = p->next;  // 没找到，前驱节点后移
    }

    if (found == 1)
    {
        printf("\n=====> 课程删除成功！\n");
    }
    else
    {
        printf("\n=====> 未找到编号为%s的课程，删除失败！\n", delNum);
    }
}

// 函数11：按课程编号修改课程信息
void Modify(Link l)
{
    char modNum[10];
    Node *p = l->next;
    int found = 0;

    stringinput(modNum, 10, "请输入要修改的课程编号：");

    while (p != NULL)
    {
        if (strcmp(p->data.num, modNum) == 0)  // 找到目标课程
        {
            printf("\n=====> 找到课程，请重新输入信息：\n");
            // 重新输入所有字段，覆盖原来的值
            stringinput(p->data.name, 20, "请输入新的课程名称：");
            p->data.credit = numberinput_float("请输入新的课程学分(0.5-10)：", 0.5, 10);
            p->data.hours = numberinput_int("请输入新的课程学时(1-200)：", 1, 200);
            stringinput(p->data.teacher, 15, "请输入新的任课教师：");
            stringinput(p->data.type, 10, "请输入新的课程类型(必修/选修)：");
            found = 1;
            saveflag = 1;
            printf("\n=====> 课程信息修改成功！\n");
            break;
        }
        p = p->next;
    }

    if (found == 0)
    {
        printf("\n=====> 未找到编号为%s的课程，修改失败！\n", modNum);
    }
}

// 函数12：在指定课程前插入新课程
void Insert(Link l)
{
    char insertPos[10];
    Node *p = l, *newNode;
    int found = 0;

    stringinput(insertPos, 10, "请输入插入位置的课程编号（在它之前插入）：");

    // 先申请新节点的内存
    newNode = (Node*)malloc(sizeof(Node));
    if (!newNode)
    {
        printf("\n=====> 内存申请失败！\n");
        return;
    }

    // 输入新课程的信息
    printf("\n请输入新课程的信息：\n");
    stringinput(newNode->data.num, 10, "请输入课程编号：");
    stringinput(newNode->data.name, 20, "请输入课程名称：");
    newNode->data.credit = numberinput_float("请输入课程学分(0.5-10)：", 0.5, 10);
    newNode->data.hours = numberinput_int("请输入课程学时(1-200)：", 1, 200);
    stringinput(newNode->data.teacher, 15, "请输入任课教师：");
    stringinput(newNode->data.type, 10, "请输入课程类型(必修/选修)：");

    // 查找插入位置
    while (p->next != NULL)
    {
        if (strcmp(p->next->data.num, insertPos) == 0)  // 找到位置
        {
            newNode->next = p->next;  // 新节点先连上后面的节点
            p->next = newNode;        // 前面的节点再连上新节点
            found = 1;
            saveflag = 1;
            break;
        }
        p = p->next;
    }

    if (found == 1)
    {
        printf("\n=====> 课程插入成功！\n");
    }
    else
    {
        printf("\n=====> 未找到位置编号，插入失败！\n");
        free(newNode);  // 插入失败必须释放内存，否则内存泄漏
    }
}

// 函数13：课程信息统计
void Tongji(Link l)
{
    Node *p = l->next;
    int total = 0;         // 总课程数
    int required = 0;      // 必修课数量
    int elective = 0;      // 选修课数量
    float totalCredit = 0; // 总学分
    int totalHours = 0;    // 总学时

    while (p != NULL)  // 遍历累加
    {
        total++;
        totalCredit += p->data.credit;
        totalHours += p->data.hours;
        if (strcmp(p->data.type, "必修") == 0)
            required++;
        else if (strcmp(p->data.type, "选修") == 0)
            elective++;
        p = p->next;
    }

    // 打印统计结果
    printf("\n==================== 课程统计信息 ====================\n");
    printf("  课程总数：%d 门\n", total);
    printf("  必修课数量：%d 门\n", required);
    printf("  选修课数量：%d 门\n", elective);
    printf("  总学分：%.1f\n", totalCredit);
    printf("  总学时：%d\n", totalHours);
    if (total > 0)  // 避免除以0报错
    {
        printf("  平均学分：%.2f\n", totalCredit / total);
        printf("  平均学时：%.2f\n", (float)totalHours / total);
    }
    printf("======================================================\n");
}

// 函数14：按学分降序排序（冒泡排序）
void Sort(Link l)
{
    // 0个或1个节点，不需要排序
    if (l->next == NULL || l->next->next == NULL)
    {
        printf("\n=====> 课程数量不足，无需排序！\n");
        return;
    }

    Node *p, *q;
    struct course tempData;  // 临时变量，交换数据时用

    // 冒泡排序：两层循环，每次把学分小的往后挪
    for (p = l->next; p->next != NULL; p = p->next)
    {
        for (q = p->next; q != NULL; q = q->next)
        {
            // 如果前面的学分 < 后面的学分，交换两个节点的数据
            if (p->data.credit < q->data.credit)
            {
                tempData = p->data;
                p->data = q->data;
                q->data = tempData;
            }
        }
    }

    saveflag = 1;
    printf("\n=====> 按学分降序排序完成！\n");
}

// 函数15：输入错误提示
void Wrong()
{
    printf("\n=====> 输入错误！请输入0-9之间的数字！\n");
}

// 函数16：程序启动时从文件加载数据到链表
Link loadFile()
{
    Link l;
    Node *p, *tail;
    FILE *fp;

    // 创建头节点：链表的第一个节点不存数据，只用来定位起点
    l = (Node*)malloc(sizeof(Node));
    if (!l)
    {
        printf("\n allocate memory failure ");
        exit(0);  // 内存申请失败，直接退出程序
    }
    l->next = NULL;
    tail = l;  // 尾指针初始指向头节点

    // rb=二进制只读方式打开文件
    fp = fopen("course.dat", "rb");
    if (fp == NULL)  // 文件不存在（第一次运行），直接返回空链表
    {
        return l;
    }

    // 循环读取文件里的每个节点
    while (1)
    {
        p = (Node*)malloc(sizeof(Node));
        // fread返回成功读取的个数，不等于1说明读到文件末尾了
        if (fread(p, sizeof(Node), 1, fp) != 1)
        {
            free(p);  // 最后一次申请的节点没用上，释放掉
            break;
        }
        p->next = NULL;
        tail->next = p;  // 尾插法加入链表
        tail = p;        // 尾指针后移
    }
    fclose(fp);  // 关闭文件
    return l;    // 返回建好的链表头指针
}

// 主函数：程序唯一入口，程序从这里开始执行
int main()
{
    Link l;      // 链表头指针，代表整个链表
    int select;  // 存用户输入的菜单选项
    char ch;     // 存退出时的保存确认输入

    l = loadFile();  // 第一步：从文件加载历史数据

    while (1)  // 死循环：一直显示菜单，直到用户选0退出
    {
        system("cls");
        menu();  // 显示菜单
        printf("\n              请输入您的选择(0~9):");
        
        // 读取用户输入，判断是不是合法数字
        if (scanf("%d", &select) != 1)
        {
            Wrong();
            while(getchar() != '\n');  // 清空错误输入
            getchar();  // 暂停，让用户看到提示
            continue;   // 回到循环开头，重新显示菜单
        }

        if (select == 0)  // 用户选择退出
        {
            if (saveflag == 1)  // 有未保存的修改
            {
                getchar();  // 吸收掉之前输入留下的换行符
                printf("\n=====> 检测到未保存的修改，是否保存到文件？(y/n):");
                scanf("%c", &ch);
                if (ch == 'y' || ch == 'Y')  // 用户选保存
                {
                    Save(l);
                }
            }
            printf("\n=====> 感谢使用课程信息管理系统！\n");
            getchar();
            getchar();  // 暂停一下再退出
            break;  // 跳出循环，程序结束
        }
        else  // 根据选项执行对应功能
        {
            switch (select)  // 多分支选择语句
            {
                case 1: Add(l); break;     // 选1：录入课程
                case 2: Del(l); break;     // 选2：删除课程
                case 3: Qur(l); break;     // 选3：查询课程
                case 4: Modify(l); break;  // 选4：修改课程
                case 5: Insert(l); break;  // 选5：插入课程
                case 6: Tongji(l); break;  // 选6：统计课程
                case 7: Sort(l); break;    // 选7：排序课程
                case 8: Save(l); break;    // 选8：保存到文件
                case 9: system("cls"); Disp(l); break;  // 选9：显示所有课程
                default: Wrong(); break;   // 输入0-9以外的数字：报错
            }
            printf("\n按回车键继续...");
            getchar();
            getchar();  // 暂停，让用户看完结果再返回菜单
        }
    }
    return 0;  // 主函数正常结束，返回0
}