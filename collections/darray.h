#ifndef DARRAY_H_
#define DARRAY_H_

#include <stdbool.h>
#include <stddef.h>

typedef struct darray darray_t;

extern darray_t* darray_create(size_t data_size);
extern darray_t* darray_create_with_capacity(size_t data_size, size_t n);
extern void darray_destroy(darray_t* darray);

extern size_t darray_size(const darray_t* darray);
extern size_t darray_capacity(const darray_t* darray);
extern bool darray_empty(const darray_t* darray);
extern void* darray_at(const darray_t* darray, size_t index);

extern bool darray_insert(darray_t* darray, size_t index, const void* value);
extern void darray_erase(darray_t* darray, size_t index);
extern bool darray_push_back(darray_t* darray, const void* value);
extern void darray_pop_back(darray_t* darray);
extern bool darray_reserve(darray_t* darray, size_t n);
extern bool darray_shrink_to_fit(darray_t* darray);
extern void darray_clear(darray_t* darray);

#endif // DARRAY_H_
