#include "../include/sigma.h"

/* Symbol table implementation */
Symbol symbol_table[MAX_SYMBOLS];
int symbol_count = 0;

/* Error handling - don't exit, return error codes */
static int has_error = 0;

/* Get current symbol context (global or local) */
static Symbol* get_symbol_context(int *count) {
    extern CallFrame call_stack[];
    extern int call_stack_depth;
    
    if (call_stack_depth > 0) {
        *count = call_stack[call_stack_depth - 1].local_symbol_count;
        return call_stack[call_stack_depth - 1].local_symbols;
    } else {
        *count = symbol_count;
        return symbol_table;
    }
}

static void set_symbol_context_count(int count) {
    extern CallFrame call_stack[];
    extern int call_stack_depth;
    
    if (call_stack_depth > 0) {
        call_stack[call_stack_depth - 1].local_symbol_count = count;
    } else {
        symbol_count = count;
    }
}

void symbol_table_init(void) {
    symbol_count = 0;
    has_error = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (i < symbol_count && symbol_table[i].name) {
            free(symbol_table[i].name);
            if (symbol_table[i].type == TYPE_ARRAY && symbol_table[i].defined) {
                free(symbol_table[i].value.array_value.data);
            } else if (symbol_table[i].type == TYPE_OBJECT && symbol_table[i].defined) {
                free(symbol_table[i].value.object_value.property_values);
            }
        }
        symbol_table[i].name = NULL;
        symbol_table[i].type = TYPE_INT;
        symbol_table[i].value.int_value = 0;
        symbol_table[i].defined = 0;
    }
}

int lookup_symbol(const char *name) {
    int count;
    Symbol *symbols = get_symbol_context(&count);
    
    for (int i = 0; i < count; i++) {
        if (symbols[i].name && strcmp(symbols[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int get_symbol_value(const char *name) {
    // Handle 'dizz.property' - should not be called directly for 'dizz'
    if (strcmp(name, "dizz") == 0) {
        fprintf(stderr, "Error: Cannot use 'dizz' as a value at line %d\n", yylineno);
        has_error = 1;
        return 0;
    }
    
    int count;
    Symbol *symbols = get_symbol_context(&count);
    int idx = lookup_symbol(name);
    
    if (idx == -1 || !symbols[idx].defined) {
        fprintf(stderr, "Error: Undefined variable '%s' at line %d\n", name, yylineno);
        has_error = 1;
        return 0;
    }
    
    if (symbols[idx].type != TYPE_INT) {
        fprintf(stderr, "Error: Variable '%s' is not an integer at line %d\n", name, yylineno);
        has_error = 1;
        return 0;
    }
    
    return symbols[idx].value.int_value;
}

void set_symbol_value(const char *name, int value) {
    int count;
    Symbol *symbols = get_symbol_context(&count);
    int idx = lookup_symbol(name);
    
    if (idx == -1) {
        if (count >= MAX_SYMBOLS) {
            fprintf(stderr, "Error: Too many variables (max %d) at line %d\n", MAX_SYMBOLS, yylineno);
            has_error = 1;
            return;
        }
        symbols[count].name = strdup(name);
        symbols[count].type = TYPE_INT;
        symbols[count].value.int_value = value;
        symbols[count].defined = 1;
        set_symbol_context_count(count + 1);
    } else {
        if (symbols[idx].type != TYPE_INT) {
            fprintf(stderr, "Error: Cannot assign integer to non-integer variable '%s' at line %d\n", 
                    name, yylineno);
            has_error = 1;
            return;
        }
        symbols[idx].value.int_value = value;
        symbols[idx].defined = 1;
    }
}

/* Check if variable exists (for print by name) */
int symbol_exists(const char *name) {
    int count;
    Symbol *symbols = get_symbol_context(&count);
    int idx = lookup_symbol(name);
    return (idx != -1 && symbols[idx].defined);
}

/* Array functions */

void create_array(const char *name, int size) {
    int count;
    Symbol *symbols = get_symbol_context(&count);
    int idx = lookup_symbol(name);
    
    if (idx != -1) {
        fprintf(stderr, "Error: Variable '%s' already exists at line %d\n", name, yylineno);
        has_error = 1;
        return;
    }
    
    if (size <= 0 || size > MAX_ARRAY_SIZE) {
        fprintf(stderr, "Error: Invalid array size %d at line %d\n", size, yylineno);
        has_error = 1;
        return;
    }
    
    if (count >= MAX_SYMBOLS) {
        fprintf(stderr, "Error: Too many variables (max %d) at line %d\n", MAX_SYMBOLS, yylineno);
        has_error = 1;
        return;
    }
    
    symbols[count].name = strdup(name);
    symbols[count].type = TYPE_ARRAY;
    symbols[count].value.array_value.size = size;
    symbols[count].value.array_value.data = calloc(size, sizeof(int));
    symbols[count].defined = 1;
    set_symbol_context_count(count + 1);
}

int get_array_element(const char *name, int index) {
    int count;
    Symbol *symbols = get_symbol_context(&count);
    int idx = lookup_symbol(name);
    
    if (idx == -1 || !symbols[idx].defined) {
        fprintf(stderr, "Error: Undefined array '%s' at line %d\n", name, yylineno);
        has_error = 1;
        return 0;
    }
    
    if (symbols[idx].type != TYPE_ARRAY) {
        fprintf(stderr, "Error: Variable '%s' is not an array at line %d\n", name, yylineno);
        has_error = 1;
        return 0;
    }
    
    if (index < 0 || index >= symbols[idx].value.array_value.size) {
        fprintf(stderr, "Error: Array index %d out of bounds for '%s' at line %d\n", 
                index, name, yylineno);
        has_error = 1;
        return 0;
    }
    
    return symbols[idx].value.array_value.data[index];
}

void set_array_element(const char *name, int index, int value) {
    int count;
    Symbol *symbols = get_symbol_context(&count);
    int idx = lookup_symbol(name);
    
    if (idx == -1 || !symbols[idx].defined) {
        fprintf(stderr, "Error: Undefined array '%s' at line %d\n", name, yylineno);
        has_error = 1;
        return;
    }
    
    if (symbols[idx].type != TYPE_ARRAY) {
        fprintf(stderr, "Error: Variable '%s' is not an array at line %d\n", name, yylineno);
        has_error = 1;
        return;
    }
    
    if (index < 0 || index >= symbols[idx].value.array_value.size) {
        fprintf(stderr, "Error: Array index %d out of bounds for '%s' at line %d\n", 
                index, name, yylineno);
        has_error = 1;
        return;
    }
    
    symbols[idx].value.array_value.data[index] = value;
}

/* Get error status */
int has_symbol_error(void) {
    return has_error;
}

void clear_symbol_error(void) {
    has_error = 0;
}
