#include "../include/sigma.h"
#include "../build/sigma.tab.h"

/* Function table */
Function function_table[MAX_FUNCTIONS];
int function_count = 0;

/* Class table */
Class class_table[MAX_CLASSES];
int class_count = 0;

/* Call stack */
CallFrame call_stack[MAX_CALL_STACK];
int call_stack_depth = 0;

/* AST Node Creation Functions */

ASTNode* create_number_node(int value) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_NUMBER;
    node->data.number = value;
    return node;
}

ASTNode* create_identifier_node(char *name) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_IDENTIFIER;
    node->data.identifier = strdup(name);
    return node;
}

ASTNode* create_binary_op_node(int op, ASTNode *left, ASTNode *right) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_BINARY_OP;
    node->data.binary.op = op;
    node->data.binary.left = left;
    node->data.binary.right = right;
    return node;
}

ASTNode* create_unary_op_node(int op, ASTNode *operand) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_UNARY_OP;
    node->data.unary.op = op;
    node->data.unary.operand = operand;
    return node;
}

ASTNode* create_assign_node(char *var_name, ASTNode *expr) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_ASSIGN;
    node->data.assign.var_name = strdup(var_name);
    node->data.assign.expr = expr;
    return node;
}

ASTNode* create_print_node(ASTNode *expr) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_PRINT;
    node->data.print.expr = expr;
    return node;
}

ASTNode* create_if_node(ASTNode *condition, ASTNode *then_block, ASTNode *else_block) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_IF;
    node->data.if_stmt.condition = condition;
    node->data.if_stmt.then_block = then_block;
    node->data.if_stmt.else_block = else_block;
    return node;
}

ASTNode* create_while_node(ASTNode *condition, ASTNode *body) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_WHILE;
    node->data.while_stmt.condition = condition;
    node->data.while_stmt.body = body;
    return node;
}

ASTNode* create_block_node(void) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_BLOCK;
    node->data.block.statements = NULL;
    node->data.block.count = 0;
    node->data.block.capacity = 0;
    return node;
}

void block_add_statement(ASTNode *block, ASTNode *stmt) {
    if (block->type != NODE_BLOCK) return;
    
    if (block->data.block.count >= block->data.block.capacity) {
        int new_capacity = block->data.block.capacity == 0 ? 8 : block->data.block.capacity * 2;
        block->data.block.statements = realloc(block->data.block.statements, 
                                               new_capacity * sizeof(ASTNode*));
        block->data.block.capacity = new_capacity;
    }
    
    block->data.block.statements[block->data.block.count++] = stmt;
}

ASTNode* create_func_def_node(char *name, char **params, int param_count, ASTNode *body) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_FUNC_DEF;
    node->data.func_def.name = strdup(name);
    node->data.func_def.params = malloc(param_count * sizeof(char*));
    for (int i = 0; i < param_count; i++) {
        node->data.func_def.params[i] = strdup(params[i]);
    }
    node->data.func_def.param_count = param_count;
    node->data.func_def.body = body;
    return node;
}

ASTNode* create_func_call_node(char *name, ASTNode **args, int arg_count) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_FUNC_CALL;
    node->data.func_call.name = strdup(name);
    node->data.func_call.args = malloc(arg_count * sizeof(ASTNode*));
    for (int i = 0; i < arg_count; i++) {
        node->data.func_call.args[i] = args[i];
    }
    node->data.func_call.arg_count = arg_count;
    return node;
}

ASTNode* create_return_node(ASTNode *expr) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_RETURN;
    node->data.return_stmt.expr = expr;
    return node;
}

ASTNode* create_array_decl_node(char *name, int size) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_ARRAY_DECL;
    node->data.array_decl.name = strdup(name);
    node->data.array_decl.size = size;
    return node;
}

ASTNode* create_array_access_node(char *name, ASTNode *index) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_ARRAY_ACCESS;
    node->data.array_access.name = strdup(name);
    node->data.array_access.index = index;
    return node;
}

