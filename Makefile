LEX_FILE = src/lexer.l
YACC_FILE = src/parser.y
PERK_MAIN = src/main.perk

BUILD_DIR = build
LEX_C = $(BUILD_DIR)/src/lex.yy.c
YACC_C = $(BUILD_DIR)/src/parser.tab.c
YACC_H = $(BUILD_DIR)/src/parser.tab.h
PERKC_RESULT = $(BUILD_DIR)/lib/hashtable.c $(BUILD_DIR)/src/main.c
BUILT_LIB = $(BUILD_DIR)/lib/oa_hash.c

OUTPUT = program

# Compiler and flags
CC = gcc
CFLAGS = -Wall -g
PERKC = perkc
PERKFLAGS = -o $(BUILD_DIR)

# Default target
all: $(OUTPUT)

run: $(OUTPUT)
	./$(OUTPUT) test_program.pw

# Generate the parser and lexer files
$(YACC_C) $(YACC_H): $(YACC_FILE)
	mkdir -p $(BUILD_DIR)/src
	mkdir -p $(BUILD_DIR)/lib
	bison -Wcounterexamples -o $(YACC_C) -d $(YACC_FILE)

$(LEX_C): $(LEX_FILE)
	mkdir -p $(BUILD_DIR)/src
	mkdir -p $(BUILD_DIR)/lib
	flex -o $(LEX_C) $(LEX_FILE)

# Compile perk source to C
$(PERKC_RESULT): $(PERK_FILES)
	$(PERKC) $(PERKFLAGS) $(PERK_MAIN)

# Compile the program
$(OUTPUT): $(LEX_C) $(YACC_C) $(PERKC_RESULT) $(BUILT_LIB)
# 	gcc _build/src/main.c _build/src/lexer.c _build/src/parser.tab.c _build/lib/hashtable.c _build/lib/oa_hash.c
	$(CC) $(CFLAGS) -o $(OUTPUT) $(LEX_C) $(YACC_C) $(PERKC_RESULT) $(BUILT_LIB)

# Clean up generated files
clean:
	rm -r -f $(BUILD_DIR)