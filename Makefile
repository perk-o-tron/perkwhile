# Define the source files
LEX_FILE = src/lexer.l
YACC_FILE = src/parser.y
PERK_FILE = src/main.perk
# PERK_HTBL = src/main.perk

# Define the output files
BUILD_DIR = build
LEX_C = $(BUILD_DIR)/lex.yy.c
YACC_C = $(BUILD_DIR)/parser.tab.c
YACC_H = $(BUILD_DIR)/parser.tab.h
C_FILE = $(BUILD_DIR)/main.c
# C_HTBL = $(BUILD_DIR)/hashtable.c
OUTPUT = program

# Compiler and flags
CC = gcc
CFLAGS = -Wall -g
PERKC = perkc
PERKFLAGS = 

# Default target
all: $(OUTPUT)

# Generate the parser and lexer files
$(YACC_C) $(YACC_H): $(YACC_FILE)
	bison -Wcounterexamples -o $(YACC_C) -d $(YACC_FILE)

$(LEX_C): $(LEX_FILE)
	flex -o $(LEX_C) $(LEX_FILE)

# Compile perk source to C
$(C_FILE): $(PERK_FILE)
	$(PERKC) $(PERK_FILE) $(PERKFLAGS) -o $(C_FILE)

# Compile perk lib to C (not needed now, needed when all makes sense...)
# $(C_HTBL): $(PERK_HTBL)
# 	$(PERKC) $(PERK_HTBL) $(PERKFLAGS) -o $(C_HTBL)

# Compile the program
$(OUTPUT): $(LEX_C) $(YACC_C) $(C_FILE)
	$(CC) $(CFLAGS) -o $(OUTPUT) $(LEX_C) $(YACC_C) $(C_FILE)

# Clean up generated files
clean:
	rm -f $(LEX_C) $(YACC_C) $(YACC_H) $(OUTPUT)