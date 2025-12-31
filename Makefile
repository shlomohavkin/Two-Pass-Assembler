CC                = gcc
CFLAGS            = -Wall -ansi -pedantic
ifdef DEBUG
CFLAGS            += -g
endif
PROG_NAME         = assembler

TEST_DIR          = tests

TEST_DIR_IN       = $(TEST_DIR)/tests_input
TEST_DIR_IN_ERR   = $(TEST_DIR_IN)/with_errors
TEST_DIR_IN_WARN  = $(TEST_DIR_IN)/with_warnings
TEST_DIR_IN_GOOD  = $(TEST_DIR_IN)/without_errors_or_warnings
TEST_DIR_IN_MIX   = $(TEST_DIR_IN)/with_errors_and_warnings

TEST_DIR_OUT      = $(TEST_DIR)/tests_output
TEST_DIR_OUT_ERR  = $(TEST_DIR_OUT)/with_errors
TEST_DIR_OUT_WARN = $(TEST_DIR_OUT)/with_warnings
TEST_DIR_OUT_GOOD = $(TEST_DIR_OUT)/without_errors_or_warnings

BUIDL_DIR 		  = build
OBJ_DIR 		  = $(BUIDL_DIR)/obj
BIN_DIR 	      = $(BUIDL_DIR)/bin
OBJECTS           = assembler.o lexer.o trie.o vector.o common.o pre_assembler.o output_unit.o helpCode.o main.o

GOOD_TESTS := $(basename $(shell find $(TEST_DIR_IN_GOOD) -name '*.as')) 
WARN_TESTS := $(basename $(shell find $(TEST_DIR_IN_WARN) -name '*.as')) 
ERROR_TESTS := $(basename $(shell find $(TEST_DIR_IN_ERR) -name '*.as')) 


.PHONY: clean build_env

$(PROG_NAME): build_env $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJ_DIR)/*.o -o $(BIN_DIR)/$@

clean:
	rm -rf $(BUIDL_DIR)
	rm -f $(TEST_DIR_OUT_ERR)/* $(TEST_DIR_OUT_WARN)/* $(TEST_DIR_OUT_GOOD)/* $(TEST_DIR_OUT)/*.am $(TEST_DIR_OUT)/*.ent $(TEST_DIR_OUT)/*.ext $(TEST_DIR_OUT)/*.ob

run_tests: $(PROG_NAME)
	$(BIN_DIR)/$(PROG_NAME) $(GOOD_TESTS) -o $(TEST_DIR_OUT_GOOD)/
	$(BIN_DIR)/$(PROG_NAME) $(WARN_TESTS) -o $(TEST_DIR_OUT_WARN)/
	$(BIN_DIR)/$(PROG_NAME) $(ERROR_TESTS) -o $(TEST_DIR_OUT_ERR)/


build_env:
	mkdir -p $(BUIDL_DIR)
	mkdir -p $(OBJ_DIR)
	mkdir -p $(BIN_DIR)

assembler.o: assembler_and_preassembler/assembler.c \
 assembler_and_preassembler/assembler.h \
 assembler_and_preassembler/pre_assembler.h \
 assembler_and_preassembler/../trie/trie.h \
 assembler_and_preassembler/../trie/../assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/../lexer/lexer.h \
 assembler_and_preassembler/../lexer/../assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/../lexer/../trie/trie.h \
 assembler_and_preassembler/../vector/vector.h \
 assembler_and_preassembler/../output_unit/output_unit.h \
 assembler_and_preassembler/../output_unit/../assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/../output_unit/../assembler_and_preassembler/common.h \
 assembler_and_preassembler/../output_unit/../assembler_and_preassembler/../vector/vector.h \
 assembler_and_preassembler/../output_unit/../assembler_and_preassembler/../trie/trie.h \
 assembler_and_preassembler/common.h

common.o: assembler_and_preassembler/common.c \
 assembler_and_preassembler/common.h \
 assembler_and_preassembler/../vector/vector.h \
 assembler_and_preassembler/../trie/trie.h \
 assembler_and_preassembler/../trie/../assembler_and_preassembler/helpCode.h

helpCode.o: assembler_and_preassembler/helpCode.c \
 assembler_and_preassembler/helpCode.h

main.o: assembler_and_preassembler/main.c \
 assembler_and_preassembler/assembler.h \
 assembler_and_preassembler/pre_assembler.h \
 assembler_and_preassembler/../trie/trie.h \
 assembler_and_preassembler/../trie/../assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/../lexer/lexer.h \
 assembler_and_preassembler/../lexer/../assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/../lexer/../trie/trie.h \
 assembler_and_preassembler/../vector/vector.h \
 assembler_and_preassembler/../output_unit/output_unit.h \
 assembler_and_preassembler/../output_unit/../assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/../output_unit/../assembler_and_preassembler/common.h \
 assembler_and_preassembler/../output_unit/../assembler_and_preassembler/../vector/vector.h \
 assembler_and_preassembler/../output_unit/../assembler_and_preassembler/../trie/trie.h \
 assembler_and_preassembler/common.h

pre_assembler.o: assembler_and_preassembler/pre_assembler.c \
 assembler_and_preassembler/pre_assembler.h \
 assembler_and_preassembler/../trie/trie.h \
 assembler_and_preassembler/../trie/../assembler_and_preassembler/helpCode.h \
 assembler_and_preassembler/helpCode.h

lexer.o: lexer/lexer.c lexer/lexer.h \
 lexer/../assembler_and_preassembler/helpCode.h lexer/../trie/trie.h \
 lexer/../trie/../assembler_and_preassembler/helpCode.h

output_unit.o: output_unit/output_unit.c output_unit/output_unit.h \
 output_unit/../assembler_and_preassembler/helpCode.h \
 output_unit/../assembler_and_preassembler/common.h \
 output_unit/../assembler_and_preassembler/../vector/vector.h \
 output_unit/../assembler_and_preassembler/../trie/trie.h \
 output_unit/../assembler_and_preassembler/../trie/../assembler_and_preassembler/helpCode.h

trie.o: trie/trie.c trie/trie.h \
 trie/../assembler_and_preassembler/helpCode.h

vector.o: vector/vector.c vector/vector.h


%.o :
	$(CC) $(CFLAGS) -c $< -o $(OBJ_DIR)/$@

