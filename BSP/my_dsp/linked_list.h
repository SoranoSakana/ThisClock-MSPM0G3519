#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdint.h>
#include <stdbool.h>

// 定义链表节点的数据类型，使用void指针以支持多种数据类型
typedef struct Node {
    void *data;                    // 存储数据的指针
    struct Node *next;             // 指向下一个节点的指针
} Node;

// 定义链表结构体
typedef struct LinkedList {
    Node *head;                    // 头节点指针
    Node *tail;                    // 尾节点指针
    uint32_t size;                 // 链表大小
    uint32_t data_size;            // 单个数据元素的大小
} LinkedList;

// 函数声明

/**
 * @brief 初始化链表
 * @param list 指向链表结构体的指针
 * @param data_size 数据元素的大小（字节）
 * @return true 成功，false 失败
 */
bool linked_list_init(LinkedList *list, uint32_t data_size);

/**
 * @brief 销毁链表并释放内存
 * @param list 指向链表结构体的指针
 */
void linked_list_destroy(LinkedList *list);

/**
 * @brief 在链表头部插入元素
 * @param list 指向链表结构体的指针
 * @param data 要插入的数据
 * @return true 成功，false 失败
 */
bool linked_list_push_front(LinkedList *list, const void *data);

/**
 * @brief 在链表尾部插入元素
 * @param list 指向链表结构体的指针
 * @param data 要插入的数据
 * @return true 成功，false 失败
 */
bool linked_list_push_back(LinkedList *list, const void *data);

/**
 * @brief 删除链表头部元素
 * @param list 指向链表结构体的指针
 * @return true 成功，false 失败
 */
bool linked_list_pop_front(LinkedList *list);

/**
 * @brief 删除链表尾部元素
 * @param list 指向链表结构体的指针
 * @return true 成功，false 失败
 */
bool linked_list_pop_back(LinkedList *list);

/**
 * @brief 获取链表大小
 * @param list 指向链表结构体的指针
 * @return 链表中元素的数量
 */
uint32_t linked_list_size(const LinkedList *list);

/**
 * @brief 判断链表是否为空
 * @param list 指向链表结构体的指针
 * @return true 空，false 非空
 */
bool linked_list_empty(const LinkedList *list);

/**
 * @brief 查找指定数据的节点
 * @param list 指向链表结构体的指针
 * @param data 要查找的数据
 * @param compare_func 比较函数指针，返回0表示相等
 * @return 找到的节点指针，未找到返回NULL
 */
Node* linked_list_find(LinkedList *list, const void *data, int (*compare_func)(const void *, const void *));

/**
 * @brief 获取链表头部元素
 * @param list 指向链表结构体的指针
 * @return 指向头部数据的指针，如果链表为空则返回NULL
 */
void* linked_list_front(const LinkedList *list);

/**
 * @brief 获取链表尾部元素
 * @param list 指向链表结构体的指针
 * @return 指向尾部数据的指针，如果链表为空则返回NULL
 */
void* linked_list_back(const LinkedList *list);

#endif // LINKED_LIST_H