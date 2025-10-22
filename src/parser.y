%{
#include <stdio.h>
#include <stdlib.h>
#include "while_main.h"

int yylex(void);
int yyerror(const char *s);
void fatal(const char *s);

command* parsed_program = NULL;
%}


/* Declare tokens */
%token SKIP PRINT IF ELSE WHILE REPEAT ASSIGN
%token SEMICOLON LPAREN RPAREN RBRACE LBRACE

%right SEMICOLON
%nonassoc '<' '>' '='
%left '+' '-'
%left '*' '/'

%union {
    int num;
    char* id;
    command command;
    expression expression;
}

%token <num> NUMBER
%token <id> IDEN
%type <command> command command_list
%type <expression> expression


%start input


%%
input:
  command_list[c] {parsed_program = &$c;}
  ;

expression:
    expression[e1] '+' expression[e2]    {$$ = (Bop(Add(), $e1, $e2));}
  | expression[e1] '-' expression[e2]    {$$ = (Bop(Sub(), $e1, $e2));}
  | expression[e1] '*' expression[e2]    {$$ = (Bop(Mul(), $e1, $e2));}
  | expression[e1] '/' expression[e2]    {$$ = (Bop(Div(), $e1, $e2));}
  | expression[e1] '<' expression[e2]    {$$ = (Bop(Lt(),  $e1, $e2));}
  | expression[e1] '>' expression[e2]    {$$ = (Bop(Gt(),  $e1, $e2));}
  | expression[e1] '=' expression[e2]    {$$ = (Bop(Eq(),  $e1, $e2));}
  | NUMBER[n]                            {$$ = (Num($n));}
  | IDEN[i]                              {$$ = (Var($i));}
  | LPAREN expression[e1] RPAREN         {$$ = $e1;}
  ;

command_list:
    command[c] {$$ = $c;}
  | command[c] SEMICOLON command_list[l] {$$ = (Concat($c, $l));} 
  ;

command:                              
     IDEN[i] ASSIGN expression[e]                                                                       {$$ = (Assign ($i, $e));}
  |  SKIP                                                                                               {$$ = (Skip());}
  |  PRINT LPAREN expression[e] RPAREN                                                                  {$$ = (Print($e));}
  |  IF LPAREN expression[e] RPAREN LBRACE command_list[c1] RBRACE ELSE LBRACE command_list[c2] RBRACE  {$$ = (Cond($e, $c1, $c2));}
  |  IF expression                                                                                      {fatal("Expected \"(\" after if");}
  |  REPEAT expression[e] LBRACE command_list[c1] RBRACE                                                {$$ = (Repeat($e, $c1));}
  |  WHILE expression[e] LBRACE command_list[c1] RBRACE                                                 {$$ = (While($e, $c1));}
  ;

%%



int yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
    return 0;
}

void fatal(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
    exit(1);
}
