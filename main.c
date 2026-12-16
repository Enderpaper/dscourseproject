#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "hashtable.h"
char input[100];
int listnum;
struct order2
{
    char title[30];
    int deadline;
    int num;
};
int res;
struct order2 list[26];
int findCabinetNum(const char *target_title, int *found_num)
{
    if (target_title == NULL)
    {
        printf("错误：传入参数为空\n");
        return 0;
    }
    for (int i = 0; i < listnum; i++)
    {
        if (strcmp(list[i].title, target_title) == 0)
        {
            *found_num = list[i].num;
            return 1;
        }
    }
    return 0;
}
int deleteByDeadline(int target_deadline)
{

    int left = 0, right = listnum - 1, mid;
    int found = -1;

    while (left <= right)
    {
        mid = left + (right - left) / 2;
        if (list[mid].deadline == target_deadline)
        {
            found = mid;
            break;
        }
        else if (list[mid].deadline < target_deadline)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    if (found == -1)
    {
        return 0;
    }

    for (int i = found; i < listnum - 1; i++)
    {
        list[i] = list[i + 1];
    }

    listnum--;

    return 1;
}
void insertByDeadline(struct order2 newOrder)
{

    int left = 0, right = listnum;
    int pos;

    while (left < right)
    {
        int mid = left + (right - left) / 2;
        if (list[mid].deadline <= newOrder.deadline)
        {
            left = mid + 1;
        }
        else
        {
            right = mid;
        }
    }
    pos = left;

    for (int i = listnum; i > pos; i--)
    {
        list[i] = list[i - 1];
    }

    list[pos] = newOrder;
    listnum++;
}
int timeStringToMinutes(const char *timeStr)
{

    if (timeStr == NULL)
    {

        return -1;
    }

    int hours, minutes;

    if (sscanf(timeStr, "%d:%d", &hours, &minutes) != 2)
    {

        return -1;
    }

    if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59)
    {

        return -1;
    }
    return (hours * 60) + minutes;
}
void initlist(const char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {

        printf("无法打开文件！\n");

        return;
    }
    int i = 0;
    char line[100];
    while (fgets(line, sizeof(line), file) != NULL)
    {
        char *token;
        token = strtok(line, ",");
        strcpy(list[i].title, token);
        token = strtok(NULL, ",");
        list[i].deadline = timeStringToMinutes(token);
        token = strtok(NULL, "\n");
        list[i].num = atoi(token);
        i++;
    }
    listnum = i;

    fclose(file);
}
void swapOrder(struct order2 *a, struct order2 *b)
{

    struct order2 temp = *a;

    *a = *b;

    *b = temp;
}

int partition(struct order2 arr[], int low, int high)
{

    int pivot = arr[high].deadline;

    int i = low - 1;

    for (int j = low; j <= high - 1; j++)
    {

        if (arr[j].deadline <= pivot)
        {

            i++;

            swapOrder(&arr[i], &arr[j]);
        }
    }

    swapOrder(&arr[i + 1], &arr[high]);

    return (i + 1);
}

void quickSortOrders(struct order2 arr[], int low, int high)
{

    if (low < high)
    {

        int pi = partition(arr, low, high);

        quickSortOrders(arr, low, pi - 1);

        quickSortOrders(arr, pi + 1, high);
    }
}
void displayOrders()
{

    if (listnum == 0)
    {

        printf("当前没有订单数据！\n");

        return;
    }

    printf("\n+------------------------------------------------------+\n");

    printf("| %-5s | %-20s | %-10s | %-6s |\n", "序号", "外卖名称(Title)", "截止时间", "柜号");

    printf("+------------------------------------------------------+\n");

    for (int i = 0; i < listnum; i++)
    {

        int hours = list[i].deadline / 60;

        int minutes = list[i].deadline % 60;

        printf("| %-5d | %-20s | %02d:%02d     | %d |\n",

               i + 1,

               list[i].title,

               hours,

               minutes,

               list[i].num);
    }

    printf("+------------------------------------------------------+\n");
}
void displayTop5Orders()
{

    if (listnum == 0)
    {

        printf("当前没有订单数据！\n");

        return;
    }

    int limit = (listnum > 5) ? 5 : listnum;

    printf("\n--- 最近/前 %d 个订单 ---\n", limit);

    for (int i = 0; i < limit; i++)
    {

        int hours = list[i].deadline / 60;

        int minutes = list[i].deadline % 60;

        printf("标题: %-15s | 截止时间: %02d:%02d\n",

               list[i].title,

               hours,

               minutes);
    }

    printf("--------------------------\n");
}
int check_format(const char *str)
{
    if (str == NULL)
        return 0;

    const char *comma = strchr(str, ',');

    if (comma == NULL || comma == str)
    {
        return 0;
    }

    const char *time_part = comma + 1;
    size_t time_len = strlen(time_part);

    if (time_len != 5)
    {
        return 0;
    }

    if (!isdigit((unsigned char)time_part[0]) ||
        !isdigit((unsigned char)time_part[1]) ||
        time_part[2] != ':' ||
        !isdigit((unsigned char)time_part[3]) ||
        !isdigit((unsigned char)time_part[4]))
    {
        return 0;
    }

    int hour = (time_part[0] - '0') * 10 + (time_part[1] - '0');
    int minute = (time_part[3] - '0') * 10 + (time_part[4] - '0');

    if (hour < 0 || hour > 23)
        return 0;
    if (minute < 0 || minute > 59)
        return 0;

    return 1;
}

