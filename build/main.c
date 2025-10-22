#include <malloc.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>
#include "../lib/oa_hash.h"
#include "../lib/htbl_compat.h"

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

typedef struct command command;
typedef struct value value;
typedef struct binary_op binary_op;
typedef struct expression expression;
typedef struct hashtbl hashtbl;
typedef void* void_ptr;
typedef FILE* FILE_ptr;
typedef int* int_ptr;

typedef enum __perk_binary_op_Tag {
    __perk_Add_Tag,
    __perk_Sub_Tag,
    __perk_Mul_Tag,
    __perk_Div_Tag,
    __perk_Eq_Tag,
    __perk_Gt_Tag,
    __perk_Lt_Tag
} __perk_binary_op_Tag;

typedef struct binary_op {
    __perk_binary_op_Tag tag;
    union {

    } data;
} binary_op;


typedef enum __perk_value_Tag {
    __perk_Int_Tag,
    __perk_Bool_Tag
} __perk_value_Tag;

typedef struct value {
    __perk_value_Tag tag;
    union {
        struct {
            int* _0;
        } Int;
        struct {
            bool* _0;
        } Bool;
    } data;
} value;

typedef oa_hash_entry* oa_hash_entry_ptr;
typedef oa_hash* oa_hash_ptr;
typedef void (*l__to_void_r)();
typedef char* char_ptr;
typedef bool (*l_binary_op_to_bool_r)(binary_op);
typedef int (*l_value_to_int_r)(value);
typedef bool (*l_binary_op__value__value_to_bool_r)(binary_op, value, value);
typedef int (*l_binary_op__value__value_to_int_r)(binary_op, value, value);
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

typedef void (*l_char_ptr_to_void_r)(char*);
typedef char* (*l_binary_op_to_char_ptr_r)(binary_op);

typedef enum __perk_expression_Tag {
    __perk_Var_Tag,
    __perk_Num_Tag,
    __perk_Bop_Tag
} __perk_expression_Tag;

typedef struct expression {
    __perk_expression_Tag tag;
    union {
        struct {
            char** _0;
        } Var;
        struct {
            int* _0;
        } Num;
        struct {
            binary_op* _0;
            expression* _1;
            expression* _2;
        } Bop;
    } data;
} expression;

typedef char* (*l_value_to_char_ptr_r)(value);
typedef void* (*l_oa_hash_ptr__char_ptr__int_to_void_ptr_r)(oa_hash*, char*, int);
typedef void* (*l_oa_hash_ptr__char_ptr__int__void_ptr_to_void_ptr_r)(oa_hash*, char*, int, void*);
typedef hashtbl (*l_int_to_hashtbl_r)(int);
typedef void (*l_hashtbl_to_void_r)(hashtbl);
typedef void (*l_hashtbl__char_ptr__int_to_void_r)(hashtbl, char*, int);
typedef int (*l_hashtbl__char_ptr_to_int_r)(hashtbl, char*);
typedef void (*l_hashtbl__char_ptr__void_ptr_to_void_r)(hashtbl, char*, void*);
typedef void* (*l_hashtbl__char_ptr_to_void_ptr_r)(hashtbl, char*);
typedef char* (*l_expression_to_char_ptr_r)(expression);

typedef enum __perk_command_Tag {
    __perk_Skip_Tag,
    __perk_Print_Tag,
    __perk_Assign_Tag,
    __perk_Cond_Tag,
    __perk_Repeat_Tag,
    __perk_While_Tag,
    __perk_Concat_Tag
} __perk_command_Tag;

typedef struct command {
    __perk_command_Tag tag;
    union {
        struct {
            expression* _0;
        } Print;
        struct {
            char** _0;
            expression* _1;
        } Assign;
        struct {
            expression* _0;
            command* _1;
            command* _2;
        } Cond;
        struct {
            expression* _0;
            command* _1;
        } Repeat;
        struct {
            expression* _0;
            command* _1;
        } While;
        struct {
            command* _0;
            command* _1;
        } Concat;
    } data;
} command;

