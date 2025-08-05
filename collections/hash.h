#ifndef HASH_H_
#define HASH_H_

#include <stdint.h>
#include <stddef.h>

extern uint64_t hash_sip(const void *data, size_t len);
extern uint64_t hash_murmur(const void *data, size_t len);
extern uint64_t hash_xxhash3(const void *data, size_t len);

#endif //HASH_H_
