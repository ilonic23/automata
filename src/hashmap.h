#ifndef HASHMAP_H
#define HASHMAP_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    void *key;
    union {
	void *ptr; // can automatically be either an integer or a pointer.
	int num;
    };
    uint64_t hash;
} hm_pair_t;

typedef struct {
    hm_pair_t *items;
    size_t     count;
    size_t     capacity;
} hm_pair_da;

typedef hm_pair_da hashmap;

#endif // HASHMAP_H
