#ifndef HASH_TABLE_H_
#define HASH_TABLE_H_

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct hashtable hashtable_t;
typedef struct hashtable_bucket hashtable_bucket_t;

typedef uint64_t(*hashtable_hash_func_t)(const void* key);
typedef const void*(*hashtable_get_key_func_t)(const void* data);
typedef int(*hashtable_compare_func_t)(const void* key1, const void* key2);

extern bool hashtable_iterate(const hashtable_t* hashtable, hashtable_bucket_t** bucket_ptr);
extern void* hashtable_bucket_data(const hashtable_bucket_t* bucket);

extern hashtable_t* hashtable_create(
    size_t data_size,
    hashtable_hash_func_t hash,
    hashtable_compare_func_t compare,
    hashtable_get_key_func_t get_key
);
extern hashtable_t* hashtable_create_with_capacity(
    size_t data_size,
    size_t cap,
    hashtable_hash_func_t hash,
    hashtable_compare_func_t compare,
    hashtable_get_key_func_t get_key
);
extern void hashtable_destroy(hashtable_t* hash_table);
extern void hashtable_clear(hashtable_t* hash_table);

extern size_t hashtable_size(const hashtable_t* hash_table);
extern size_t hashtable_capacity(const hashtable_t* hash_table);
extern bool hashtable_empty(const hashtable_t* hash_table);

extern bool hashtable_insert(hashtable_t* hash_table, const void* data);
extern void hashtable_erase(hashtable_t* hash_table, const void* key);
extern void* hashtable_find(const hashtable_t* hash_table, const void* key);

#endif // HASH_TABLE_H_