int main(void)
{
    system("chcp 65001");
    int zongh;
    HashTable *ht;

    const char *filename = "orders.txt";
    initlist(filename);
    ht = hashtable_create_from_file(filename);

    quickSortOrders(list, 0, listnum - 1);

l0:
    printf("|        外卖信息管理系统               |\n");
    printf("|         1.查询全部订单               |\n");
    printf("|         2.显示订单表                |\n");
    printf("|         3.查找柜号                  |\n");
    printf("|         4.取件                     |\n");
    printf("|         5.投件                     |\n");
    printf("|         6.退出系统                  |\n");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';
    if (strlen(input) == 1 && input[0] >= '1' && input[0] <= '6')
    {
        zongh = input[0] - '0';
    }
    else
    {
        printf("输入错误\n");
        goto l0;
    }
    switch (zongh)
    {
    case 1:
    l1:
        displayOrders();
        printf("|         1.返回上一目录               |\n");
        printf("|         2.退出系统                   |\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 1 && input[0] >= '1' && input[0] <= '6')
        {
        }
        else
        {
            printf("输入错误\n");
            goto l1;
        }

        if (input[0] == '1')
            goto l0;
        else
            return 0;

    case 2:
    l2:
        displayTop5Orders();
        printf("|         1.返回上一目录               |\n");
        printf("|         2.退出系统                   |\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 1 && input[0] >= '1' && input[0] <= '6')
        {
        }
        else
        {
            printf("输入错误\n");
            goto l2;
        }

        if (input[0] == '1')
            goto l0;
        else
            return 0;

    case 3:
        printf("请输入单号\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        int guin;            // delete
        int *guinum = &guin; // delete

        res = findCabinetNum(input, guinum); // res=hashtable_query(ht,input);
        if (res == 0)                        // if (res == -1)
        {
            printf("没有对应单号\n");
            goto l0;
        }
        else
        {
            printf("%d\n", *guinum); // printf("%d\n", res);
            goto l0;
        }
    case 4:
        printf("请输入要取件的单号\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        res = hashtable_pick(ht, input);
        if (res == -1)
        {
            printf("没有对应单号\n");
            goto l0;
        }
        else
        {
            int t = deleteByDeadline(res);
            if (t == 0)
            {
                printf("ssss\n");
                return 1;
            }

            printf("删除成功\n");
            goto l0;
        }
    case 5:
    l3:
        printf("请输入要添加的单号和截止时间。格式：单号,时间\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        int a = check_format(input);
        if (a == 0)
        {
            printf("格式错误\n");
            goto l0;
        }

        struct order2 temp;
        char *token;
        token = strtok(input, ",");
        strcpy(temp.title, token);
        token = strtok(NULL, "\0");
        temp.deadline = timeStringToMinutes(token);
        res = hashtable_order(ht, temp.title, temp.deadline);
        if (res == -1)
        {
            printf("无空闲柜子\n");
            goto l0;
        }
        else if (res == -2)
        {
            printf("输入不合法\n");
            goto l3;
        }
        else
        {
            temp.num = res;
            insertByDeadline(temp);
            printf("添加成功\n");
            goto l0;
        }

    case 6:
        hashtable_free(ht);
        return 0;
    default:
        printf("输入错误\n");
        goto l0;
    }
}