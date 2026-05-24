#undef NDEBUG
#include <stdint.h>
#include <dbg.h>
#include <hashmaps.h>
#include <darray.h>
#include <strings.h>
#include <bstrlib.h>

static int default_compare(void *a, void *b)
{
    return bstrcmp((bstring) a, (bstring) b);
}

//Simple Bob Jenkins' hash algorithm
static uint32_t default_hash(void *a)
{
    //size_t len = blength((bstring) a);
    size_t len = strlen((char *) a);
    //char *key = bdata((bstring) a);
    char *key = a;
    uint32_t hash = 0;
    uint32_t i = 0;

    for (hash = i = 0; i < len; i++) {
        hash += key[i];
        hash += (hash << 10);
        hash ^= (hash >> 6);
    }

    hash += (hash << 3);
    hash ^= (hash >> 11);
    hash += (hash << 15);

    return hash;
}

Hashmap *hashmap_create(Hashmap_compare compare, Hashmap_hash hash)
{
    Hashmap *map = calloc(1, sizeof(Hashmap));
    check_mem(map);

    map->buckets = DArray_create(sizeof(DArray *), DEFAULT_NO_OF_BUCKETS);
    map->buckets->end = map->buckets->max;
    check_mem(map->buckets);
    map->compare = compare == NULL ? default_compare : compare;
    map->hash = hash == NULL ? default_hash : hash;

    return map;
error:
    if (map) {
        hashmap_destroy(map);
    }
    return NULL;
}

void hashmap_destroy(Hashmap * map)
{
    int i, j = 0;
    if (map) {
        if (map->buckets) {
            for (i = 0; i < DArray_count(map->buckets); i++) {
                DArray *bucket = DArray_get(map->buckets, i);
                if (bucket) {
                    for (j = 0; j < DArray_count(bucket); j++) {
                        free(DArray_get(bucket, j));
                    }
                    DArray_destroy(bucket);
                }
            }
            DArray_destroy(map->buckets);
        }
        free(map);
    }
}

static inline HashmapNode *hashmap_node_create(int hash, void *key, void *data)
{
    HashmapNode *node = calloc(1, sizeof(HashmapNode));
    check_mem(node);

    node->key = key;
    node->data = data;
    node->hash = hash;

    return node;

error:
    if (node) {
        free(node);
    }
    return NULL;
}

DArray *hashmap_find_bucket(Hashmap * map, void *key, int create, uint32_t *hash_out)
{
    uint32_t hash = map->hash(key);
    int bucket_n = hash % DEFAULT_NO_OF_BUCKETS;
    check(bucket_n >= 0, "Invalid bucket found: %d", bucket_n);
    *hash_out = hash;

    DArray *bucket = DArray_get(map->buckets, bucket_n);
    if (!bucket && create) {
        bucket = DArray_create(sizeof(void *), DEFAULT_NO_OF_BUCKETS);
        check_mem(bucket);
        DArray_set(map->buckets, bucket_n, bucket);
    }
    return bucket;

error:
    return NULL;
}

int hashmap_set(Hashmap * map, void *key, void *data)
{
    uint32_t hash = 0;
    DArray *bucket = hashmap_find_bucket(map, key, 1, &hash);
    check(bucket, "Couldn't create bucket.");

    HashmapNode *node = hashmap_node_create(hash, key, data);
    check_mem(node);
    DArray_push(bucket, node);

    return 0;

error:
    return -1;
}

static inline int hashmap_get_node(Hashmap * map, uint32_t hash, DArray *bucket, void *key)
{
    //int i = 0;
    for (int i = 0; i < DArray_end(bucket); i++) {
        debug("TRY: %d", i);
        HashmapNode *node = DArray_get(bucket, i);
        
        if (node->hash == hash && map->compare(node->key, key) == 0) {
            return i;
        }
    }
    return -1;
}

void *hashmap_get(Hashmap * map, void *key)
{
    uint32_t hash = 0;
    DArray *bucket = hashmap_find_bucket(map, key, 0, &hash);
    if (!bucket) return NULL;

    int i = hashmap_get_node(map, hash, bucket, key);
    if (i == -1) return NULL;

    HashmapNode *node = DArray_get(bucket, i);
    check(node != NULL, "Failed to retrieve node from bucket when it should exist.");
    return node->data;
error:
    return NULL;
}

int hashmap_traverse(Hashmap * map, Hashmap_traverse_cb traverse_cb)
{
    int rc = 0;
    for (int i = 0; i < DArray_count(map->buckets); i++) {
        DArray *bucket = DArray_get(map->buckets, i);
        if (bucket) {
            for (int j = 0; j < DArray_end(bucket); j++) {
                HashmapNode * node = DArray_get(bucket, j);
                rc = traverse_cb(node);
                if (rc != 0) {
                    return rc;
                }
            }
        }
    }
    return 0;
}

void *hashmap_delete(Hashmap * map, void *key)
{
    uint32_t hash = 0;
    DArray *bucket = hashmap_find_bucket(map, key, 0, &hash);
    if (!bucket) return NULL;

    int i = hashmap_get_node(map, hash, bucket, key);
    if (i == -1) return NULL;

    HashmapNode * node = DArray_get(bucket, i); 
    void *data = node->data;
    free(node);

    HashmapNode * ending = DArray_pop(bucket);
    if (ending != node) {
        DArray_set(bucket, i, ending);
    }
    return data;
}
