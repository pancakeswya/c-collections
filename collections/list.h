#ifndef LIST_H_
#define LIST_H_

#include <stdbool.h>
#include <stddef.h>

typedef struct list_node list_node_t;
typedef struct list list_t;
typedef int(*list_compare_func_t)(const void* key1, const void* key2);

extern list_node_t* list_node_next(const list_node_t* node);
extern list_node_t* list_node_prev(const list_node_t* node);
extern void* list_node_data(const list_node_t* node);

extern list_node_t* list_begin(const list_t* list);
extern list_node_t* list_end(const list_t* list);

extern void* list_front(const list_t* list);
extern void* list_back(const list_t* list);

extern list_t* list_create(size_t data_size);
extern void list_destroy(list_t* list);
extern void list_clear(list_t* list);
extern void list_swap(list_t* list1, list_t* list2);

extern size_t list_size(const list_t* list);
extern bool list_empty(const list_t* list);

extern list_node_t* list_insert(list_t* list, list_node_t* node, const void* data);
extern bool list_push_front(list_t* list, const void* data);
extern bool list_push_back(list_t* list, const void* data);
extern void list_erase(list_t* list, list_node_t* node);
extern void list_pop_front(list_t* list);
extern void list_pop_back(list_t* list);

extern void list_qsort(list_t* list, list_compare_func_t compare, list_node_t* left, list_node_t* right);
extern void list_qsort_all(list_t* list, list_compare_func_t compare);
extern list_t* list_merge(list_t* list1, list_t* list2, list_compare_func_t compare);
extern void list_unique(list_t* list, const list_compare_func_t compare);

extern void list_splice(list_t* list1, list_t* list2, list_node_t* node);
extern void list_reverse(const list_t* list);

#endif // LIST_H_