ASTNode* create_array_assign_node(char *name, ASTNode *index, ASTNode *value) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_ARRAY_ASSIGN;
    node->data.array_assign.name = strdup(name);
    node->data.array_assign.index = index;
    node->data.array_assign.value = value;
    return node;
}

ASTNode* create_class_def_node(char *name, char **properties, int prop_count,
                                char **method_names, char ***method_params,
                                int *method_param_counts, ASTNode **method_bodies,
                                int method_count) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_CLASS_DEF;
    node->data.class_def.name = strdup(name);
    node->data.class_def.property_count = prop_count;
    node->data.class_def.properties = malloc(prop_count * sizeof(char*));
    for (int i = 0; i < prop_count; i++) {
        node->data.class_def.properties[i] = strdup(properties[i]);
    }
    node->data.class_def.method_count = method_count;
    node->data.class_def.method_names = malloc(method_count * sizeof(char*));
    node->data.class_def.method_params = malloc(method_count * sizeof(char**));
    node->data.class_def.method_param_counts = malloc(method_count * sizeof(int));
    node->data.class_def.method_bodies = malloc(method_count * sizeof(ASTNode*));
    for (int i = 0; i < method_count; i++) {
        node->data.class_def.method_names[i] = strdup(method_names[i]);
        node->data.class_def.method_param_counts[i] = method_param_counts[i];
        node->data.class_def.method_params[i] = malloc(method_param_counts[i] * sizeof(char*));
        for (int j = 0; j < method_param_counts[i]; j++) {
            node->data.class_def.method_params[i][j] = strdup(method_params[i][j]);
        }
        node->data.class_def.method_bodies[i] = method_bodies[i];
    }
    return node;
}

ASTNode* create_object_create_node(char *class_name, ASTNode **args, int arg_count) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_OBJECT_CREATE;
    node->data.object_create.class_name = strdup(class_name);
    node->data.object_create.arg_count = arg_count;
    node->data.object_create.args = malloc(arg_count * sizeof(ASTNode*));
    for (int i = 0; i < arg_count; i++) {
        node->data.object_create.args[i] = args[i];
    }
    return node;
}

ASTNode* create_member_access_node(ASTNode *object, char *member_name) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_MEMBER_ACCESS;
    node->data.member_access.object = object;
    node->data.member_access.member_name = strdup(member_name);
    return node;
}

ASTNode* create_method_call_node(ASTNode *object, char *method_name, ASTNode **args, int arg_count) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_METHOD_CALL;
    node->data.method_call.object = object;
    node->data.method_call.method_name = strdup(method_name);
    node->data.method_call.arg_count = arg_count;
    node->data.method_call.args = malloc(arg_count * sizeof(ASTNode*));
    for (int i = 0; i < arg_count; i++) {
        node->data.method_call.args[i] = args[i];
    }
    return node;
}

ASTNode* create_member_assign_node(ASTNode *object, char *member_name, ASTNode *value) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type = NODE_MEMBER_ASSIGN;
    node->data.member_assign.object = object;
    node->data.member_assign.member_name = strdup(member_name);
    node->data.member_assign.value = value;
    return node;
}

/* AST Evaluation */