typedef value (*l_expression__hashtbl_to_value_r)(expression, hashtbl);
typedef command (*l_char_ptr_to_command_r)(char*);
typedef char* (*l_command_to_char_ptr_r)(command);
typedef void (*l_command__hashtbl_to_void_r)(command, hashtbl);

binary_op Sub ();
int get_int_val (value);
char* pp_expression (expression);
expression Var (char*);
command Repeat (expression, command);
void interpret_command (command, hashtbl);
command Assign (char*, expression);
command Skip ();
expression Bop (binary_op, expression, expression);
void hashtbl_set (hashtbl, char*, void*);
int compute_arith (binary_op, value, value);
binary_op Lt ();
char* pp_value (value);
void main ();
command Cond (expression, command, command);
binary_op Div ();
bool is_arith (binary_op);
value Bool (bool);
hashtbl Hashtbl (oa_hash*, oa_hash_entry*, int);
void* hashtbl_get (hashtbl, char*);
command Print (expression);
char* pp_binary_op (binary_op);
binary_op Eq ();
binary_op Add ();
value eval_expr (expression, hashtbl);
bool compute_comparison (binary_op, value, value);
value Int (int);
hashtbl init_hashtbl (int);
void failwith (char*);
command Concat (command, command);
void hashtbl_destroy (hashtbl);
void hashtbl_set_int (hashtbl, char*, int);
int hashtbl_get_int (hashtbl, char*);
char* pp_program (command);
command While (expression, command);
expression Num (int);
binary_op Gt ();
binary_op Mul ();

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
    
    
            void* res = oa_hash_get(hash_ptr, key, ((int)(strlen(key))));
        if (res == 0) {
            fprintf(stderr, "Error: no element with key %s in hashtable.\n", key);
            exit(1);
        } else {

        }
        return res;
    goto __perk_label_3;}
    }

    __perk_label_3:

    printf("should not happen");
    return ((void*)(0));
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



extern command parse_string(char* input);






char* pp_value(value v) {
    value __perk_switch_var_6 = v;
    

    if(__perk_switch_var_6.tag == __perk_Int_Tag){    if (1) {
    
    int n = (*(__perk_switch_var_6.data.Int._0));
            void* buffer = malloc(((size_t)(12)));
        sprintf(((char*)(buffer)), "%d", n);
        return ((char*)(buffer));
    goto __perk_label_7;}
    }
    if(__perk_switch_var_6.tag == __perk_Bool_Tag){    if (1) {
    
    bool b = (*(__perk_switch_var_6.data.Bool._0));
            return (b ? strdup("true") : strdup("false"));
    goto __perk_label_7;}
    }

    __perk_label_7:

    return strdup("");
}

char* pp_binary_op(binary_op op) {
    binary_op __perk_switch_var_8 = op;
    






    if(__perk_switch_var_8.tag == __perk_Add_Tag){    if (1) {
    

            return strdup("+");
    goto __perk_label_9;}
    }
    if(__perk_switch_var_8.tag == __perk_Sub_Tag){    if (1) {
    

            return strdup("-");
    goto __perk_label_9;}
    }
    if(__perk_switch_var_8.tag == __perk_Mul_Tag){    if (1) {
    

            return strdup("*");
    goto __perk_label_9;}
    }
    if(__perk_switch_var_8.tag == __perk_Div_Tag){    if (1) {
    

            return strdup("/");
    goto __perk_label_9;}
    }
    if(__perk_switch_var_8.tag == __perk_Eq_Tag){    if (1) {
    

            return strdup("=");
    goto __perk_label_9;}
    }
    if(__perk_switch_var_8.tag == __perk_Gt_Tag){    if (1) {
    

            return strdup(">");
    goto __perk_label_9;}
    }
    if(__perk_switch_var_8.tag == __perk_Lt_Tag){    if (1) {
    

            return strdup("<");
    goto __perk_label_9;}
    }

    __perk_label_9:

    return strdup("unrecognized op");
}

void failwith(char* msg) {
    puts(msg);
    exit(1);
}

