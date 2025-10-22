#include <stdio.h>
#include "oa_hash.h"

int main() {
    struct oa_hash ht;
    struct oa_hash_entry buckets[64] = {0}; // pre-allocated buckets
    int value1 = 42;
    int value2 = 69;

    // Initialize with pre-allocated buckets
    oa_hash_init(&ht, buckets, 64);

    // Store and retrieve values
    oa_hash_set(&ht, "key", 3, &value1);
    oa_hash_set(&ht, "kekeki", 6, &value2);
    int *got1 = oa_hash_get(&ht, "key", 3);
    int *got2 = oa_hash_get(&ht, "kekeki", 6);

    printf("Value: %d\n", *got1); // 42
    printf("Value: %d\n", *got2); // 42

    // Cleanup (doesn't free memory - that's up to you)
    oa_hash_cleanup(&ht);
   return 0; 
}
