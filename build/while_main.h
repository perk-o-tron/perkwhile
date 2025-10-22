#pragma once

typedef struct command command;
typedef struct binary_op binary_op;
typedef struct expression expression;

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

typedef char* char_ptr;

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


command Cond (expression, command, command);
binary_op Div ();
binary_op Sub ();
command Print (expression);
char* pp_expression (expression);
char* pp_binary_op (binary_op);
expression Var (char*);
binary_op Eq ();
binary_op Add ();
command Repeat (expression, command);
command Assign (char*, expression);
command Skip ();
expression Bop (binary_op, expression, expression);
command Concat (command, command);
binary_op Lt ();
char* pp_program (command);
command While (expression, command);
expression Num (int);
binary_op Gt ();
binary_op Mul ();