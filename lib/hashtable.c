#include <malloc.h>
#include <string.h>
#include <stdbool.h>
#include "oa_hash.h"
#include "htbl_compat.h"
#include <stdio.h>
#include <malloc.h>

typedef struct _lambdummy_type {
    void *env;
    void *func;
} __lambdummy_type;
static __lambdummy_type *__lambdummy;

 __lambdummy_type *alloclabmd(int size, void *labmda, void *env)
{
    __lambdummy_type *ptr = malloc(sizeof(__lambdummy_type));
    ptr->env = malloc(size);
    memcpy(ptr->env, env, size);
    ptr->func = labmda;
    return ptr;
}

#define CALL_LAMBDA0(l, t) (__lambdummy = (__lambdummy_type *)l, ((t)(__lambdummy->func))())
#define CALL_LAMBDA(l, t, ...) (__lambdummy = (__lambdummy_type *)l,       ((t)(__lambdummy->func))(__VA_ARGS__))

typedef struct hashtbl hashtbl;
typedef int* int_ptr;
typedef void* void_ptr;
typedef oa_hash_entry* oa_hash_entry_ptr;
typedef oa_hash* oa_hash_ptr;
typedef void (*l__to_void_r)();
typedef char* char_ptr;
typedef void (*l_oa_hash_ptr_to_void_r)(oa_hash*);
typedef void (*l_oa_hash_ptr__oa_hash_entry_ptr__int_to_void_r)(oa_hash*, oa_hash_entry*, int);

typedef enum __perk_hashtbl_Tag {
    __perk_Hashtbl_Tag
} __perk_hashtbl_Tag;

typedef struct hashtbl {
    __perk_hashtbl_Tag tag;
    union {
        struct {
            oa_hash** _0;
            oa_hash_entry** _1;
            int* _2;
        } Hashtbl;
    } data;
} hashtbl;

typedef void* (*l_oa_hash_ptr__char_ptr__int_to_void_ptr_r)(oa_hash*, char*, int);
typedef void* (*l_oa_hash_ptr__char_ptr__int__void_ptr_to_void_ptr_r)(oa_hash*, char*, int, void*);
typedef hashtbl (*l_int_to_hashtbl_r)(int);
typedef void (*l_hashtbl_to_void_r)(hashtbl);
typedef int (*l_hashtbl__char_ptr_to_int_r)(hashtbl, char*);
typedef void (*l_hashtbl__char_ptr__int_to_void_r)(hashtbl, char*, int);
typedef void (*l_hashtbl__char_ptr__void_ptr_to_void_r)(hashtbl, char*, void*);
typedef void* (*l_hashtbl__char_ptr_to_void_ptr_r)(hashtbl, char*);

void main ();
hashtbl Hashtbl (oa_hash*, oa_hash_entry*, int);
void* hashtbl_get (hashtbl, char*);
hashtbl init_hashtbl (int);
void hashtbl_set (hashtbl, char*, void*);
void hashtbl_destroy (hashtbl);
void hashtbl_set_int (hashtbl, char*, int);
int hashtbl_get_int (hashtbl, char*);

hashtbl init_hashtbl(int size) {
    oa_hash* ht = ((oa_hash_ptr)(0));

    ht = malloc(sizeof(oa_hash));
    
    int n_entries = size;
    oa_hash_entry* buckets = ((oa_hash_entry_ptr)(0));

    buckets = malloc(n_entries * sizeof(oa_hash_entry));
    
    oa_hash_init(ht, buckets, size);
    return Hashtbl(ht, buckets, size);
}

void hashtbl_set(hashtbl ht, char* key, void* ptr_to_value) {
    hashtbl __perk_switch_var_0 = ht;
    


    if(__perk_switch_var_0.tag == __perk_Hashtbl_Tag){    if (1 && 1 && 1) {
    
    oa_hash* hash_ptr = (*(__perk_switch_var_0.data.Hashtbl._0));
    
    
            oa_hash_set(hash_ptr, key, ((int)(strlen(key))), ptr_to_value);
    goto __perk_label_1;}
    }

    __perk_label_1:

}

void* hashtbl_get(hashtbl ht, char* key) {
    hashtbl __perk_switch_var_2 = ht;
    


    if(__perk_switch_var_2.tag == __perk_Hashtbl_Tag){    if (1 && 1 && 1) {
    
    oa_hash* hash_ptr = (*(__perk_switch_var_2.data.Hashtbl._0));
    
    
            return oa_hash_get(hash_ptr, key, ((int)(strlen(key))));
    goto __perk_label_3;}
    }

    __perk_label_3:

}

void hashtbl_destroy(hashtbl ht) {
    hashtbl __perk_switch_var_4 = ht;
    


    if(__perk_switch_var_4.tag == __perk_Hashtbl_Tag){    if (1 && 1 && 1) {
    
    oa_hash* hash_ptr = (*(__perk_switch_var_4.data.Hashtbl._0));
    oa_hash_entry* entries = (*(__perk_switch_var_4.data.Hashtbl._1));
    int n = (*(__perk_switch_var_4.data.Hashtbl._2));
            oa_hash_cleanup(hash_ptr);
        free(((void*)(entries)));
        free(((void*)(hash_ptr)));
    goto __perk_label_5;}
    }

    __perk_label_5:

}

void hashtbl_set_int(hashtbl ht, char* key, int value) {
    int* culo = ((int*)(malloc(((size_t)(12)))));
    *culo = value;
    hashtbl_set(ht, key, ((void*)(culo)));
}

int hashtbl_get_int(hashtbl ht, char* key) {
    return *((int*)(hashtbl_get(ht, key)));
}

void main() {
    hashtbl ht = init_hashtbl(100);
    hashtbl_set_int(ht, "x", 10);
    hashtbl_set_int(ht, "y", 38);
    printf("value: %d\n", hashtbl_get_int(ht, "x"));
    printf("value: %d\n", hashtbl_get_int(ht, "y"));
    hashtbl_destroy(ht);
}

hashtbl Hashtbl(oa_hash* arg_0, oa_hash_entry* arg_1, int arg_2) {
    hashtbl out;
    out.tag = __perk_Hashtbl_Tag;
    out.data.Hashtbl._0 = malloc(sizeof(oa_hash*));
    *(out.data.Hashtbl._0) = arg_0;
    out.data.Hashtbl._1 = malloc(sizeof(oa_hash_entry*));
    *(out.data.Hashtbl._1) = arg_1;
    out.data.Hashtbl._2 = malloc(sizeof(int));
    *(out.data.Hashtbl._2) = arg_2;
    return out;
}
