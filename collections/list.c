#include "list.h"

#include "ulility.h"

#include <stdlib.h>
#include <string.h>

struct list_node {
    void* data;

    list_node_t* prev;
    list_node_t* next;
};

struct list {
    size_t size;
    size_t data_size;
    list_node_t* base;
};

static list_node_t* list_node_create(const void* data, const size_t data_size, list_node_t* prev, list_node_t* next) {
    list_node_t* node = (list_node_t*)malloc(sizeof(list_node_t) + data_size);
    if (!node) {
        return NULL;
    }
    node->prev = prev;
    node->next = next;
    node->prev->next = node->next->prev = node;
    node->data = (void*)(node + 1);
    memcpy(node->data, data, data_size);

    return node;
}

static list_node_t* list_node_create_default(void* memory) {
    list_node_t* node = (list_node_t*)memory;
    node->next = node;
    node->prev = node;
    node->data = NULL;

    return node;
}

static inline void list_node_destroy(list_node_t* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
    free(node);
}

static inline list_node_t* list_tail(const list_t* list) {
    return list->base->prev;
}

static list_node_t* list_partition(const list_compare_func_t compare, list_node_t* left, list_node_t* right) {
    list_node_t* i = left;
    for (list_node_t* j = i; j != right; ++j) {
        if (compare(j->data, right->data) <= 0) {
            SWAP(void*, i->data, j->data);
            ++i;
        }
    }
    SWAP(void*, i->data, right->data);
    return i;
}

list_node_t* list_node_next(const list_node_t* node) {
    return node->next;
}

list_node_t* list_node_prev(const list_node_t* node) {
    return node->prev;
}

void* list_node_data(const list_node_t* node) {
    return node->data;
}

list_node_t* list_begin(const list_t* list) {
    return list->base->next;
}

void* list_front(const list_t* list) {
    return list_begin(list)->data;
}

void* list_back(const list_t* list) {
    return list_tail(list)->data;
}

list_node_t* list_end(const list_t* list) {
    return list->base;
}

list_t* list_create(const size_t data_size) {
    list_t* list = (list_t*)malloc(sizeof(list_t) + sizeof(list_node_t));
    if (!list) {
        return NULL;
    }
    list->base = list_node_create_default(list + 1);
    list->size = 0;
    list->data_size = data_size;

    return list;
}

void list_destroy(list_t* list) {
    list_clear(list);
    free(list);
}

void list_clear(list_t* list) {
    while (!list_empty(list)) {
        list_node_t* next = list->base->next->next;
        list_node_destroy(list->base->next);
        list->base->next = next;
    }
    list->size = 0;
}

void list_swap(list_t* list1, list_t* list2) {
    SWAP(list_node_t*, list1->base, list2->base);
    SWAP(size_t, list1->size, list2->size);
    SWAP(size_t, list1->data_size, list2->data_size);
}

size_t list_size(const list_t* list) {
    return list->size;
}

bool list_empty(const list_t* list) {
    return list->base == list->base->next;
}

list_node_t* list_insert(list_t* list, list_node_t* node, const void* data) {
    node = list_node_create(data, list->data_size,  node->prev, node);
    if (!node) {
        return NULL;
    }
    ++list->size;
    return node;
}

bool list_push_front(list_t* list, const void* data) {
    if (!list_node_create(data, list->data_size, list->base, list->base->next)) {
        return false;
    }
    ++list->size;
    return true;
}

bool list_push_back(list_t* list, const void* data) {
    if (!list_node_create(data, list->data_size, list->base->prev, list->base)) {
        return false;
    }
    ++list->size;
    return true;
}

void list_erase(list_t* list, list_node_t* node) {
    list_node_destroy(node);
    --list->size;
}

void list_pop_front(list_t* list) { list_erase(list, list_begin(list)); };

void list_pop_back(list_t* list) { list_erase(list, list_tail(list)); }

void list_qsort(list_t* list, const list_compare_func_t compare, list_node_t* left, list_node_t* right) {
    if (left == right || left == list_end(list) || right == list_end(list) || left == list_tail(list)) {
        return;
    }
    const list_node_t* pivot = list_partition(compare, left, right);
    list_qsort(list, compare, left, pivot->prev);
    list_qsort(list, compare, pivot->next, right);
}

void list_qsort_all(list_t* list, const list_compare_func_t compare) {
    return list_qsort(list, compare, list_begin(list), list_end(list));
}

list_t* list_merge(list_t* list1, list_t* list2, const list_compare_func_t compare) {
    if (list1 == list2 || list1->data_size != list2->data_size) {
        return NULL;
    }
    list_t* result = list_create(list1->data_size);
    if (!result) {
        return NULL;
    }
    while (!list_empty(list1) || !list_empty(list2)) {
        const void* front1 = list_front(list1);
        const void* front2 = list_front(list2);

        if (list_empty(list2) || compare(front1, front2) < 0) {
            if (!list_push_back(result, front1)) {
                list_destroy(result);
                return NULL;
            }
            list_pop_front(list1);
        } else {
            if (!list_push_back(result, front2)) {
                list_destroy(result);
                return NULL;
            }
            list_pop_front(list2);
        }
    }
    return result;
}

void list_unique(list_t* list, const list_compare_func_t compare) {
    list_node_t* curr = list_begin(list);
    list_node_t* next = curr;
    while (next != list_end(list)) {
        next = list_node_next(next);
        if (compare(next->data, curr->data) == 0) {
            next = list_node_prev(next);
            list_node_t* tmp = next;
            list_erase(list, tmp);
        }
        if (next == list_tail(list)) {
            curr = list_node_next(curr);
            next = curr;
        }
    }
}

void list_splice(list_t* list1, list_t* list2, list_node_t* node) {
    node->prev->next = list2->base->next;
    list2->base->next->prev = node->prev;

    node->prev = list2->base->prev;
    list2->base->prev->next = node;

    list2->base->next = list2->base;
    list2->base->prev = list2->base;

    list1->size += list2->size;
    list2->size = 0;
}

void list_reverse(const list_t* list) {
    SWAP(list_node_t*, list->base->next, list->base->prev);
    for(list_node_t* node = list_begin(list); node != list_end(list); node = list_node_next(node)) {
        SWAP(list_node_t*, node->next, node->prev);
    }
}