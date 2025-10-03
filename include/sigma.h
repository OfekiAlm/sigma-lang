#ifndef SIGMA_H
#define SIGMA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Symbol table */
#define MAX_SYMBOLS 100
#define MAX_ARRAY_SIZE 1000
#define MAX_FUNCTIONS 50
#define MAX_PARAMS 10
#define MAX_CALL_STACK 100

/* Symbol types */
typedef enum {
    TYPE_INT,
    TYPE_ARRAY,
    TYPE_FUNCTION,
    TYPE_CLASS,
    TYPE_OBJECT
} SymbolType;

/* Array structure */
typedef struct {
    int *data;
    int size;
} Array;

/* Function parameter */
typedef struct {
    char *name;
} Parameter;

/* Function structure */
typedef struct ASTNode ASTNode;

typedef struct {
    char *name;
    Parameter params[MAX_PARAMS];
    int param_count;
    ASTNode *body;
} Function;

/* Class property */
typedef struct {
    char *name;
    int value;
} Property;

/* Class method */
typedef struct {
    char *name;
    char **params;
    int param_count;
    ASTNode *body;
} Method;

/* Class definition */
typedef struct {
    char *name;
    char **properties;
    int property_count;
    Method *methods;
    int method_count;
    int constructor_index;  // Index of init method, -1 if none
} Class;

/* Object instance */
typedef struct {
    Class *class_ref;
    int *property_values;
} Object;

/* Symbol table entry */
typedef struct {
    char *name;
    SymbolType type;
    int defined;
    union {
        int int_value;
        Array array_value;
        Object object_value;
    } value;
} Symbol;

/* AST Node Types */
typedef enum {
    NODE_NUMBER,
    NODE_IDENTIFIER,
    NODE_BINARY_OP,
    NODE_UNARY_OP,
    NODE_ASSIGN,
    NODE_PRINT,
    NODE_IF,
    NODE_WHILE,
    NODE_BLOCK,
    NODE_FUNC_DEF,
    NODE_FUNC_CALL,
    NODE_RETURN,
    NODE_ARRAY_DECL,
    NODE_ARRAY_ACCESS,
    NODE_ARRAY_ASSIGN,
    NODE_CLASS_DEF,
    NODE_OBJECT_CREATE,
    NODE_MEMBER_ACCESS,
    NODE_METHOD_CALL,
    NODE_MEMBER_ASSIGN
} NodeType;

/* AST Node */
struct ASTNode {
    NodeType type;
    union {
        int number;
        char *identifier;
        struct {
            int op;
            struct ASTNode *left;
            struct ASTNode *right;
        } binary;
        struct {
            int op;
            struct ASTNode *operand;
        } unary;
        struct {
            char *var_name;
            struct ASTNode *expr;
        } assign;
        struct {
            struct ASTNode *expr;
        } print;
        struct {
            struct ASTNode *condition;
            struct ASTNode *then_block;
            struct ASTNode *else_block;
        } if_stmt;
        struct {
            struct ASTNode *condition;
            struct ASTNode *body;
        } while_stmt;
        struct {
            struct ASTNode **statements;
            int count;
            int capacity;
        } block;
        struct {
            char *name;
            char **params;
            int param_count;
            struct ASTNode *body;
        } func_def;
        struct {
            char *name;
            struct ASTNode **args;
            int arg_count;
        } func_call;
        struct {
            struct ASTNode *expr;
        } return_stmt;
        struct {
            char *name;
            int size;
        } array_decl;
        struct {
            char *name;
            struct ASTNode *index;
        } array_access;
        struct {
            char *name;
            struct ASTNode *index;
            struct ASTNode *value;
        } array_assign;
        struct {
            char *name;
            char **properties;
            int property_count;
            char **method_names;
            char ***method_params;
            int *method_param_counts;
            struct ASTNode **method_bodies;
            int method_count;
        } class_def;
        struct {
            char *class_name;
            struct ASTNode **args;
            int arg_count;
        } object_create;
        struct {
            struct ASTNode *object;
            char *member_name;
        } member_access;
        struct {
            struct ASTNode *object;
            char *method_name;
            struct ASTNode **args;
            int arg_count;
        } method_call;
        struct {
            struct ASTNode *object;
            char *member_name;
            struct ASTNode *value;
        } member_assign;
    } data;
};