int eval_ast(ASTNode *node) {
    if (!node) return 0;
    
    switch (node->type) {
        case NODE_NUMBER:
            return node->data.number;
            
        case NODE_IDENTIFIER:
            return get_symbol_value(node->data.identifier);
            
        case NODE_BINARY_OP: {
            int left = eval_ast(node->data.binary.left);
            int right = eval_ast(node->data.binary.right);
            
            switch (node->data.binary.op) {
                case '+': return left + right;
                case '-': return left - right;
                case '*': return left * right;
                case '/':
                    if (right == 0) {
                        fprintf(stderr, "Error: Division by zero at line %d\n", yylineno);
                        return 0;
                    }
                    return left / right;
                case EQ: return left == right;
                case NE: return left != right;
                case GT: return left > right;
                case LT: return left < right;
                case GE: return left >= right;
                case LE: return left <= right;
                default: return 0;
            }
        }
        
        case NODE_UNARY_OP:
            if (node->data.unary.op == '-') {
                return -eval_ast(node->data.unary.operand);
            }
            return 0;
            
        case NODE_ARRAY_ACCESS: {
            int index = eval_ast(node->data.array_access.index);
            return get_array_element(node->data.array_access.name, index);
        }
        
        case NODE_FUNC_CALL: {
            // First try as function
            Function *func = lookup_function(node->data.func_call.name);
            if (func) {
                if (func->param_count != node->data.func_call.arg_count) {
                    fprintf(stderr, "Error: Function '%s' expects %d arguments, got %d at line %d\n",
                            node->data.func_call.name, func->param_count, 
                            node->data.func_call.arg_count, yylineno);
                    return 0;
                }
                
                // Evaluate arguments
                int args[MAX_PARAMS];
                for (int i = 0; i < node->data.func_call.arg_count; i++) {
                    args[i] = eval_ast(node->data.func_call.args[i]);
                }
                
                return call_function(node->data.func_call.name, args, node->data.func_call.arg_count);
            }
            
            // If not a function, this shouldn't be evaluated (object creation handled elsewhere)
            fprintf(stderr, "Error: Undefined function '%s' at line %d\n", 
                    node->data.func_call.name, yylineno);
            return 0;
        }
        
        case NODE_MEMBER_ACCESS: {
            // Get the object variable name
            if (node->data.member_access.object->type != NODE_IDENTIFIER) {
                fprintf(stderr, "Error: Complex object expressions not supported yet\n");
                return 0;
            }
            char *var_name = node->data.member_access.object->data.identifier;
            
            // Handle 'dizz' keyword
            if (strcmp(var_name, "dizz") == 0) {
                if (call_stack_depth == 0 || call_stack[call_stack_depth - 1].this_object == NULL) {
                    fprintf(stderr, "Error: 'dizz' used outside of method at line %d\n", yylineno);
                    return 0;
                }
                Object *obj = call_stack[call_stack_depth - 1].this_object;
                Class *cls = obj->class_ref;
                
                for (int i = 0; i < cls->property_count; i++) {
                    if (strcmp(cls->properties[i], node->data.member_access.member_name) == 0) {
                        return obj->property_values[i];
                    }
                }
                
                fprintf(stderr, "Error: Property '%s' not found at line %d\n",
                        node->data.member_access.member_name, yylineno);
                return 0;
            }
            
            return get_object_property(var_name, node->data.member_access.member_name);
        }
        
        case NODE_METHOD_CALL: {
            // Get the object variable name
            if (node->data.method_call.object->type != NODE_IDENTIFIER) {
                fprintf(stderr, "Error: Complex object expressions not supported yet\n");
                return 0;
            }
            char *var_name = node->data.method_call.object->data.identifier;
            
            // Evaluate arguments
            int args[MAX_PARAMS];
            for (int i = 0; i < node->data.method_call.arg_count; i++) {
                args[i] = eval_ast(node->data.method_call.args[i]);
            }
            
            return call_method(var_name, node->data.method_call.method_name, 
                             args, node->data.method_call.arg_count);
        }
        
        default:
            return 0;
    }
}

/* AST Execution */

