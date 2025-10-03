%{
#include "../include/sigma.h"

static ASTNode *program_root = NULL;
%}

%union {
    int num;
    char *str;
    struct ASTNode *node;
    struct {
        char **list;
        int count;
    } str_list;
    struct {
        struct ASTNode **list;
        int count;
    } node_list;
}

%token <num> NUMBER
%token <str> IDENTIFIER
%token ALPHA RIZZ NOCAP CAP SUS BUSSIN VIBES RETURN ELSE SQUAD THIS
%token TRALALERO BOMBARDIRO LIRILI PATAPIM

%token EQ NE GE LE GT LT

%type <node> expr condition statement declaration print_statement
%type <node> conditional_statement loop_statement statement_block
%type <node> function_definition array_declaration
%type <node> array_assignment return_statement class_definition
%type <node> member_access method_call primary_expr class_member
%type <node_list> statement_list arg_list class_body_list
%type <str_list> param_list

%left EQ NE
%left GT LT GE LE  
%left '+' '-'
%left '*' '/'
%right UMINUS

%%

program:
    { program_root = create_block_node(); }
    statement_list {
        for (int i = 0; i < $2.count; i++) {
            execute_ast($2.list[i]);
            // Only free non-function definitions
            if ($2.list[i]->type != NODE_FUNC_DEF) {
                free_ast($2.list[i]);
            }
        }
        if ($2.list) free($2.list);
    }
    ;

statement_list:
    /* empty */ {
        $$.list = NULL;
        $$.count = 0;
    }
    | statement_list statement {
        $$.count = $1.count + 1;
        $$.list = realloc($1.list, $$.count * sizeof(ASTNode*));
        $$.list[$1.count] = $2;
    }
    ;

statement:
    declaration ';' { $$ = $1; }
    | print_statement ';' { $$ = $1; }
    | conditional_statement { $$ = $1; }
    | loop_statement { $$ = $1; }
    | function_definition { $$ = $1; }
    | return_statement ';' { $$ = $1; }
    | array_declaration ';' { $$ = $1; }
    | array_assignment ';' { $$ = $1; }
    | class_definition { $$ = $1; }
    | member_access '=' expr ';' {
        if ($1->type == NODE_MEMBER_ACCESS) {
            $$ = create_member_assign_node($1->data.member_access.object,
                                          $1->data.member_access.member_name,
                                          $3);
            free($1);  // Free the temporary member_access node
        } else {
            $$ = create_number_node(0);
        }
    }
    | error ';' {
        yyerrok;
        $$ = create_number_node(0);
    }
    ;

declaration:
    ALPHA IDENTIFIER '=' expr {
        // Check if expr is object creation
        if ($4->type == NODE_OBJECT_CREATE) {
            // Store object in symbol table during execution
            $$ = $4;  // Will be handled specially in execute_ast
            // Need to store var_name in the node somehow...
            // For now, create assignment that will handle object creation
            $$ = create_assign_node($2, $4);
            free($2);
        } else {
            $$ = create_assign_node($2, $4);
            free($2);
        }
    }
    ;

array_declaration:
    ALPHA IDENTIFIER '[' expr ']' {
        int size = eval_ast($4);
        $$ = create_array_decl_node($2, size);
        free_ast($4);
        free($2);
    }
    ;

array_assignment:
    IDENTIFIER '[' expr ']' '=' expr {
        $$ = create_array_assign_node($1, $3, $6);
        free($1);
    }
    ;

print_statement:
    RIZZ expr {
        $$ = create_print_node($2);
    }
    ;

conditional_statement:
    SUS '(' condition ')' statement_block {
        $$ = create_if_node($3, $5, NULL);
    }
    | SUS '(' condition ')' statement_block ELSE statement_block {
        $$ = create_if_node($3, $5, $7);
    }
    ;

loop_statement:
    BUSSIN '(' condition ')' statement_block {
        $$ = create_while_node($3, $5);
    }
    ;

function_definition:
    VIBES IDENTIFIER '(' param_list ')' statement_block {
        $$ = create_func_def_node($2, $4.list, $4.count, $6);
        free($2);
        if ($4.list) {
            for (int i = 0; i < $4.count; i++) {
                free($4.list[i]);
            }
            free($4.list);
        }
    }
    | VIBES IDENTIFIER '(' ')' statement_block {
        $$ = create_func_def_node($2, NULL, 0, $5);
        free($2);
    }
    ;

