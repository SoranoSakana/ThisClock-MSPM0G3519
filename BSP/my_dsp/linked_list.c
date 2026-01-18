#include "linked_list.h"
#include <stdlib.h>
#include <string.h>

bool linked_list_init(LinkedList *list, uint32_t data_size) {
    if (list == NULL || data_size == 0) {
        return false;
    }
    
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    list->data_size = data_size;
    
    return true;
}

void linked_list_destroy(LinkedList *list) {
    if (list == NULL) {
        return;
    }
    
    Node *current = list->head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        if (temp->data != NULL) {
            free(temp->data);
        }
        free(temp);
    }
    
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

static Node* create_node(const void *data, uint32_t data_size) {
    if (data == NULL || data_size == 0) {
        return NULL;
    }
    
    Node *new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        return NULL;
    }
    
    new_node->data = malloc(data_size);
    if (new_node->data == NULL) {
        free(new_node);
        return NULL;
    }
    
    memcpy(new_node->data, data, data_size);
    new_node->next = NULL;
    
    return new_node;
}

bool linked_list_push_front(LinkedList *list, const void *data) {
    if (list == NULL || data == NULL) {
        return false;
    }
    
    Node *new_node = create_node(data, list->data_size);
    if (new_node == NULL) {
        return false;
    }
    
    if (list->head == NULL) {
        // 如果链表为空
        list->head = new_node;
        list->tail = new_node;
    } else {
        // 插入到头部
        new_node->next = list->head;
        list->head = new_node;
    }
    
    list->size++;
    return true;
}

bool linked_list_push_back(LinkedList *list, const void *data) {
    if (list == NULL || data == NULL) {
        return false;
    }
    
    Node *new_node = create_node(data, list->data_size);
    if (new_node == NULL) {
        return false;
    }
    
    if (list->head == NULL) {
        // 如果链表为空
        list->head = new_node;
        list->tail = new_node;
    } else {
        // 添加到尾部
        list->tail->next = new_node;
        list->tail = new_node;
    }
    
    list->size++;
    return true;
}

bool linked_list_pop_front(LinkedList *list) {
    if (list == NULL || list->head == NULL) {
        return false;
    }
    
    Node *node_to_remove = list->head;
    list->head = list->head->next;
    
    if (list->head == NULL) {
        // 如果删除后链表变空
        list->tail = NULL;
    }
    
    if (node_to_remove->data != NULL) {
        free(node_to_remove->data);
    }
    free(node_to_remove);
    
    list->size--;
    return true;
}

bool linked_list_pop_back(LinkedList *list) {
    if (list == NULL || list->head == NULL) {
        return false;
    }
    
    if (list->head == list->tail) {
        // 只有一个节点
        if (list->head->data != NULL) {
            free(list->head->data);
        }
        free(list->head);
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;
        return true;
    }
    
    // 找到倒数第二个节点
    Node *current = list->head;
    while (current->next != list->tail) {
        current = current->next;
    }
    
    // 删除最后一个节点
    if (list->tail->data != NULL) {
        free(list->tail->data);
    }
    free(list->tail);
    
    list->tail = current;
    list->tail->next = NULL;
    list->size--;
    
    return true;
}

uint32_t linked_list_size(const LinkedList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->size;
}

bool linked_list_empty(const LinkedList *list) {
    if (list == NULL) {
        return true;
    }
    return list->size == 0;
}

Node* linked_list_find(LinkedList *list, const void *data, int (*compare_func)(const void *, const void *)) {
    if (list == NULL || data == NULL || compare_func == NULL) {
        return NULL;
    }
    
    Node *current = list->head;
    while (current != NULL) {
        if (compare_func(current->data, data) == 0) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

void* linked_list_front(const LinkedList *list) {
    if (list == NULL || list->head == NULL) {
        return NULL;
    }
    return list->head->data;
}

void* linked_list_back(const LinkedList *list) {
    if (list == NULL || list->tail == NULL) {
        return NULL;
    }
    return list->tail->data;
}