void execute_ast(ASTNode *node) {
    if (!node) return;
    
    // Check for return in function
    if (call_stack_depth > 0 && call_stack[call_stack_depth - 1].has_returned) {
        return;
    }
    
    switch (node->type) {
        case NODE_ASSIGN: {
            // Check if the expression is a function call that's actually object creation
            if (node->data.assign.expr->type == NODE_FUNC_CALL) {
                // Check if it's a class name
                Class *cls = lookup_class(node->data.assign.expr->data.func_call.name);
                if (cls) {
                    // It's object creation
                    int args[MAX_PARAMS];
                    for (int i = 0; i < node->data.assign.expr->data.func_call.arg_count; i++) {
                        args[i] = eval_ast(node->data.assign.expr->data.func_call.args[i]);
                    }
                    create_object(node->data.assign.var_name,
                                node->data.assign.expr->data.func_call.name,
                                args, node->data.assign.expr->data.func_call.arg_count);
                    break;
                }
            } else if (node->data.assign.expr->type == NODE_OBJECT_CREATE) {
                // Explicit object creation
                int args[MAX_PARAMS];
                for (int i = 0; i < node->data.assign.expr->data.object_create.arg_count; i++) {
                    args[i] = eval_ast(node->data.assign.expr->data.object_create.args[i]);
                }
                create_object(node->data.assign.var_name,
                            node->data.assign.expr->data.object_create.class_name,
                            args, node->data.assign.expr->data.object_create.arg_count);
                break;
            }
            
            // Regular assignment
            int value = eval_ast(node->data.assign.expr);
            set_symbol_value(node->data.assign.var_name, value);
            break;
        }
        
        case NODE_PRINT: {
            int value = eval_ast(node->data.print.expr);
            printf("%d\n", value);
            break;
        }
        
        case NODE_IF: {
            int condition = eval_ast(node->data.if_stmt.condition);
            if (condition) {
                execute_ast(node->data.if_stmt.then_block);
            } else if (node->data.if_stmt.else_block) {
                execute_ast(node->data.if_stmt.else_block);
            }
            break;
        }
        
        case NODE_WHILE: {
            while (eval_ast(node->data.while_stmt.condition)) {
                execute_ast(node->data.while_stmt.body);
                // Check for return in function
                if (call_stack_depth > 0 && call_stack[call_stack_depth - 1].has_returned) {
                    break;
                }
            }
            break;
        }
        
        case NODE_BLOCK: {
            for (int i = 0; i < node->data.block.count; i++) {
                execute_ast(node->data.block.statements[i]);
                // Check for return in function
                if (call_stack_depth > 0 && call_stack[call_stack_depth - 1].has_returned) {
                    break;
                }
            }
            break;
        }
        
        case NODE_FUNC_DEF: {
            register_function(node->data.func_def.name, 
                            node->data.func_def.params,
                            node->data.func_def.param_count,
                            node->data.func_def.body);
            break;
        }
        
        case NODE_RETURN: {
            if (call_stack_depth > 0) {
                int value = eval_ast(node->data.return_stmt.expr);
                call_stack[call_stack_depth - 1].return_value = value;
                call_stack[call_stack_depth - 1].has_returned = 1;
            } else {
                fprintf(stderr, "Error: Return statement outside function at line %d\n", yylineno);
            }
            break;
        }
        
        case NODE_ARRAY_DECL: {
            create_array(node->data.array_decl.name, node->data.array_decl.size);
            break;
        }
        
        case NODE_ARRAY_ASSIGN: {
            int index = eval_ast(node->data.array_assign.index);
            int value = eval_ast(node->data.array_assign.value);
            set_array_element(node->data.array_assign.name, index, value);
            break;
        }
        
        case NODE_CLASS_DEF: {
            register_class(node->data.class_def.name,
                         node->data.class_def.properties,
                         node->data.class_def.property_count,
                         node->data.class_def.method_names,
                         node->data.class_def.method_params,
                         node->data.class_def.method_param_counts,
                         node->data.class_def.method_bodies,
                         node->data.class_def.method_count);
            break;
        }
        
        case NODE_MEMBER_ASSIGN: {
            // Get the object variable name
            if (node->data.member_assign.object->type != NODE_IDENTIFIER) {
                fprintf(stderr, "Error: Complex object expressions not supported yet\n");
                break;
            }
            char *var_name = node->data.member_assign.object->data.identifier;
            int value = eval_ast(node->data.member_assign.value);
            set_object_property(var_name, node->data.member_assign.member_name, value);
            break;
        }
        
        default:
            // For expression nodes, just evaluate them
            eval_ast(node);
            break;
    }
}