char* pp_expression(expression e) {
    expression __perk_switch_var_10 = e;
    




    if(__perk_switch_var_10.tag == __perk_Var_Tag){    if (1) {
    
    char* varname = (*(__perk_switch_var_10.data.Var._0));
            return varname;
    goto __perk_label_11;}
    }
    if(__perk_switch_var_10.tag == __perk_Num_Tag){    if (1) {
    
    int n = (*(__perk_switch_var_10.data.Num._0));
            void* buffer = malloc(((size_t)(12)));
        sprintf(((char*)(buffer)), "%d", n);
        return ((char*)(buffer));
    goto __perk_label_11;}
    }
    if(__perk_switch_var_10.tag == __perk_Bop_Tag){    if (1 && 1 && 1) {
    
    binary_op op = (*(__perk_switch_var_10.data.Bop._0));
    expression e1 = (*(__perk_switch_var_10.data.Bop._1));
    expression e2 = (*(__perk_switch_var_10.data.Bop._2));
            char* s1 = pp_expression(e1);
        char* s2 = pp_expression(e2);
        char* sop = pp_binary_op(op);
        char* buffer = ((char*)(malloc(((size_t)(((size_t)(((size_t)(strlen(s1))) + ((size_t)(strlen(s2))))) + ((size_t)(strlen(sop))))) + ((size_t)(3)))));
        sprintf(((char*)(buffer)), "%s %s %s", s1, sop, s2);
        return buffer;
    goto __perk_label_11;}
    }

    __perk_label_11:

    return strdup("unrecognized expr");
}

char* pp_program(command p) {
    command __perk_switch_var_12 = p;
    












    if(__perk_switch_var_12.tag == __perk_Skip_Tag){    if (1) {
    

            return strdup("skip");
    goto __perk_label_13;}
    }
    if(__perk_switch_var_12.tag == __perk_Print_Tag){    if (1) {
    
    expression e = (*(__perk_switch_var_12.data.Print._0));
            char* s = pp_expression(e);
        char* buffer = ((char*)(malloc(((size_t)(strlen(s))) + ((size_t)(9)))));
        sprintf(((char*)(buffer)), "print (%s)", s);
        return buffer;
    goto __perk_label_13;}
    }
    if(__perk_switch_var_12.tag == __perk_Assign_Tag){    if (1 && 1) {
    
    char* varname = (*(__perk_switch_var_12.data.Assign._0));
    expression e = (*(__perk_switch_var_12.data.Assign._1));
            char* s = pp_expression(e);
        char* buffer = ((char*)(malloc(((size_t)(((size_t)(strlen(s))) + ((size_t)(strlen(varname))))) + ((size_t)(5)))));
        sprintf(((char*)(buffer)), "%s := %s", strdup(varname), s);
        return buffer;
    goto __perk_label_13;}
    }
    if(__perk_switch_var_12.tag == __perk_Cond_Tag){    if (1 && 1 && 1) {
    
    expression cond = (*(__perk_switch_var_12.data.Cond._0));
    command c1 = (*(__perk_switch_var_12.data.Cond._1));
    command c2 = (*(__perk_switch_var_12.data.Cond._2));
            char* s = pp_expression(cond);
        char* sc1 = pp_program(c1);
        char* sc2 = pp_program(c2);
        char* buffer = ((char*)(malloc(((size_t)(((size_t)(((size_t)(strlen(s))) + ((size_t)(strlen(sc1))))) + ((size_t)(strlen(sc2))))) + ((size_t)(13)))));
        sprintf(((char*)(buffer)), "if(%s){%s}else{%s}", s, sc1, sc2);
        return buffer;
    goto __perk_label_13;}
    }
    if(__perk_switch_var_12.tag == __perk_Repeat_Tag){    if (1 && 1) {
    
    expression e = (*(__perk_switch_var_12.data.Repeat._0));
    command c = (*(__perk_switch_var_12.data.Repeat._1));
            char* sc = pp_program(c);
        char* se = pp_expression(e);
        char* buffer = ((char*)(malloc(((size_t)(((size_t)(strlen(sc))) + ((size_t)(11)))) + ((size_t)(strlen(se))))));
        sprintf(((char*)(buffer)), "repeat %s {%s}", se, sc);
        return buffer;
    goto __perk_label_13;}
    }
    if(__perk_switch_var_12.tag == __perk_While_Tag){    if (1 && 1) {
    
    expression cond = (*(__perk_switch_var_12.data.While._0));
    command c = (*(__perk_switch_var_12.data.While._1));
            char* s = pp_expression(cond);
        char* sc = pp_program(c);
        char* buffer = ((char*)(malloc(((size_t)(((size_t)(strlen(sc))) + ((size_t)(strlen(s))))) + ((size_t)(12)))));
        sprintf(((char*)(buffer)), "while (%s) {%s}", s, sc);
        return buffer;
    goto __perk_label_13;}
    }
    if(__perk_switch_var_12.tag == __perk_Concat_Tag){    if (1 && 1) {
    
    command c1 = (*(__perk_switch_var_12.data.Concat._0));
    command c2 = (*(__perk_switch_var_12.data.Concat._1));
            char* sc1 = pp_program(c1);
        char* sc2 = pp_program(c2);
        char* buffer = ((char*)(malloc(((size_t)(((size_t)(strlen(sc1))) + ((size_t)(strlen(sc2))))) + ((size_t)(3)))));
        sprintf(((char*)(buffer)), "%s;\n%s", sc1, sc2);
        return buffer;
    goto __perk_label_13;}
    }

    __perk_label_13:

    return strdup("unrecognized command");
}