/* Function table */
extern Function function_table[MAX_FUNCTIONS];
extern int function_count;

/* Class table */
#define MAX_CLASSES 50
extern Class class_table[MAX_CLASSES];
extern int class_count;

/* Call stack for function execution */
typedef struct {
    Symbol local_symbols[MAX_SYMBOLS];
    int local_symbol_count;
    int return_value;
    int has_returned;
    Object *this_object;  // For method calls
} CallFrame;

extern CallFrame call_stack[MAX_CALL_STACK];
extern int call_stack_depth;

/* Global symbol table */
extern Symbol symbol_table[MAX_SYMBOLS];
extern int symbol_count;

/* AST functions */
ASTNode* create_number_node(int value);
ASTNode* create_identifier_node(char *name);
ASTNode* create_binary_op_node(int op, ASTNode *left, ASTNode *right);
ASTNode* create_unary_op_node(int op, ASTNode *operand);
ASTNode* create_assign_node(char *var_name, ASTNode *expr);
ASTNode* create_print_node(ASTNode *expr);
ASTNode* create_if_node(ASTNode *condition, ASTNode *then_block, ASTNode *else_block);
ASTNode* create_while_node(ASTNode *condition, ASTNode *body);
ASTNode* create_block_node(void);
void block_add_statement(ASTNode *block, ASTNode *stmt);
ASTNode* create_func_def_node(char *name, char **params, int param_count, ASTNode *body);
ASTNode* create_func_call_node(char *name, ASTNode **args, int arg_count);
ASTNode* create_return_node(ASTNode *expr);
ASTNode* create_array_decl_node(char *name, int size);
ASTNode* create_array_access_node(char *name, ASTNode *index);
ASTNode* create_array_assign_node(char *name, ASTNode *index, ASTNode *value);
ASTNode* create_class_def_node(char *name, char **properties, int prop_count, 
                                char **method_names, char ***method_params, 
                                int *method_param_counts, ASTNode **method_bodies, 
                                int method_count);
ASTNode* create_object_create_node(char *class_name, ASTNode **args, int arg_count);
ASTNode* create_member_access_node(ASTNode *object, char *member_name);
ASTNode* create_method_call_node(ASTNode *object, char *method_name, ASTNode **args, int arg_count);
ASTNode* create_member_assign_node(ASTNode *object, char *member_name, ASTNode *value);
int eval_ast(ASTNode *node);
void execute_ast(ASTNode *node);
void free_ast(ASTNode *node);

/* Symbol table functions */
int lookup_symbol(const char *name);
int get_symbol_value(const char *name);
void set_symbol_value(const char *name, int value);
int symbol_exists(const char *name);
void symbol_table_init(void);
int has_symbol_error(void);
void clear_symbol_error(void);

/* Array functions */
void create_array(const char *name, int size);
int get_array_element(const char *name, int index);
void set_array_element(const char *name, int index, int value);

/* Function table functions */
void register_function(const char *name, char **params, int param_count, ASTNode *body);
Function* lookup_function(const char *name);
int call_function(const char *name, int *args, int arg_count);

/* Class table functions */
void register_class(const char *name, char **properties, int property_count,
                    char **method_names, char ***method_params, 
                    int *method_param_counts, ASTNode **method_bodies, 
                    int method_count);
Class* lookup_class(const char *name);
void create_object(const char *var_name, const char *class_name, int *args, int arg_count);
int get_object_property(const char *var_name, const char *prop_name);
void set_object_property(const char *var_name, const char *prop_name, int value);
int call_method(const char *var_name, const char *method_name, int *args, int arg_count);

/* Parser functions */
void yyerror(const char *s);
int yylex(void);
int yyparse(void);

extern FILE *yyin;
extern int yylineno;

#endif /* SIGMA_H */
