# SIGMA Language Interpreter
# Organized Makefile for scalable development

# Compiler and tools
CC = gcc
CFLAGS = -Wall -Wextra -g -I./include
LEX = flex
YACC = bison
YACC_FLAGS = -d

# Directories
SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include
EXAMPLES_DIR = examples
TESTS_DIR = tests

# Output
TARGET = sigma

# Source files
LEX_SRC = $(SRC_DIR)/sigma.l
YACC_SRC = $(SRC_DIR)/sigma.y
C_SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/symbol_table.c $(SRC_DIR)/ast.c

# Generated files
LEX_OUT = $(BUILD_DIR)/lex.yy.c
YACC_OUT = $(BUILD_DIR)/sigma.tab.c
YACC_HDR = $(BUILD_DIR)/sigma.tab.h

# Object files
OBJS = $(BUILD_DIR)/lex.yy.o \
       $(BUILD_DIR)/sigma.tab.o \
       $(BUILD_DIR)/main.o \
       $(BUILD_DIR)/symbol_table.o \
       $(BUILD_DIR)/ast.o

# Default target
all: $(TARGET)

# Create build directory if it doesn't exist
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Link final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lfl

# Generate parser files
$(YACC_OUT) $(YACC_HDR): $(YACC_SRC) | $(BUILD_DIR)
	$(YACC) $(YACC_FLAGS) -o $(YACC_OUT) $(YACC_SRC)

# Generate lexer file
$(LEX_OUT): $(LEX_SRC) $(YACC_HDR) | $(BUILD_DIR)
	$(LEX) -o $(LEX_OUT) $(LEX_SRC)

# Compile lexer
$(BUILD_DIR)/lex.yy.o: $(LEX_OUT)
	$(CC) $(CFLAGS) -c $(LEX_OUT) -o $(BUILD_DIR)/lex.yy.o

# Compile parser
$(BUILD_DIR)/sigma.tab.o: $(YACC_OUT)
	$(CC) $(CFLAGS) -c $(YACC_OUT) -o $(BUILD_DIR)/sigma.tab.o

# Compile main
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c $(INCLUDE_DIR)/sigma.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.c -o $(BUILD_DIR)/main.o

# Compile symbol table
$(BUILD_DIR)/symbol_table.o: $(SRC_DIR)/symbol_table.c $(INCLUDE_DIR)/sigma.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/symbol_table.c -o $(BUILD_DIR)/symbol_table.o

# Compile AST
$(BUILD_DIR)/ast.o: $(SRC_DIR)/ast.c $(INCLUDE_DIR)/sigma.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/ast.c -o $(BUILD_DIR)/ast.o

# Clean build artifacts
clean:
	rm -f $(TARGET)
	rm -rf $(BUILD_DIR)

# Clean everything including old files
distclean: clean
	rm -f lex.yy.c sigma.tab.c sigma.tab.h
	rm -f *.o

# Install (optional)
install: $(TARGET)
	install -d $(DESTDIR)/usr/local/bin
	install -m 755 $(TARGET) $(DESTDIR)/usr/local/bin/

# Rebuild everything
rebuild: clean all

# Help target
help:
	@echo "SIGMA Language Interpreter - Build System"
	@echo ""
	@echo "Available targets:"
	@echo "  all        - Build the interpreter (default)"
	@echo "  clean      - Remove build artifacts"
	@echo "  distclean  - Remove all generated files"
	@echo "  rebuild    - Clean and rebuild everything"
	@echo "  install    - Install to /usr/local/bin"
	@echo "  help       - Show this help message"
	@echo ""
	@echo "Usage examples:"
	@echo "  make              # Build the interpreter"
	@echo "  make test         # Run all tests"
	@echo "  make clean all    # Clean rebuild"

.PHONY: all test clean distclean rebuild install help