class_definition:
    SQUAD IDENTIFIER '{' class_body_list '}' {
        // Parse class body to extract properties and methods
        int prop_count = 0;
        int method_count = 0;
        char **properties = NULL;
        char **method_names = NULL;
        char ***method_params = NULL;
        int *method_param_counts = NULL;
        ASTNode **method_bodies = NULL;
        
        // First pass: count properties and methods
        for (int i = 0; i < $4.count; i++) {
            if ($4.list[i]->type == NODE_IDENTIFIER) {
                prop_count++;
            } else if ($4.list[i]->type == NODE_FUNC_DEF) {
                method_count++;
            }
        }
        
        // Allocate arrays
        if (prop_count > 0) {
            properties = malloc(prop_count * sizeof(char*));
        }
        if (method_count > 0) {
            method_names = malloc(method_count * sizeof(char*));
            method_params = malloc(method_count * sizeof(char**));
            method_param_counts = malloc(method_count * sizeof(int));
            method_bodies = malloc(method_count * sizeof(ASTNode*));
        }
        
        // Second pass: fill arrays
        int prop_idx = 0, method_idx = 0;
        for (int i = 0; i < $4.count; i++) {
            if ($4.list[i]->type == NODE_IDENTIFIER) {
                properties[prop_idx++] = strdup($4.list[i]->data.identifier);
                free_ast($4.list[i]);
            } else if ($4.list[i]->type == NODE_FUNC_DEF) {
                method_names[method_idx] = strdup($4.list[i]->data.func_def.name);
                method_param_counts[method_idx] = $4.list[i]->data.func_def.param_count;
                method_params[method_idx] = $4.list[i]->data.func_def.params;
                method_bodies[method_idx] = $4.list[i]->data.func_def.body;
                method_idx++;
                // Don't free func_def completely, we're reusing parts
                free($4.list[i]->data.func_def.name);
                free($4.list[i]);
            }
        }
        
        $$ = create_class_def_node($2, properties, prop_count, method_names,
                                   method_params, method_param_counts,
                                   method_bodies, method_count);
        free($2);
        if ($4.list) free($4.list);
        if (properties) free(properties);
        if (method_names) free(method_names);
        if (method_params) free(method_params);
        if (method_param_counts) free(method_param_counts);
        if (method_bodies) free(method_bodies);
    }
    ;

class_body_list:
    /* empty */ {
        $$.list = NULL;
        $$.count = 0;
    }
    | class_body_list class_member {
        $$.count = $1.count + 1;
        $$.list = realloc($1.list, $$.count * sizeof(ASTNode*));
        $$.list[$1.count] = $2;
    }
    ;

class_member:
    ALPHA IDENTIFIER ';' {
        // Property declaration
        $$ = create_identifier_node($2);
        free($2);
    }
    | VIBES IDENTIFIER '(' param_list ')' statement_block {
        // Method definition
        $$ = create_func_def_node($2, $4.list, $4.count, $6);
        free($2);
        if ($4.list) {
            for (int i = 0; i < $4.count; i++) {
                free($4.list[i]);
            }
            free($4.list);
        }
    }
    | VIBES IDENTIFIER '(' ')' statement_block {
        // Method definition with no parameters
        $$ = create_func_def_node($2, NULL, 0, $5);
        free($2);
    }
    ;

param_list:
    IDENTIFIER {
        $$.count = 1;
        $$.list = malloc(sizeof(char*));
        $$.list[0] = strdup($1);
        free($1);
    }
    | param_list ',' IDENTIFIER {
        $$.count = $1.count + 1;
        $$.list = realloc($1.list, $$.count * sizeof(char*));
        $$.list[$1.count] = strdup($3);
        free($3);
    }
    ;

arg_list:
    expr {
        $$.count = 1;
        $$.list = malloc(sizeof(ASTNode*));
        $$.list[0] = $1;
    }
    | arg_list ',' expr {
        $$.count = $1.count + 1;
        $$.list = realloc($1.list, $$.count * sizeof(ASTNode*));
        $$.list[$1.count] = $3;
    }
    ;

