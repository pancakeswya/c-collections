#include "hash_table.h"

#include <stdlib.h>
#include <string.h>

struct hashtable_bucket {
    void* data;

    size_t hash;
    hashtable_bucket_t* next;
};

struct hashtable {
    hashtable_bucket_t** buckets;

    size_t bucket_count;
    size_t size;
    size_t data_size;

    hashtable_hash_func_t hash;
    hashtable_compare_func_t compare;
    hashtable_get_key_func_t get_key;
};

static hashtable_bucket_t* bucket_create(const void* data, const size_t data_size, const size_t hash) {
    hashtable_bucket_t* bucket = (hashtable_bucket_t*)malloc(sizeof(hashtable_bucket_t) + data_size);
    if (!bucket) {
        return NULL;
    }
    bucket->data = (void*)(bucket + 1);
    memcpy(bucket->data, data, data_size);
    bucket->hash = hash;
    bucket->next = NULL;

    return bucket;
}

static inline void bucket_destroy(hashtable_bucket_t* bucket) {
    free(bucket);
}

static size_t hash_key(const hashtable_t* hash_table, const void* key) {
    size_t h = hash_table->hash(key);

    h += ~(h << 9);
    h ^= h >> 14;
    h += h << 4;
    h ^= h >> 10;

    return h;
}

static size_t calculate_index(const size_t bucket_count, const size_t hash) {
    return hash & (bucket_count - 1);
}

static bool expand_if_necessary(hashtable_t* hash_table) {
    if (hash_table->size > hash_table->bucket_count * 3 / 4) {
        const size_t new_bucket_count = hash_table->bucket_count << 1;
        hashtable_bucket_t** new_buckets = (hashtable_bucket_t**)malloc(sizeof(hashtable_bucket_t*) * new_bucket_count);
        if (new_buckets == NULL) {
            return false;
        }
        for (size_t i = 0; i < hash_table->bucket_count; ++i) {
            for (hashtable_bucket_t* bucket = hash_table->buckets[i], *next; bucket != NULL; bucket = next) {
                next = bucket->next;
                const size_t index = calculate_index(new_bucket_count, bucket->hash);
                bucket->next = new_buckets[index];
                new_buckets[index] = bucket;
            }
        }
        free(hash_table->buckets);

        hash_table->buckets = new_buckets;
        hash_table->bucket_count = new_bucket_count;
    }
    return true;
}

static inline bool equal_keys(
    const hashtable_t* hash_table,
    const void* key_1,
    const size_t hash_1,
    const void* key_2,
    const size_t hash_2
) {
    return hash_1 == hash_2 || hash_table->compare(key_1, key_2) == 0;
}

static hashtable_bucket_t* bucket_next(const hashtable_t* hashtable, const size_t index) {
    for (size_t i = index; i < hashtable->bucket_count; ++i) {
        hashtable_bucket_t* bucket = hashtable->buckets[i];
        if (bucket != NULL) {
            return bucket;
        }
    }
    return NULL;
}

bool hashtable_iterate(const hashtable_t* hashtable, hashtable_bucket_t** bucket_ptr) {
    hashtable_bucket_t* bucket = *bucket_ptr;
    if (bucket == NULL) {
        if (hashtable->size == 0) {
            return false;
        }
        *bucket_ptr = bucket_next(hashtable, 0);
        return true;
    }
    if (bucket->next != NULL) {
        *bucket_ptr = bucket->next;
        return true;
    }
    const size_t index = calculate_index(hashtable->bucket_count, bucket->hash);
    bucket = bucket_next(hashtable, index + 1);
    *bucket_ptr = bucket;

    return bucket != NULL;
}

void* hashtable_bucket_data(const hashtable_bucket_t* bucket) {
    return bucket->data;
}

hashtable_t* hashtable_create(
    const size_t data_size,
    const hashtable_hash_func_t hash,
    const hashtable_compare_func_t compare,
    const hashtable_get_key_func_t get_key
) {
    return hashtable_create_with_capacity(data_size, 0, hash, compare, get_key);
}

