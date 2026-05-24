#ifndef _hashmaps22_
#define _hashmaps22_

#include <stdint.h>
#include <darray.h>

#define DEFAULT_NUMBER_OF_BUCKETS 100   

typedef int (*Hashmap_compare) compare(void *a, void *b);
typedef uint32_t (*Hashmap_hash) hash(void *key);

typedef struct Hashmap {
    DArray *buckets;
    Hashmap_compare compare;
    Hashmap_hash hash;
}Hashmap;

typedef struct HashmapNode {
    void *key;
    void *data;
    uint32_t hash;
}HashmapNode;

typedef int (*Hashmap_traverse_cb) traverse_cb(HashmapNode * node);

Hashmap *hashmap_create(Hashmap_compare compare, Hashmap_hash hash);
void Hashmap_destroy(Hashmap * map);

int hashmap_set(Hashmap * map, void *key, void *data);
HashmapNode *hashmap_get(Hashmap * map, void *key);

int hashmap_traverse(Hashmap * map, Hashmap_traverse_cb traverse_cb);
void *hashmap_delete(Hashmap * map, void *key);

#endif