int get_int_val(value val) {
    value __perk_switch_var_14 = val;
    

    if(__perk_switch_var_14.tag == __perk_Int_Tag){    if (1) {
    
    int n = (*(__perk_switch_var_14.data.Int._0));
            return n;
    goto __perk_label_15;}
    }
    {
        failwith("Tried to treat boolean as an integer.\n");
        return 0;
        goto __perk_label_15;
    }

    __perk_label_15:

    return 0;
}

bool is_arith(binary_op op) {
    binary_op __perk_switch_var_16 = op;
    




    if(__perk_switch_var_16.tag == __perk_Add_Tag){    if (1) {
    

            return true;
    goto __perk_label_17;}
    }
    if(__perk_switch_var_16.tag == __perk_Sub_Tag){    if (1) {
    

            return true;
    goto __perk_label_17;}
    }
    if(__perk_switch_var_16.tag == __perk_Mul_Tag){    if (1) {
    

            return true;
    goto __perk_label_17;}
    }
    if(__perk_switch_var_16.tag == __perk_Div_Tag){    if (1) {
    

            return true;
    goto __perk_label_17;}
    }
    {
        return false;
        goto __perk_label_17;
    }

    __perk_label_17:

    return false;
}

int compute_arith(binary_op op, value x, value y) {
    int n1 = 0;
    int n2 = 0;
    value __perk_switch_var_18 = x;
    

    if(__perk_switch_var_18.tag == __perk_Int_Tag){    if (1) {
    
    int x = (*(__perk_switch_var_18.data.Int._0));
            n1 = x;
    goto __perk_label_19;}
    }
    if(__perk_switch_var_18.tag == __perk_Bool_Tag){    if (1) {
    
    
            failwith("Type Error: expected int got bool");
    goto __perk_label_19;}
    }

    __perk_label_19:

    value __perk_switch_var_20 = y;
    

    if(__perk_switch_var_20.tag == __perk_Int_Tag){    if (1) {
    
    int x = (*(__perk_switch_var_20.data.Int._0));
            n2 = x;
    goto __perk_label_21;}
    }
    if(__perk_switch_var_20.tag == __perk_Bool_Tag){    if (1) {
    
    
            failwith("Type Error: expected int got bool");
    goto __perk_label_21;}
    }

    __perk_label_21:

    binary_op __perk_switch_var_22 = op;
    




    if(__perk_switch_var_22.tag == __perk_Add_Tag){    if (1) {
    

            return (((int)(n1)) + ((int)(n2)));
    goto __perk_label_23;}
    }
    if(__perk_switch_var_22.tag == __perk_Sub_Tag){    if (1) {
    

            return (((int)(n1)) - ((int)(n2)));
    goto __perk_label_23;}
    }
    if(__perk_switch_var_22.tag == __perk_Mul_Tag){    if (1) {
    

            return (((int)(n1)) * ((int)(n2)));
    goto __perk_label_23;}
    }
    if(__perk_switch_var_22.tag == __perk_Div_Tag){    if (1) {
    

            if (n2 != 0) {
            return (((int)(n1)) / ((int)(n2)));
        } else {
            failwith("Division by zero\n");
            return 0;
        }
    goto __perk_label_23;}
    }
    {
        failwith("wtf is this");
        return 0;
        goto __perk_label_23;
    }

    __perk_label_23:

    return 0;
}