hashtable_t* hashtable_create_with_capacity(
    const size_t data_size,
    const size_t cap,
    const hashtable_hash_func_t hash,
    const hashtable_compare_func_t compare,
    const hashtable_get_key_func_t get_key
) {
    hashtable_t* hash_table = (hashtable_t*)malloc(sizeof(hashtable_t));
    if (!hash_table) {
        return NULL;
    }
    const size_t bucket_count = 1 << (cap * 4 / 3);
    hashtable_bucket_t** buckets = (hashtable_bucket_t**)malloc(sizeof(hashtable_bucket_t*) * bucket_count);
    if (buckets == NULL) {
        free(hash_table);
        return NULL;
    }
    hash_table->size = 0;
    hash_table->bucket_count = bucket_count;
    hash_table->buckets = buckets;
    hash_table->hash = hash;
    hash_table->compare = compare;
    hash_table->get_key = get_key;
    hash_table->data_size = data_size;

    return hash_table;
}

void hashtable_destroy(hashtable_t* hash_table) {
    hashtable_clear(hash_table);
    free(hash_table);
}

void hashtable_clear(hashtable_t* hash_table) {
    for (size_t i = 0; i < hash_table->bucket_count; ++i) {
        for (hashtable_bucket_t* bucket = hash_table->buckets[i]; bucket != NULL;) {
            hashtable_bucket_t* next = bucket->next;
            bucket_destroy(bucket);
            bucket = next;
        }
    }
    free(hash_table->buckets);
    hash_table->buckets = NULL;
    hash_table->size = 0;
    hash_table->bucket_count = 0;
}

size_t hashtable_size(const hashtable_t* hash_table) {
    return hash_table->size;
}

size_t hashtable_capacity(const hashtable_t* hash_table) {
    return hash_table->bucket_count * 3 / 4;
}

bool hashtable_empty(const hashtable_t* hash_table) {
    return hash_table->size == 0;
}

bool hashtable_insert(hashtable_t* hash_table, const void* data) {
    const void* key = hash_table->get_key(data);
    const size_t hash = hash_key(hash_table, key);

    const size_t index = calculate_index(hash_table->bucket_count, hash);
    hashtable_bucket_t** bucket_ptr = hash_table->buckets + index;
    for (;;) {
        hashtable_bucket_t* bucket = *bucket_ptr;
        if (bucket == NULL) {
            *bucket_ptr = bucket_create(data, hash_table->data_size, hash);
            if (*bucket_ptr == NULL) {
                return false;
            }
            ++hash_table->size;
            if (!expand_if_necessary(hash_table)) {
                bucket_destroy(*bucket_ptr);
                return false;
            }
            return true;
        }
        if (equal_keys(hash_table, hash_table->get_key(bucket->data), bucket->hash, key, hash)) {
            memcpy(bucket->data, data, hash_table->data_size);
            return true;
        }
        bucket_ptr = &bucket->next;
    }
}

void hashtable_erase(hashtable_t* hash_table, const void* key) {
    const size_t hash = hash_key(hash_table, key);
    const size_t index = calculate_index(hash_table->bucket_count, hash);

    hashtable_bucket_t** bucket_ptr = hash_table->buckets + index;

    for (hashtable_bucket_t* bucket = *bucket_ptr; bucket != NULL; bucket = bucket->next, *bucket_ptr = bucket) {
        if (equal_keys(hash_table, hash_table->get_key(bucket->data), bucket->hash, key, hash)) {
            *bucket_ptr = bucket->next;
            bucket_destroy(bucket);
            --hash_table->size;
            return;
        }
    }
}

void* hashtable_find(const hashtable_t* hash_table, const void* key) {
    const size_t hash = hash_key(hash_table, key);
    const size_t index = calculate_index(hash_table->bucket_count, hash);

    for(const hashtable_bucket_t* bucket = hash_table->buckets[index]; bucket != NULL; bucket = bucket->next) {
        if (equal_keys(hash_table, hash_table->get_key(bucket->data), bucket->hash, key, hash)) {
            return bucket->data;
        }
    }
    return NULL;
}