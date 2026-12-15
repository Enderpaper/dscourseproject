#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define HASHLOG 14
#define LOCKER_COUNT 65536
typedef unsigned short htsize;

/* 字符串哈希（DJB2） */
htsize hash_string(const char *str)
{
    htsize hash = 5381;
    unsigned char c;
    while ((c = (unsigned char)(*str++)) != '\0')
    {
        hash = hash * 33 + c;
    }
    return hash;
}
typedef struct order order;
struct order
{
    char title[30];
    int num;
    int deadline;
    int alive;
};
typedef struct HashTable
{
    order pool[1 << (HASHLOG + 2)];
    unsigned size;
    int used[1 << HASHLOG];
} HashTable;
/* 工具函数将 "HH:MM" 转为分钟数，非法返回 -1 */
int ht_time_to_minutes(const char *time_str)
{
    if (time_str == NULL)
    {
        return -1;
    }
    int hours = 0, minutes = 0;
    if (sscanf(time_str, "%d:%d", &hours, &minutes) != 2)
    {
        return -1;
    }
    if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59)
    {
        return -1;
    }
    return hours * 60 + minutes;
} /* 修改节点数据，成功返回 0 */
// 将柜号转成数字，非法返回 -1
int ht_str_to_num(char *str)
{
    if (str == NULL)
    {
        return -1;
    }
    int num = 0;
    sscanf(str, "%d", &num);
    if (num < 0 || num >= LOCKER_COUNT)
    {
        return -1;
    }
    return num;
}
HashTable *hashtable_create_from_file(const char *filename)
{
    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    memset(ht, 0, sizeof(HashTable));
    if (ht == NULL)
    {
        return NULL;
    }
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("无法打开文件！\n");
        return ht;
    }
    char line[100];
    while (fgets(line, sizeof(line), file) != NULL)
    {
        char *p = line;
        if (p[0] == '\n' || p[0] == '\0')
        {
            continue;
        }
        if (ht->size >= (1 << (HASHLOG + 2)) - 1)
        {
            printf("柜已满！\n");
            break;
        }
        char *title = strtok(p, ",");
        title[29] = 0;
        char *time = strtok(NULL, ",");
        char *num_str = strtok(NULL, "\n");
        num_str = strtok(num_str, "\r"); // 兼容win换行crlf
        int n = ht_str_to_num(num_str);
        if (title == NULL || time == NULL || n == -1)
        {
            continue;
        }
        int deadline = ht_time_to_minutes(time);
        { // mod
            htsize start = hash_string(title);
            htsize temphash = start;
            do
            {
                if (ht->pool[temphash].alive == 0)
                {
                    order *node = &ht->pool[temphash];
                    ht->size++;
                    ht->used[n] = 1;
                    strncpy(node->title, title, sizeof(node->title) - 1);
                    node->title[sizeof(node->title) - 1] = '\0';
                    node->alive = 1;
                    node->deadline = deadline;
                    node->num = n;
                    break;
                }
                temphash++;
            } while (temphash != start);
        }
    }
    fclose(file);
    return ht;
}

void hashtable_free(HashTable *ht)
{
    if (ht == NULL)
    {
        return;
    }
    free(ht);
}

order *hashtable_find(HashTable *ht, const char *title)
{
    if (ht == NULL || title == NULL || title[0] == '\0')
    {
        return NULL;
    }
    htsize idx = hash_string(title);

    while (ht->pool[idx].alive != 0)
    {
        if (strcmp(ht->pool[idx].title, title) == 0)
        {
            return &ht->pool[idx];
        }
        idx++;
    }
    return NULL;
}

int hashtable_query(HashTable *ht, const char *title)
{
    order *node = hashtable_find(ht, title);
    if (node == NULL)
    {
        return -1;
    }
    return (int)node->num;
}

int hashtable_pick(HashTable *ht, const char *title)
{
    if (ht == NULL || title == NULL || title[0] == '\0')
    {
        return -1;
    }

    htsize idx = hash_string(title);

    while (ht->pool[idx].alive != 0)
    {
        if (strcmp(ht->pool[idx].title, title) == 0)
        {
            ht->pool[idx].alive = 0;
            ht->used[ht->pool[idx].num] = 0; /* 释放柜子 */
            ht->size--;
            return ht->pool[idx].deadline;
        }
        idx++;
    }
    return -1;
}

int hashtable_order(HashTable *ht, const char *title, int ddl)
{
    if (ht == NULL || title == NULL || title[0] == '\0' || ddl < 0 || ddl >= 24 * 60 || hashtable_find(ht, title) != NULL)
    {
        return -2;
    }
    if (ht->size >= LOCKER_COUNT - 1)
        return -1;
    int free_box = -1;
    for (htsize i = ht->size; i != ht->size - 1; i++)
    {
        if (ht->used[i] == 0)
        {
            free_box = i;
            break;
        }
    }
    if (free_box == -1)
    {
        return -1;
    }
    { // mod
        htsize start = hash_string(title);
        htsize temphash = start;

        do
        {
            if (ht->pool[temphash].alive == 0)
            {
                order *node = &ht->pool[temphash];
                ht->size++;
                ht->used[free_box] = 1;
                strncpy(node->title, title, sizeof(node->title) - 1);
                node->title[sizeof(node->title) - 1] = '\0';
                node->alive = 1;
                node->deadline = ddl;
                node->num = free_box;
                return free_box;
            }
            temphash++;
        } while (temphash != start);
    }

    return -1;
}