bool compute_comparison(binary_op op, value x, value y) {
    int n1 = 0;
    int n2 = 0;
    value __perk_switch_var_24 = x;
    

    if(__perk_switch_var_24.tag == __perk_Int_Tag){    if (1) {
    
    int x = (*(__perk_switch_var_24.data.Int._0));
            n1 = x;
    goto __perk_label_25;}
    }
    if(__perk_switch_var_24.tag == __perk_Bool_Tag){    if (1) {
    
    
            failwith("Type Error: expected int got bool");
    goto __perk_label_25;}
    }

    __perk_label_25:

    value __perk_switch_var_26 = y;
    

    if(__perk_switch_var_26.tag == __perk_Int_Tag){    if (1) {
    
    int x = (*(__perk_switch_var_26.data.Int._0));
            n2 = x;
    goto __perk_label_27;}
    }
    if(__perk_switch_var_26.tag == __perk_Bool_Tag){    if (1) {
    
    
            failwith("Type Error: expected int got bool");
    goto __perk_label_27;}
    }

    __perk_label_27:

    binary_op __perk_switch_var_28 = op;
    



    if(__perk_switch_var_28.tag == __perk_Eq_Tag){    if (1) {
    

            return (n1 == n2);
    goto __perk_label_29;}
    }
    if(__perk_switch_var_28.tag == __perk_Lt_Tag){    if (1) {
    

            return (n1 < n2);
    goto __perk_label_29;}
    }
    if(__perk_switch_var_28.tag == __perk_Gt_Tag){    if (1) {
    

            return (n1 > n2);
    goto __perk_label_29;}
    }
    {
        failwith("wtf is this");
        return false;
        goto __perk_label_29;
    }

    __perk_label_29:

    return false;
}

value eval_expr(expression e, hashtbl ht) {
    expression __perk_switch_var_30 = e;
    




    if(__perk_switch_var_30.tag == __perk_Var_Tag){    if (1) {
    
    char* varname = (*(__perk_switch_var_30.data.Var._0));
            int res = hashtbl_get_int(ht, varname);
        return Int(res);
    goto __perk_label_31;}
    }
    if(__perk_switch_var_30.tag == __perk_Num_Tag){    if (1) {
    
    int n = (*(__perk_switch_var_30.data.Num._0));
            return Int(n);
    goto __perk_label_31;}
    }
    if(__perk_switch_var_30.tag == __perk_Bop_Tag){    if (1 && 1 && 1) {
    
    binary_op op = (*(__perk_switch_var_30.data.Bop._0));
    expression e1 = (*(__perk_switch_var_30.data.Bop._1));
    expression e2 = (*(__perk_switch_var_30.data.Bop._2));
            value v1 = eval_expr(e1, ht);
        value v2 = eval_expr(e2, ht);
        if (is_arith(op)) {
            return Int(compute_arith(op, v1, v2));
        } else {
            return Bool(compute_comparison(op, v1, v2));
        }
    goto __perk_label_31;}
    }

    __perk_label_31:

    failwith("m so cacat sott");
    return Int(0);
}

