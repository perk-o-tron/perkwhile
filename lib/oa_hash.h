#pragma once

typedef struct oa_hash oa_hash;
typedef struct oa_hash_entry oa_hash_entry;


#ifdef OA_HASH_STATIC
#define OA_HASH_API static
#else
#define OA_HASH_API extern
#endif /* OA_HASH_STATIC */

enum oa_hash_entry_state {
    OA_HASH_ENTRY_EMPTY = 0, /**< empty entry */
    OA_HASH_ENTRY_OCCUPIED, /**< occupied entry */
    OA_HASH_ENTRY_DELETED /**< deleted entry */
};

struct oa_hash_entry {
    enum oa_hash_entry_state state; /**< entry state */
    struct {
        const char *buf; /**< key buffer */
        size_t length; /**< key length */
    } key;
    void *value; /**< value pointer */
};

#define __OA_HASH_ATTRS_const                                                 \
    const size_t length; /**< amount of entries */                            \
    const size_t capacity; /**< total buckets capacity */                     \
    const struct oa_hash_entry *buckets /**< entries array */
#define __OA_HASH_ATTRS_mut                                                   \
    size_t length; /**< amount of entries */                                  \
    size_t capacity; /**< total buckets capacity */                           \
    struct oa_hash_entry *buckets /**< entries array */
/** @brief can be used to cast to struct oa_hash */
#define OA_HASH_ATTRS(_qualifier) __OA_HASH_ATTRS_##_qualifier

/** @brief Open addressing hash table */
struct oa_hash {
    OA_HASH_ATTRS(mut);
};

/**
 * @brief Initialize hash table with given buckets array
 *
 * @param[out] ht the hash table to be initialized
 * @param[out] buckets pre-allocated array of entries
 * @param[in] capacity amount of buckets
 */
OA_HASH_API void oa_hash_init(struct oa_hash *ht,
                              struct oa_hash_entry buckets[],
                              const size_t capacity);

/**
 * @brief Clean up hash table entries and struct
 *
 * @param[out] ht the hash table to be cleaned
 */
OA_HASH_API void oa_hash_cleanup(struct oa_hash *ht);

/**
 * @brief Retrieve entry by key
 *
 * @param[in] ht the hash table
 * @param[in] key the key to search for
 * @param[in] len the key length
 * @return entry if found, NULL otherwise
 */
OA_HASH_API const struct oa_hash_entry *oa_hash_get_entry(
    const struct oa_hash *ht, const char key[], const size_t len);

/**
 * @brief Retrieve value by key (wrapper around oa_hash_get_entry)
 *
 * @param[in] ht the hash table
 * @param[in] key the key to search for
 * @param[in] len the key length
 * @return value if found, NULL otherwise
 */
OA_HASH_API void *oa_hash_get(const struct oa_hash *ht,
                              const char key[],
                              const size_t len);

/**
 * @brief Insert or update entry
 *
 * @param[in,out] ht the hash table
 * @param[in] key the key to insert/update
 * @param[in] len the key length
 * @param[in] value the value to be assigned
 * @return entry if successful, or NULL if no space left, in which case
 *      oa_hash_rehash() should be called
 */
OA_HASH_API const struct oa_hash_entry *oa_hash_set_entry(struct oa_hash *ht,
                                                          const char key[],
                                                          const size_t len,
                                                          void *value);

/**
 * @brief Insert or update entry (wrapper around oa_hash_set_entry)
 *
 * @param[in,out] ht the hash table
 * @param[in] key the key to insert/update
 * @param[in] len the key length
 * @param[in] value the value to be assigned
 * @return value if successful, or NULL if no space left, in which case
 *     oa_hash_rehash() should be called
 */
OA_HASH_API void *oa_hash_set(struct oa_hash *ht,
                              const char key[],
                              const size_t len,
                              void *value);

/**
 * @brief Remove entry by key
 *
 * @param[in,out] ht the hash table
 * @param[in] key the key to be removed
 * @param[in] len the key length
 * @return 1 if found and removed, 0 otherwise
 */
OA_HASH_API int oa_hash_remove(struct oa_hash *ht,
                               const char key[],
                               const size_t len);

/**
 * @brief Rehash table to new buckets array
 *
 * @param[in,out] ht the hash table
 * @param[in,out] new_buckets the new buckets array
 * @param[in] new_capacity the new buckets capacity
 * @return pointer to old (now unused) bucket if successful, or NULL otherwise
 */
OA_HASH_API struct oa_hash_entry *oa_hash_rehash(
    struct oa_hash *ht,
    struct oa_hash_entry new_buckets[],
    const size_t new_capacity);
    