/* Free AST */

void free_ast(ASTNode *node) {
    if (!node) return;
    
    switch (node->type) {
        case NODE_IDENTIFIER:
            free(node->data.identifier);
            break;
            
        case NODE_BINARY_OP:
            free_ast(node->data.binary.left);
            free_ast(node->data.binary.right);
            break;
            
        case NODE_UNARY_OP:
            free_ast(node->data.unary.operand);
            break;
            
        case NODE_ASSIGN:
            free(node->data.assign.var_name);
            free_ast(node->data.assign.expr);
            break;
            
        case NODE_PRINT:
            free_ast(node->data.print.expr);
            break;
            
        case NODE_IF:
            free_ast(node->data.if_stmt.condition);
            free_ast(node->data.if_stmt.then_block);
            free_ast(node->data.if_stmt.else_block);
            break;
            
        case NODE_WHILE:
            free_ast(node->data.while_stmt.condition);
            free_ast(node->data.while_stmt.body);
            break;
            
        case NODE_BLOCK:
            for (int i = 0; i < node->data.block.count; i++) {
                free_ast(node->data.block.statements[i]);
            }
            free(node->data.block.statements);
            break;
            
        case NODE_FUNC_DEF:
            free(node->data.func_def.name);
            for (int i = 0; i < node->data.func_def.param_count; i++) {
                free(node->data.func_def.params[i]);
            }
            free(node->data.func_def.params);
            free_ast(node->data.func_def.body);
            break;
            
        case NODE_FUNC_CALL:
            free(node->data.func_call.name);
            for (int i = 0; i < node->data.func_call.arg_count; i++) {
                free_ast(node->data.func_call.args[i]);
            }
            free(node->data.func_call.args);
            break;
            
        case NODE_RETURN:
            free_ast(node->data.return_stmt.expr);
            break;
            
        case NODE_ARRAY_DECL:
            free(node->data.array_decl.name);
            break;
            
        case NODE_ARRAY_ACCESS:
            free(node->data.array_access.name);
            free_ast(node->data.array_access.index);
            break;
            
        case NODE_ARRAY_ASSIGN:
            free(node->data.array_assign.name);
            free_ast(node->data.array_assign.index);
            free_ast(node->data.array_assign.value);
            break;
            
        case NODE_CLASS_DEF:
            free(node->data.class_def.name);
            for (int i = 0; i < node->data.class_def.property_count; i++) {
                free(node->data.class_def.properties[i]);
            }
            free(node->data.class_def.properties);
            for (int i = 0; i < node->data.class_def.method_count; i++) {
                free(node->data.class_def.method_names[i]);
                for (int j = 0; j < node->data.class_def.method_param_counts[i]; j++) {
                    free(node->data.class_def.method_params[i][j]);
                }
                free(node->data.class_def.method_params[i]);
                // Note: method_bodies freed later, stored in class table
            }
            free(node->data.class_def.method_names);
            free(node->data.class_def.method_params);
            free(node->data.class_def.method_param_counts);
            free(node->data.class_def.method_bodies);
            break;
            
        case NODE_OBJECT_CREATE:
            free(node->data.object_create.class_name);
            for (int i = 0; i < node->data.object_create.arg_count; i++) {
                free_ast(node->data.object_create.args[i]);
            }
            free(node->data.object_create.args);
            break;
            
        case NODE_MEMBER_ACCESS:
            free_ast(node->data.member_access.object);
            free(node->data.member_access.member_name);
            break;
            
        case NODE_METHOD_CALL:
            free_ast(node->data.method_call.object);
            free(node->data.method_call.method_name);
            for (int i = 0; i < node->data.method_call.arg_count; i++) {
                free_ast(node->data.method_call.args[i]);
            }
            free(node->data.method_call.args);
            break;
            
        case NODE_MEMBER_ASSIGN:
            free_ast(node->data.member_assign.object);
            free(node->data.member_assign.member_name);
            free_ast(node->data.member_assign.value);
            break;
            
        default:
            break;
    }
    
    free(node);
}

