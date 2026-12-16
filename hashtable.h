#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define HASHLOG 16
#define LOCKER_COUNT 65536
typedef unsigned short htsize;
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
    order pool[1 << HASHLOG];
    unsigned size;
    int used[1 << HASHLOG];
} HashTable;

HashTable *hashtable_create_from_file(const char *filename);    // 从文件创建哈希表，参数文件名，返回值哈希表指针，打不开文件输出"无法打开文件！\n"并返回空哈希表，无法创建哈希表返回空指针
void hashtable_free(HashTable *ht);                             // 释放哈希表内存
int hashtable_order(HashTable *ht, const char *title, int ddl); // 添加指定信息的订单。参数哈希表指针，订单号，时间数字。返回分配的柜号，输入不合法-2/无空闲返回-1
int hashtable_pick(HashTable *ht, const char *title);           // 删除指定单号的订单。参数哈希表指针，订单号。返回订单截止时间，哈希表为空/字符串为空/找不到节点返回-1。
int hashtable_query(HashTable *ht, const char *title);          // 按单号查询柜号，正常返回柜号，找不到返回-1

#endif /* HASHTABLE_H */
