#ifndef RB_TREE_H_
#define RB_TREE_H_

#include <stdbool.h>
#include <stddef.h>

typedef struct rbtree rbtree_t;
typedef struct rbtree_node rbtree_node_t;

typedef int(*rbtree_compare_func_t)(const void* key1, const void* key2);
typedef const void*(*rbtree_get_key_func_t)(const void* data);

extern rbtree_node_t* rbtree_node_next(rbtree_node_t* node);
extern rbtree_node_t* rbtree_node_prev(rbtree_node_t* node);
extern void* rbtree_node_data(const rbtree_node_t* node);

extern rbtree_node_t* rbtree_begin(const rbtree_t* tree);
extern rbtree_node_t* rbtree_end(const rbtree_t* tree);

extern rbtree_t* rbtree_create(size_t data_size, rbtree_compare_func_t compare, rbtree_get_key_func_t get_key);
extern void rbtree_destroy(rbtree_t* tree);
extern void rbtree_clear(rbtree_t* tree);

extern size_t rbtree_size(const rbtree_t* tree);
extern bool rbtree_empty(const rbtree_t* tree);

extern void rbtree_tree_erase_iter(rbtree_t* tree, rbtree_node_t* node);
extern void rbtree_erase(rbtree_t* tree, const void* key);
extern bool rbtree_insert_unique(rbtree_t* tree, const void* data);
extern bool rbtree_insert_equal(rbtree_t* tree, const void* data);
extern rbtree_node_t* rbtree_find(const rbtree_t* tree, const void* key);
extern rbtree_node_t* rbtree_equal_range(const rbtree_t* tree, const void* key, rbtree_node_t** end);
extern rbtree_node_t* rbtree_upper_bound(const rbtree_t* tree, const void* key);
extern rbtree_node_t* rbtree_lower_bound(const rbtree_t* tree, const void* key);

#endif // RB_TREE_H_