void interpret_command(command c, hashtbl ht) {
    command __perk_switch_var_32 = c;
    












    if(__perk_switch_var_32.tag == __perk_Skip_Tag){    if (1) {
    

            return;
    goto __perk_label_33;}
    }
    if(__perk_switch_var_32.tag == __perk_Print_Tag){    if (1) {
    
    expression e = (*(__perk_switch_var_32.data.Print._0));
            printf("%s\n", pp_value(eval_expr(e, ht)));
    goto __perk_label_33;}
    }
    if(__perk_switch_var_32.tag == __perk_Assign_Tag){    if (1 && 1) {
    
    char* varname = (*(__perk_switch_var_32.data.Assign._0));
    expression e = (*(__perk_switch_var_32.data.Assign._1));
            value val = eval_expr(e, ht);
        value __perk_switch_var_34 = val;
        

        if(__perk_switch_var_34.tag == __perk_Int_Tag){        if (1) {
        
        int n = (*(__perk_switch_var_34.data.Int._0));
                    hashtbl_set_int(ht, varname, n);
        goto __perk_label_35;}
        }
        if(__perk_switch_var_34.tag == __perk_Bool_Tag){        if (1) {
        
        bool b = (*(__perk_switch_var_34.data.Bool._0));
                    hashtbl_set_int(ht, varname, (b ? 1 : 0));
        goto __perk_label_35;}
        }

        __perk_label_35:

    goto __perk_label_33;}
    }
    if(__perk_switch_var_32.tag == __perk_Cond_Tag){    if (1 && 1 && 1) {
    
    expression cond = (*(__perk_switch_var_32.data.Cond._0));
    command c1 = (*(__perk_switch_var_32.data.Cond._1));
    command c2 = (*(__perk_switch_var_32.data.Cond._2));
            value val = eval_expr(cond, ht);
        value __perk_switch_var_36 = val;
        

        if(__perk_switch_var_36.tag == __perk_Bool_Tag){        if (1) {
        
        bool b = (*(__perk_switch_var_36.data.Bool._0));
                    if (b) {
                interpret_command(c1, ht);
            } else {
                interpret_command(c2, ht);
            }
        goto __perk_label_37;}
        }
        if(__perk_switch_var_36.tag == __perk_Int_Tag){        if (1) {
        
        int n = (*(__perk_switch_var_36.data.Int._0));
                    if (n != 0) {
                interpret_command(c1, ht);
            } else {
                interpret_command(c2, ht);
            }
        goto __perk_label_37;}
        }

        __perk_label_37:

    goto __perk_label_33;}
    }
    if(__perk_switch_var_32.tag == __perk_Repeat_Tag){    if (1 && 1) {
    
    expression e = (*(__perk_switch_var_32.data.Repeat._0));
    command c = (*(__perk_switch_var_32.data.Repeat._1));
            int n = get_int_val(eval_expr(e, ht));
        int i = 0;
        for (i = 0; i < n; i++) {
            interpret_command(c, ht);
        }
    goto __perk_label_33;}
    }
    if(__perk_switch_var_32.tag == __perk_While_Tag){    if (1 && 1) {
    
    expression cond = (*(__perk_switch_var_32.data.While._0));
    command c = (*(__perk_switch_var_32.data.While._1));
            while (true) {
            value val = eval_expr(cond, ht);
            value __perk_switch_var_38 = val;
            

            if(__perk_switch_var_38.tag == __perk_Bool_Tag){            if (1) {
            
            bool b = (*(__perk_switch_var_38.data.Bool._0));
                            if (b) {
                    interpret_command(c, ht);
                } else {
                    break;
                }
            goto __perk_label_39;}
            }
            if(__perk_switch_var_38.tag == __perk_Int_Tag){            if (1) {
            
            int n = (*(__perk_switch_var_38.data.Int._0));
                            if (n != 0) {
                    interpret_command(c, ht);
                } else {
                    break;
                }
            goto __perk_label_39;}
            }

            __perk_label_39:

        }
    goto __perk_label_33;}
    }
    if(__perk_switch_var_32.tag == __perk_Concat_Tag){    if (1 && 1) {
    
    command c1 = (*(__perk_switch_var_32.data.Concat._0));
    command c2 = (*(__perk_switch_var_32.data.Concat._1));
            interpret_command(c1, ht);
        interpret_command(c2, ht);
    goto __perk_label_33;}
    }

    __perk_label_33:

    return;
}

void main() {
    hashtbl ht = init_hashtbl(100);
    command p = parse_string("x := 10; while(x > 5) {x := x - 1; print(x)}");
    interpret_command(p, ht);
    hashtbl_destroy(ht);
    return;
}

command Concat(command arg_0, command arg_1) {
    command out;
    out.tag = __perk_Concat_Tag;
    out.data.Concat._0 = malloc(sizeof(command));
    *(out.data.Concat._0) = arg_0;
    out.data.Concat._1 = malloc(sizeof(command));
    *(out.data.Concat._1) = arg_1;
    return out;
}

