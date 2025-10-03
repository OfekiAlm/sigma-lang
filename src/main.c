#include "../include/sigma.h"

int main(int argc, char **argv) {
    // Initialize symbol table
    symbol_table_init();
    
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            fprintf(stderr, "Error: Cannot open file '%s'\n", argv[1]);
            return 1;
        }
    } else {
        yyin = stdin;
    }
    
    int result = yyparse();
    
    // Check for symbol table errors
    if (has_symbol_error()) {
        fprintf(stderr, "Program completed with errors.\n");
        result = 1;
    }
    
    if (yyin != stdin) {
        fclose(yyin);
    }
    
    return result;
}
