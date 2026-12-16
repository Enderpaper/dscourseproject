# 更新日志
## 1216.01
### 调整
- 重命名1.h，并分为hashtable.h,hashtable.c  
### 修复
- 哈希表线性探测法修改判断逻辑，引入墓碑状态防止查找失效  
- 匹配used数组容量和LOCKER_COUNT，防止used越界
- 修复空闲柜号查找循环（哈希表size用int存储，若size为0会死循环，其他情况会漏掉最后一个位置，改为顺序查找）（之前默认表不会满，必存在0，然而多次重分配会出现只有1，2）  
- malloc分配失败memset会崩溃，改为calloc
- 删除强制截断，strtok本质返回原数组指针，强制修改title[29] = 0可能影响其他数据。
- 未校验非法时间
- 添加free，switch的default操作。修复main中未free哈希表，输入非法字符会直接结束程序的问题  
- 修复ht_str_to_num失败num不变会返回合法值0的问题
- 修改兼容CRLF和LF的方式