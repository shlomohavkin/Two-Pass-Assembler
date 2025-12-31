#ifndef __LEXER_H__
#define __LEXER_H__

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "../assembler_and_preassembler/helpCode.h"
#include "../trie/trie.h"

#define MAX_NUMBER_DATA 80
#define MAX_LABEL_LEN 31

struct ast {
    char syntax_error[200];
    char label_name[MAX_LABEL_LEN + 1];
    enum {
        instruction,
        directive
    }options;
    union {
        struct {
            enum {
                directive_extern,
                directive_entry,
                directive_string,
                directive_data
            }directive_options;
            union {
                char* label_name;
                char* string;
                struct {
                    int data[MAX_NUMBER_DATA];
                    int data_counter;
                }data;
            }directive_operands;
            
        }directive;

        struct {
            enum {
                mov,
                cmp,
                add,
                sub,
                lea,

                not,
                clr,
                inc,
                dec,
                jmp, 
                bne,
                red,
                prn,
                jsr,

                rts,
                stop

            }instruction_options;
            enum {
                none = 0,
                number = 1,
                label = 3,
                register_option = 5
            }instruction_operands_options[2];
            union {
                int number;
                int register_number;
                char* label;
            }instruction_operands[2];
        }instruction;

    }directive_or_instrction;
    
};
typedef struct ast ast;


void deallocate_memory();

ast get_ast(char* line);

#endif