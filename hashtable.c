#include "hashtable.h"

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
    if (sscanf(str, "%d", &num) != 1)
    {
        return -1;
    }
    if (num < 0 || num >= LOCKER_COUNT)
    {
        return -1;
    }
    return num;
}
HashTable *hashtable_create_from_file(const char *filename)
{
    HashTable *ht = (HashTable *)calloc(1, sizeof(HashTable)); // 查到说calloc会自动初始化为0
    // memset(ht, 0, sizeof(HashTable));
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
        line[strcspn(line, "\r\n")] = '\0'; // 去掉换行符，同时兼容CRLF和LF
        char *p = line;
        if (p[0] == '\n' || p[0] == '\0')
        {
            continue;
        }
        if (ht->size >= (1 << (HASHLOG)) - 1)
        {
            printf("柜已满！\n");
            break;
        }
        char *title = strtok(p, ","); // 本质返回p某处的指针
        char *time = strtok(NULL, ",");
        /*
        //已弃用
        char *num_str = strtok(NULL, "\n");
        num_str = strtok(num_str, "\r"); // 兼容win换行crlf
        */
        char *num_str = strtok(NULL, "");
        int n = ht_str_to_num(num_str);
        if (title == NULL || time == NULL || n == -1)
        {
            continue;
        }
        // 随后的strncpy已保证字符串有结束符，手动修改反而可能越界
        // title[29] = 0;
        int deadline = ht_time_to_minutes(time);
        if (deadline == -1)
        {
            continue;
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
    htsize idx = hash_string(title), start = idx;
    do
    {
        if (ht->pool[idx].alive != 0)
        {
            break;
        }
        if (ht->pool[idx].alive == 1 && strcmp(ht->pool[idx].title, title) == 0)
        {
            return &ht->pool[idx];
        }
        idx++;
    } while (idx != start);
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

    htsize idx = hash_string(title), start = idx;

    do
    {
        if (ht->pool[idx].alive == 0)
        {
            break;
        }
        if (ht->pool[idx].alive == 1 && strcmp(ht->pool[idx].title, title) == 0)
        {
            ht->pool[idx].alive = 2;
            ht->used[ht->pool[idx].num] = 0; /* 释放柜子 */
            ht->size--;
            return ht->pool[idx].deadline;
        }
        idx++;
    } while (idx != start);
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
    for (int i = 0; i < LOCKER_COUNT; i++)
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
            if (ht->pool[temphash].alive == 0 || ht->pool[temphash].alive == 2)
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