/* Function Table Management */

void register_function(const char *name, char **params, int param_count, ASTNode *body) {
    if (function_count >= MAX_FUNCTIONS) {
        fprintf(stderr, "Error: Too many functions (max %d)\n", MAX_FUNCTIONS);
        return;
    }
    
    // Check if function already exists
    for (int i = 0; i < function_count; i++) {
        if (strcmp(function_table[i].name, name) == 0) {
            fprintf(stderr, "Error: Function '%s' already defined\n", name);
            return;
        }
    }
    
    function_table[function_count].name = strdup(name);
    function_table[function_count].param_count = param_count;
    for (int i = 0; i < param_count; i++) {
        function_table[function_count].params[i].name = strdup(params[i]);
    }
    function_table[function_count].body = body;
    function_count++;
}

Function* lookup_function(const char *name) {
    for (int i = 0; i < function_count; i++) {
        if (strcmp(function_table[i].name, name) == 0) {
            return &function_table[i];
        }
    }
    return NULL;
}

int call_function(const char *name, int *args, int arg_count) {
    Function *func = lookup_function(name);
    if (!func) return 0;
    
    if (call_stack_depth >= MAX_CALL_STACK) {
        fprintf(stderr, "Error: Call stack overflow\n");
        return 0;
    }
    
    // Create new call frame
    CallFrame *frame = &call_stack[call_stack_depth++];
    frame->local_symbol_count = 0;
    frame->return_value = 0;
    frame->has_returned = 0;
    
    // Initialize parameters as local variables
    for (int i = 0; i < arg_count; i++) {
        set_symbol_value(func->params[i].name, args[i]);
    }
    
    // Execute function body
    execute_ast(func->body);
    
    int return_val = frame->return_value;
    
    // Clean up call frame
    for (int i = 0; i < frame->local_symbol_count; i++) {
        if (frame->local_symbols[i].name) {
            free(frame->local_symbols[i].name);
            if (frame->local_symbols[i].type == TYPE_ARRAY && frame->local_symbols[i].defined) {
                free(frame->local_symbols[i].value.array_value.data);
            }
        }
    }
    
    call_stack_depth--;
    
    return return_val;
}

/* Class Table Management */

void register_class(const char *name, char **properties, int property_count,
                    char **method_names, char ***method_params,
                    int *method_param_counts, ASTNode **method_bodies,
                    int method_count) {
    if (class_count >= MAX_CLASSES) {
        fprintf(stderr, "Error: Too many classes (max %d)\n", MAX_CLASSES);
        return;
    }
    
    // Check if class already exists
    for (int i = 0; i < class_count; i++) {
        if (strcmp(class_table[i].name, name) == 0) {
            fprintf(stderr, "Error: Class '%s' already defined\n", name);
            return;
        }
    }
    
    class_table[class_count].name = strdup(name);
    class_table[class_count].property_count = property_count;
    class_table[class_count].properties = malloc(property_count * sizeof(char*));
    for (int i = 0; i < property_count; i++) {
        class_table[class_count].properties[i] = strdup(properties[i]);
    }
    
    class_table[class_count].method_count = method_count;
    class_table[class_count].methods = malloc(method_count * sizeof(Method));
    class_table[class_count].constructor_index = -1;
    
    for (int i = 0; i < method_count; i++) {
        class_table[class_count].methods[i].name = strdup(method_names[i]);
        class_table[class_count].methods[i].param_count = method_param_counts[i];
        class_table[class_count].methods[i].params = malloc(method_param_counts[i] * sizeof(char*));
        for (int j = 0; j < method_param_counts[i]; j++) {
            class_table[class_count].methods[i].params[j] = strdup(method_params[i][j]);
        }
        class_table[class_count].methods[i].body = method_bodies[i];
        
        // Check if this is the constructor
        if (strcmp(method_names[i], "init") == 0) {
            class_table[class_count].constructor_index = i;
        }
    }
    
    class_count++;
}