command While(expression arg_0, command arg_1) {
    command out;
    out.tag = __perk_While_Tag;
    out.data.While._0 = malloc(sizeof(expression));
    *(out.data.While._0) = arg_0;
    out.data.While._1 = malloc(sizeof(command));
    *(out.data.While._1) = arg_1;
    return out;
}

command Repeat(expression arg_0, command arg_1) {
    command out;
    out.tag = __perk_Repeat_Tag;
    out.data.Repeat._0 = malloc(sizeof(expression));
    *(out.data.Repeat._0) = arg_0;
    out.data.Repeat._1 = malloc(sizeof(command));
    *(out.data.Repeat._1) = arg_1;
    return out;
}

command Cond(expression arg_0, command arg_1, command arg_2) {
    command out;
    out.tag = __perk_Cond_Tag;
    out.data.Cond._0 = malloc(sizeof(expression));
    *(out.data.Cond._0) = arg_0;
    out.data.Cond._1 = malloc(sizeof(command));
    *(out.data.Cond._1) = arg_1;
    out.data.Cond._2 = malloc(sizeof(command));
    *(out.data.Cond._2) = arg_2;
    return out;
}

command Assign(char* arg_0, expression arg_1) {
    command out;
    out.tag = __perk_Assign_Tag;
    out.data.Assign._0 = malloc(sizeof(char*));
    *(out.data.Assign._0) = arg_0;
    out.data.Assign._1 = malloc(sizeof(expression));
    *(out.data.Assign._1) = arg_1;
    return out;
}

command Print(expression arg_0) {
    command out;
    out.tag = __perk_Print_Tag;
    out.data.Print._0 = malloc(sizeof(expression));
    *(out.data.Print._0) = arg_0;
    return out;
}

command Skip() {
    command out;
    out.tag = __perk_Skip_Tag;
    return out;
}

expression Bop(binary_op arg_0, expression arg_1, expression arg_2) {
    expression out;
    out.tag = __perk_Bop_Tag;
    out.data.Bop._0 = malloc(sizeof(binary_op));
    *(out.data.Bop._0) = arg_0;
    out.data.Bop._1 = malloc(sizeof(expression));
    *(out.data.Bop._1) = arg_1;
    out.data.Bop._2 = malloc(sizeof(expression));
    *(out.data.Bop._2) = arg_2;
    return out;
}

expression Num(int arg_0) {
    expression out;
    out.tag = __perk_Num_Tag;
    out.data.Num._0 = malloc(sizeof(int));
    *(out.data.Num._0) = arg_0;
    return out;
}

expression Var(char* arg_0) {
    expression out;
    out.tag = __perk_Var_Tag;
    out.data.Var._0 = malloc(sizeof(char*));
    *(out.data.Var._0) = arg_0;
    return out;
}

value Bool(bool arg_0) {
    value out;
    out.tag = __perk_Bool_Tag;
    out.data.Bool._0 = malloc(sizeof(bool));
    *(out.data.Bool._0) = arg_0;
    return out;
}

value Int(int arg_0) {
    value out;
    out.tag = __perk_Int_Tag;
    out.data.Int._0 = malloc(sizeof(int));
    *(out.data.Int._0) = arg_0;
    return out;
}

binary_op Lt() {
    binary_op out;
    out.tag = __perk_Lt_Tag;
    return out;
}

binary_op Gt() {
    binary_op out;
    out.tag = __perk_Gt_Tag;
    return out;
}

binary_op Eq() {
    binary_op out;
    out.tag = __perk_Eq_Tag;
    return out;
}

binary_op Div() {
    binary_op out;
    out.tag = __perk_Div_Tag;
    return out;
}

binary_op Mul() {
    binary_op out;
    out.tag = __perk_Mul_Tag;
    return out;
}

binary_op Sub() {
    binary_op out;
    out.tag = __perk_Sub_Tag;
    return out;
}

binary_op Add() {
    binary_op out;
    out.tag = __perk_Add_Tag;
    return out;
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
