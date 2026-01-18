#include "my_dsp.h"
#include <stdio.h>
#include <string.h>

// 示例比较函数，用于整数比较
int compare_int(const void *a, const void *b) {
    int int_a = *(const int*)a;
    int int_b = *(const int*)b;
    
    if (int_a < int_b) return -1;
    if (int_a > int_b) return 1;
    return 0;
}

// 示例比较函数，用于字符串比较
int compare_string(const void *a, const void *b) {
    return strcmp((const char*)a, (const char*)b);
}

int main() {
    // 创建一个整数链表
    LinkedList int_list;
    linked_list_init(&int_list, sizeof(int));
    
    // 添加一些整数
    int val1 = 10, val2 = 20, val3 = 30;
    linked_list_push_back(&int_list, &val1);
    linked_list_push_back(&int_list, &val2);
    linked_list_push_back(&int_list, &val3);
    
    printf("链表大小: %u\n", linked_list_size(&int_list));
    
    // 遍历链表并打印值
    Node *current = int_list.head;
    printf("链表内容: ");
    while (current != NULL) {
        printf("%d ", *(int*)current->data);
        current = current->next;
    }
    printf("\n");
    
    // 查找元素
    int search_val = 20;
    Node *found = linked_list_find(&int_list, &search_val, compare_int);
    if (found != NULL) {
        printf("找到了值: %d\n", *(int*)found->data);
    } else {
        printf("未找到值: %d\n", search_val);
    }
    
    // 删除头部元素
    linked_list_pop_front(&int_list);
    printf("删除头部元素后的大小: %u\n", linked_list_size(&int_list));
    
    // 销毁链表
    linked_list_destroy(&int_list);
    
    return 0;
}