Class* lookup_class(const char *name) {
    for (int i = 0; i < class_count; i++) {
        if (strcmp(class_table[i].name, name) == 0) {
            return &class_table[i];
        }
    }
    return NULL;
}

void create_object(const char *var_name, const char *class_name, int *args, int arg_count) {
    Class *cls = lookup_class(class_name);
    if (!cls) {
        fprintf(stderr, "Error: Undefined class '%s' at line %d\n", class_name, yylineno);
        return;
    }
    
    // Check if variable already exists
    int idx = lookup_symbol(var_name);
    if (idx != -1) {
        fprintf(stderr, "Error: Variable '%s' already exists at line %d\n", var_name, yylineno);
        return;
    }
    
    extern Symbol symbol_table[];
    extern int symbol_count;
    
    if (symbol_count >= MAX_SYMBOLS) {
        fprintf(stderr, "Error: Too many variables (max %d) at line %d\n", MAX_SYMBOLS, yylineno);
        return;
    }
    
    // Create object
    symbol_table[symbol_count].name = strdup(var_name);
    symbol_table[symbol_count].type = TYPE_OBJECT;
    symbol_table[symbol_count].value.object_value.class_ref = cls;
    symbol_table[symbol_count].value.object_value.property_values = 
        calloc(cls->property_count, sizeof(int));
    symbol_table[symbol_count].defined = 1;
    
    // Call constructor if exists
    if (cls->constructor_index >= 0) {
        Method *constructor = &cls->methods[cls->constructor_index];
        
        if (constructor->param_count != arg_count) {
            fprintf(stderr, "Error: Constructor expects %d arguments, got %d at line %d\n",
                    constructor->param_count, arg_count, yylineno);
        } else {
            // Create call frame for constructor
            if (call_stack_depth >= MAX_CALL_STACK) {
                fprintf(stderr, "Error: Call stack overflow\n");
                return;
            }
            
            CallFrame *frame = &call_stack[call_stack_depth++];
            frame->local_symbol_count = 0;
            frame->return_value = 0;
            frame->has_returned = 0;
            frame->this_object = &symbol_table[symbol_count].value.object_value;
            
            // Initialize parameters
            for (int i = 0; i < arg_count; i++) {
                set_symbol_value(constructor->params[i], args[i]);
            }
            
            // Execute constructor
            execute_ast(constructor->body);
            
            // Clean up call frame
            for (int i = 0; i < frame->local_symbol_count; i++) {
                if (frame->local_symbols[i].name) {
                    free(frame->local_symbols[i].name);
                    if (frame->local_symbols[i].type == TYPE_ARRAY && frame->local_symbols[i].defined) {
                        free(frame->local_symbols[i].value.array_value.data);
                    }
                }
            }
            
            call_stack_depth--;
        }
    }
    
    symbol_count++;
}

int get_object_property(const char *var_name, const char *prop_name) {
    int idx = lookup_symbol(var_name);
    if (idx == -1) {
        fprintf(stderr, "Error: Undefined variable '%s' at line %d\n", var_name, yylineno);
        return 0;
    }
    
    extern Symbol symbol_table[];
    
    if (symbol_table[idx].type != TYPE_OBJECT) {
        fprintf(stderr, "Error: Variable '%s' is not an object at line %d\n", var_name, yylineno);
        return 0;
    }
    
    Object *obj = &symbol_table[idx].value.object_value;
    Class *cls = obj->class_ref;
    
    // Find property index
    for (int i = 0; i < cls->property_count; i++) {
        if (strcmp(cls->properties[i], prop_name) == 0) {
            return obj->property_values[i];
        }
    }
    
    fprintf(stderr, "Error: Property '%s' not found in class '%s' at line %d\n",
            prop_name, cls->name, yylineno);
    return 0;
}

