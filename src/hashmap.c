#include <stdint.h>
#include <stddef.h>

#include <hashmap.h>
#include "../nob.h"

// FNV1a - https://wikipedia.org/wiki/FNV_hash_function
#define FNV_PRIME 0x00000100000001b3ULL
#define FNV_OFFSET 0xcbf29ce484222325ULL

uint64_t hash_s(const char *s) {
    uint64_t hash = FNV_OFFSET;

    while (*s) {
	hash ^= *s++;
	hash *= FNV_PRIME;
    }
    return hash;
}

uint64_t hash(const char *data, size_t len) {
    uint64_t hash = FNV_OFFSET;

    for (size_t i = 0; i < len; ++i) {
	hash ^= *data++;
	hash *= FNV_PRIME;
    }
    return hash;
}

hashmap hashmap_from(hm_pair_t *pairs, size_t len) {
    hashmap map = {0};
    for (size_t i = 0; i < len; ++i) {
	hm_pair_t p = {.key = pairs[i].key,
		       .value = pairs[i].value,
		       .hash = hash_s((const char *)pairs[i].key)
		      };
	nob_da_append(map, p);
    }
    return map;
}
