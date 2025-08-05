#include "darray.h"

#include <stdlib.h>
#include <string.h>

struct darray {
    char* start;
    char* finish;
    char* capacity;

    size_t data_size;
};

static inline bool storage_is_full(const darray_t* darray) {
    return darray->finish == darray->capacity;
}

static bool reallocate_storage(darray_t* darray, const size_t new_cap) {
    const size_t old_size = darray_size(darray);
    const size_t new_size = new_cap < old_size ? new_cap : old_size;
    char* new_start = (char*)realloc(darray->start, new_cap);
    if (!new_start) {
        return false;
    }
    darray->start = new_start;
    darray->finish = new_start + new_size;
    darray->capacity = new_start + new_cap;

    return true;
}

static inline bool grow_storage(darray_t* darray) {
    const size_t old_cap = darray_capacity(darray);
    const size_t new_cap = old_cap == 0 ? 1 : old_cap * 2;
    return reallocate_storage(darray, new_cap);
}

static inline char* make_gap(darray_t* darray, const size_t offset) {
    if (storage_is_full(darray) && !grow_storage(darray)) {
        return NULL;
    }
    char* new_pos = darray->start + offset;
    const size_t size = darray->finish - new_pos;
    memmove(new_pos, darray->finish, size);

    return new_pos;
}

static bool shrink_storage(darray_t* darray, const size_t new_cap) {
    return reallocate_storage(darray, new_cap);
}

darray_t* darray_create(const size_t data_size) {
    if (data_size == 0) {
        return NULL;
    }
    darray_t* darray = (darray_t*)malloc(sizeof(darray_t));
    if (!darray) {
        return NULL;
    }
    darray->data_size = data_size;
    darray->start = NULL;
    darray->finish = NULL;
    darray->capacity = NULL;

    return darray;
}

darray_t* darray_create_with_capacity(const size_t data_size, const size_t n) {
    darray_t* darray = darray_create(data_size);
    if (!darray) {
        return NULL;
    }
    if (n != 0 && reallocate_storage(darray, n * data_size)) {
        return darray;
    }
    darray_destroy(darray);
    return NULL;
}

void darray_destroy(darray_t* darray) {
    free(darray->start);
    free(darray);
}

size_t darray_capacity(const darray_t* darray) {
    return (darray->capacity - darray->start) / darray->data_size;
}

size_t darray_size(const darray_t* darray) {
    return (darray->finish - darray->start) / darray->data_size;
}

bool darray_empty(const darray_t* darray) {
    return darray->finish == darray->start;
}

void* darray_at(const darray_t* darray, const size_t index) {
    if (index >= darray_size(darray)) {
        return NULL;
    }
    return darray->start + index * darray->data_size;
}

bool darray_insert(darray_t* darray, const size_t index, const void* value) {
    char* new_pos = make_gap(darray, index);
    if (new_pos == NULL) {
        return false;
    }
    memcpy(new_pos, value, darray->data_size);
    darray->finish += darray->data_size;
    return true;
}

void darray_erase(darray_t* darray, const size_t index) {
    char* ptr = darray->start + index;
    char* next = ptr + darray->data_size;
    if (next == darray->finish) {
        memmove(next, ptr, darray->finish - ptr);
    }
    darray_pop_back(darray);
}

bool darray_push_back(darray_t* darray, const void* value) {
    return darray_insert(darray, darray_size(darray) - 1, value);
}

void darray_pop_back(darray_t* darray) {
    darray->finish -= darray->data_size;
    memset(darray->finish, 0, darray->data_size);
}

bool darray_reserve(darray_t* darray, const size_t n) {
    if (darray_capacity(darray) < n) {
        return reallocate_storage(darray, n);
    }
    return true;
}

bool darray_shrink_to_fit(darray_t* darray) {
    if (!storage_is_full(darray) && !darray_empty(darray)) {
        return shrink_storage(darray, darray_size(darray));
    }
    return true;
}

void darray_clear(darray_t* darray) {
    memset(darray->start, 0, darray_size(darray));
    darray->finish = darray->start;
}