void set_object_property(const char *var_name, const char *prop_name, int value) {
    // Handle 'dizz' keyword
    if (strcmp(var_name, "dizz") == 0) {
        if (call_stack_depth == 0 || call_stack[call_stack_depth - 1].this_object == NULL) {
            fprintf(stderr, "Error: 'dizz' used outside of method at line %d\n", yylineno);
            return;
        }
        Object *obj = call_stack[call_stack_depth - 1].this_object;
        Class *cls = obj->class_ref;
        
        for (int i = 0; i < cls->property_count; i++) {
            if (strcmp(cls->properties[i], prop_name) == 0) {
                obj->property_values[i] = value;
                return;
            }
        }
        
        fprintf(stderr, "Error: Property '%s' not found in class '%s' at line %d\n",
                prop_name, cls->name, yylineno);
        return;
    }
    
    int idx = lookup_symbol(var_name);
    if (idx == -1) {
        fprintf(stderr, "Error: Undefined variable '%s' at line %d\n", var_name, yylineno);
        return;
    }
    
    extern Symbol symbol_table[];
    
    if (symbol_table[idx].type != TYPE_OBJECT) {
        fprintf(stderr, "Error: Variable '%s' is not an object at line %d\n", var_name, yylineno);
        return;
    }
    
    Object *obj = &symbol_table[idx].value.object_value;
    Class *cls = obj->class_ref;
    
    // Find property index
    for (int i = 0; i < cls->property_count; i++) {
        if (strcmp(cls->properties[i], prop_name) == 0) {
            obj->property_values[i] = value;
            return;
        }
    }
    
    fprintf(stderr, "Error: Property '%s' not found in class '%s' at line %d\n",
            prop_name, cls->name, yylineno);
}

int call_method(const char *var_name, const char *method_name, int *args, int arg_count) {
    int idx = lookup_symbol(var_name);
    if (idx == -1) {
        fprintf(stderr, "Error: Undefined variable '%s' at line %d\n", var_name, yylineno);
        return 0;
    }
    
    extern Symbol symbol_table[];
    
    if (symbol_table[idx].type != TYPE_OBJECT) {
        fprintf(stderr, "Error: Variable '%s' is not an object at line %d\n", var_name, yylineno);
        return 0;
    }
    
    Object *obj = &symbol_table[idx].value.object_value;
    Class *cls = obj->class_ref;
    
    // Find method
    Method *method = NULL;
    for (int i = 0; i < cls->method_count; i++) {
        if (strcmp(cls->methods[i].name, method_name) == 0) {
            method = &cls->methods[i];
            break;
        }
    }
    
    if (!method) {
        fprintf(stderr, "Error: Method '%s' not found in class '%s' at line %d\n",
                method_name, cls->name, yylineno);
        return 0;
    }
    
    if (method->param_count != arg_count) {
        fprintf(stderr, "Error: Method '%s' expects %d arguments, got %d at line %d\n",
                method_name, method->param_count, arg_count, yylineno);
        return 0;
    }
    
    // Create call frame for method
    if (call_stack_depth >= MAX_CALL_STACK) {
        fprintf(stderr, "Error: Call stack overflow\n");
        return 0;
    }
    
    CallFrame *frame = &call_stack[call_stack_depth++];
    frame->local_symbol_count = 0;
    frame->return_value = 0;
    frame->has_returned = 0;
    frame->this_object = obj;
    
    // Initialize parameters
    for (int i = 0; i < arg_count; i++) {
        set_symbol_value(method->params[i], args[i]);
    }
    
    // Execute method
    execute_ast(method->body);
    
    int return_val = frame->return_value;
    
    // Clean up call frame
    for (int i = 0; i < frame->local_symbol_count; i++) {
        if (frame->local_symbols[i].name) {
            free(frame->local_symbols[i].name);
            if (frame->local_symbols[i].type == TYPE_ARRAY && frame->local_symbols[i].defined) {
                free(frame->local_symbols[i].value.array_value.data);
            }
        }
    }
    
    call_stack_depth--;
    
    return return_val;
}