return_statement:
    RETURN expr {
        $$ = create_return_node($2);
    }
    ;

statement_block:
    '{' statement_list '}' {
        $$ = create_block_node();
        for (int i = 0; i < $2.count; i++) {
            block_add_statement($$, $2.list[i]);
        }
        if ($2.list) free($2.list);
    }
    ;

condition:
    expr EQ expr { $$ = create_binary_op_node(EQ, $1, $3); }
    | expr NE expr { $$ = create_binary_op_node(NE, $1, $3); }
    | expr GT expr { $$ = create_binary_op_node(GT, $1, $3); }
    | expr LT expr { $$ = create_binary_op_node(LT, $1, $3); }
    | expr GE expr { $$ = create_binary_op_node(GE, $1, $3); }
    | expr LE expr { $$ = create_binary_op_node(LE, $1, $3); }
    | expr { $$ = $1; }
    ;

expr:
    NUMBER {
        $$ = create_number_node($1);
    }
    | NOCAP {
        $$ = create_number_node(1);
    }
    | CAP {
        $$ = create_number_node(0);
    }
    | THIS {
        $$ = create_number_node(1);
    }
    | TRALALERO {
        $$ = create_number_node(999);  /* shark with Nike shoes = 999 swag points */
    }
    | BOMBARDIRO {
        $$ = create_number_node(747);  /* bomber plane crocodile = 747 */
    }
    | LIRILI {
        $$ = create_number_node(42);   /* cactus elephant flippers = 42 */
    }
    | PATAPIM {
        $$ = create_number_node(0);    /* brr brr patapim = reset to 0 */
    }
    | IDENTIFIER {
        $$ = create_identifier_node($1);
        free($1);
    }
    | IDENTIFIER '[' expr ']' {
        $$ = create_array_access_node($1, $3);
        free($1);
    }
    | IDENTIFIER '(' arg_list ')' {
        // This could be function call or object creation
        // We'll determine at runtime by trying function first, then class
        // For now, create as function call - will be handled in eval
        $$ = create_func_call_node($1, $3.list, $3.count);
        free($1);
    }
    | IDENTIFIER '(' ')' {
        $$ = create_func_call_node($1, NULL, 0);
        free($1);
    }
    | member_access {
        $$ = $1;
    }
    | method_call {
        $$ = $1;
    }
    | expr '+' expr {
        $$ = create_binary_op_node('+', $1, $3);
    }
    | expr '-' expr {
        $$ = create_binary_op_node('-', $1, $3);
    }
    | expr '*' expr {
        $$ = create_binary_op_node('*', $1, $3);
    }
    | expr '/' expr {
        $$ = create_binary_op_node('/', $1, $3);
    }
    | expr EQ expr { $$ = create_binary_op_node(EQ, $1, $3); }
    | expr NE expr { $$ = create_binary_op_node(NE, $1, $3); }
    | expr GT expr { $$ = create_binary_op_node(GT, $1, $3); }
    | expr LT expr { $$ = create_binary_op_node(LT, $1, $3); }
    | expr GE expr { $$ = create_binary_op_node(GE, $1, $3); }
    | expr LE expr { $$ = create_binary_op_node(LE, $1, $3); }
    | '-' expr %prec UMINUS {
        $$ = create_unary_op_node('-', $2);
    }
    | '(' expr ')' {
        $$ = $2;
    }
    ;

member_access:
    primary_expr '.' IDENTIFIER {
        $$ = create_member_access_node($1, $3);
        free($3);
    }
    ;

method_call:
    primary_expr '.' IDENTIFIER '(' arg_list ')' {
        $$ = create_method_call_node($1, $3, $5.list, $5.count);
        free($3);
    }
    | primary_expr '.' IDENTIFIER '(' ')' {
        $$ = create_method_call_node($1, $3, NULL, 0);
        free($3);
    }
    ;

primary_expr:
    IDENTIFIER {
        $$ = create_identifier_node($1);
        free($1);
    }
    | THIS {
        $$ = create_identifier_node("dizz");
    }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s at line %d\n", s, yylineno);
}
