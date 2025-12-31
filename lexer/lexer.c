#include "lexer.h"

#define SPACE_CHARS " \t\n\f\r\v"
#define SKIP_SPACE(s) while (*s && isspace(*s)) s++;
#define SKIP_SPACE_R(s, base) while (*s && isspace(*s) && base != s) s++;
#define MAX_REG 7
#define MIN_REG 0
#define MAX_NUM 511
#define MIN_NUM -512


static bool is_trie_inited = false;
TrieNode* instruction_trie = NULL;
TrieNode* directive_trie = NULL;

/**
 * @brief this struct describes which operands each instruction can get when it's called in the assembly code.
 */
static struct instruction_allowed_operands {
    const char* instruction_name;
    int key;
    const char* src_operand_options; /* number = 1, label = 3, register = 5 */
    const char* dest_operand_options; /* number = 1, label = 3, register = 5 */
}instruction_allowed_operands[16] = {
    {"mov", mov, "135", "35"},
    {"cmp", cmp, "135", "135"},
    {"add", add, "135", "35"},
    {"sub", sub, "135", "35"},
    {"lea", lea, "3", "35"},

    {"not", not, NULL, "35"},
    {"clr", clr, NULL, "35"},
    {"inc", inc, NULL, "35"},
    {"dec", dec, NULL, "35"},
    {"jmp", jmp, NULL, "35"},
    {"bne", bne, NULL, "35"},
    {"red", red, NULL, "35"},
    {"prn", prn, NULL, "135"},
    {"jsr", jsr, NULL, "35"},

    {"rts", rts, NULL, NULL},
    {"stop", stop, NULL, NULL}
};

/**
 * @brief this struct describes which operands each directive can get when it's called in the assembly code.
 */
static struct directive_allowed_operands {
    const char* directive_name;
    int key;
} directive_allowed_operands[4]  = {
    {"data", directive_data},
    {"string", directive_string},
    {"extern", directive_extern},
    {"entry", directive_entry}
};

/**
 * @brief for my program to be efficient i chose to use a trie, so the search of a string in the trie will be as efficient as possible.
 * this trie represents the data structures listed above called "instruction_allowed_operands" and "directive_allowed_operands", 
 * in the trie we store all the instruction names and which operands they can get, and the directive names and which operands they can get.
 */
void trie_init() {
    int i;
    for (i = 0; i < 16; i++) {
        trieinsert(&instruction_trie, instruction_allowed_operands[i].instruction_name, &instruction_allowed_operands[i]);
    }
    for (i = 0; i < 4; i++) {
        trieinsert(&directive_trie, directive_allowed_operands[i].directive_name, &directive_allowed_operands[i]);
    }
    is_trie_inited = true;
}

/**
 * @brief this enum what states the label can be, if the state of the label is not "label_ok" it means there is an error with the label
 * and the states describe the why the label is invalid.
 */
enum is_valid_label {
    label_ok,
    starts_without_alpha,
    contains_none_alpha_numeric,
    label_is_too_long
};

/**
 * @brief this function checks if the label string is valid. 
 * 
 * @param label the label to check.
 * @return the function returns an enum called is_valid_label, in the enum there a few states, the state "lebal_ok" means the label is valid.
 * the state "label_is_too_long" means that the label is longer than the max label length which is 31 characters. the state "contains_none_alpha_numeric"
 * means that the label contains a non alphabetic or numeric character which is dissallowed. and the state "starts_without_alpha" means that the label
 * that the first character in the label string is not alphabetic with is dissallowed.
 */
enum is_valid_label is_valid_label(const char* label) {
    int char_count = 0;
    if (!isalpha(*label)) {
        return starts_without_alpha;
    }
    label++;
    while (*label && isalnum(*label))
    {
        char_count++;
        label++;
    }
    if (*label != '\0') {
        return contains_none_alpha_numeric;
    }
    if (char_count > MAX_LABEL_LEN) {
        return label_is_too_long;
    }
    return label_ok;
}

/**
 * @brief the function gets a string that should represent a number, this function checks if the number in the string is ok,
 * else the function returns a number that represents the error that was in the number.
 * 
 * @param num_str from to start cheking the string.
 * @param endptr where to stop cheking the number.
 * @param num the number.
 * @param min the minimum the number that is passed can be.
 * @param max the maximum the number that is passed can be.
 * @return the functions returns a number that represents if there was an error with the number or there wasn't.
 */
int parse_number(const char* num_str, char** endptr, long* num, long min, long max) {
    char* my_end;
    errno = 0;

    *num = strtol(num_str, &my_end, 10);
    while (isspace(*my_end)) my_end++;
    if (*my_end != '\0') {
        return -1;
    }
    if (errno == ERANGE) {
        return -2;
    }
    if (*num > max || *num < min) {
        return -3;
    }
    if (endptr) 
        *endptr = my_end;
    return 0;
}


/**
 * @brief it gets the operands string and checks wether it's a register, a number or a label. if it finds errors in the syntax the function
 * it returns N, E if the operand string is empty, and F if the number in the operand is overflowed. the function also fills out the ast operand info.
 * 
 * @param operand_string the string that we need check.
 * @param label when calling the function we give the address of the label name in the ast, so if it's a label the function automatically changes 
 * the label name in the ast to the label name in the operand.
 * @param number when calling the function we give the address of the number in the ast, so if it's a number the function automatically changes 
 * the number in the ast to the number in the operand.
 * @param register_number when calling the function we give the address of the register_number in the ast, so if it's a register the function automatically changes 
 * the number of the register in the ast to the number in the operand.
 * @return char returns 1, 3 or 5, N if unknown, E if empty, or F for number overflow.
 */
char parse_operand(char* operand_string, char** label, int* number, int* register_number) {
    char* temp;
    char* temp1;
    long num;
    int ret;

    if (operand_string == NULL) {
        return 'E';
    }
    SKIP_SPACE(operand_string);
    if (*operand_string == '\0') {
        return 'E';
    }
    if (*operand_string == '@') { /* if the operand starts with the char '@' then the operand is a register.*/
        if (*(operand_string + 1) == 'r') {
            if (*(operand_string + 2) == '+' || *(operand_string + 2) == '-') {
                return 'N';
            }

            if (parse_number(operand_string + 2, NULL, &num, MIN_REG, MAX_REG) != 0) {
                return 'N';
            }

            if (register_number) {
                *register_number = (int)num;
            }

            return '5';
        }
        return 'N';
    }
    if (isalpha(*operand_string)) { /* if the first char of the operand is a letter then the operand is a label. */
        temp1 = temp = strpbrk(operand_string, SPACE_CHARS);
        if (temp) {
            *temp = '\0';
            temp++;
            SKIP_SPACE(temp);
            if (*temp != '\0') {
                *temp1 = ' ';  
                return 'N';
            }
        }
        if (is_valid_label(operand_string) != label_ok) {
            return 'N';
        }
        if (label) {
            (*label) = operand_string;
        }

        return '3';
    }

    if ((ret = parse_number(operand_string, NULL, &num, MIN_NUM, MAX_NUM)) < -2) { 
        return 'F';
    } else if (ret == 0) {
        if (number) {
            (*number) = num;
        }
        return '1';
    }

    return 'N';
}

/**
 * @brief this function handles the filling of the ast with the correct information about the current line.
 * if the function encounters an error in the current line, then the function fills the ast->syntax_error field so
 * in the assembler we can throw an error.
 * 
 * @param ast the function gets the ast, so the function get fill the ast.
 * @param operands_string the current line to check.
 * @param instruction_allowed_operands_table the struct which describes the allowed operands for each instruction.
 */
void parse_instruction_operands(ast* ast ,char* operands_string, struct instruction_allowed_operands* instruction_allowed_operands_table) {
    char operand_option;
    char* aux;
    char* seperator = NULL;

    if (operands_string) {
        seperator = strchr(operands_string, ',');
    } else {
        if (instruction_allowed_operands_table->dest_operand_options != NULL) {
            sprintf(ast->syntax_error, "instruction '%s', expects one operand.", instruction_allowed_operands_table->instruction_name);
            return;
        } else {
            return;
        }
    }

    if (seperator) {
        aux = strchr(seperator+1, ',');
        if (aux) {
            strcpy(ast->syntax_error, "found two or more ',' tokens.");
            return;
        }
        if (instruction_allowed_operands_table->src_operand_options == NULL) {
            sprintf(ast->syntax_error, "instruction '%s', expects only one operand but got two.", instruction_allowed_operands_table->instruction_name);
            return;
        }

        *seperator = '\0';
        /* here starts the logic for each operand, source and destination. */
        operand_option = parse_operand(operands_string, &ast->directive_or_instrction.instruction.instruction_operands[0].label, 
                                                                  &ast->directive_or_instrction.instruction.instruction_operands[0].number, 
                                                                  &ast->directive_or_instrction.instruction.instruction_operands[0].register_number);
        
        if (operand_option == 'N') {
            sprintf(ast->syntax_error, "unknown operand '%s' for source operand.", operands_string);
            return;  
        }
        if (operand_option == 'F') {
            sprintf(ast->syntax_error, "overflowed number: '%s' for source operand.", operands_string); 
            return;
        }
        if (operand_option == 'E') {
            sprintf(ast->syntax_error, "got no operand text for source operand."); 
            return;
        }
        if (strchr(instruction_allowed_operands_table->src_operand_options, operand_option) == NULL) {
            sprintf(ast->syntax_error, "instruction '%s', source operand '%s' is not supported.", instruction_allowed_operands_table->instruction_name, operands_string);
            return;
        }

        ast->directive_or_instrction.instruction.instruction_operands_options[0] = operand_option == '1' ? number : operand_option == '5' ? register_option : label;
        operands_string = seperator + 1;
        operand_option = parse_operand(operands_string, &ast->directive_or_instrction.instruction.instruction_operands[1].label, 
                                                                  &ast->directive_or_instrction.instruction.instruction_operands[1].number, 
                                                                  &ast->directive_or_instrction.instruction.instruction_operands[1].register_number);
        if (operand_option == 'N') {
            sprintf(ast->syntax_error, "unknown operand '%s' for destination operand.", operands_string); 
            return;  
        }
        if (operand_option == 'F') {
            sprintf(ast->syntax_error, "overflowed number: '%s' for destination operand.", operands_string); 
            return;
        }
        if (operand_option == 'E') {
            sprintf(ast->syntax_error, "got no operand text for destination operand."); 
            return;
        }
        if (strchr(instruction_allowed_operands_table->dest_operand_options, operand_option) == NULL) {
            sprintf(ast->syntax_error, "instruction '%s', destination operand '%s' is not supported.", instruction_allowed_operands_table->instruction_name, operands_string);
            return;
        } 

        ast->directive_or_instrction.instruction.instruction_operands_options[1] = operand_option == '1' ? number : operand_option == '5' ? register_option : label;
    } else {
        if (instruction_allowed_operands_table->src_operand_options != NULL) {
            sprintf(ast->syntax_error, "instruction '%s' expects a separator token ','.", instruction_allowed_operands_table->instruction_name);
            return;
        }

        operand_option = parse_operand(operands_string, &ast->directive_or_instrction.instruction.instruction_operands[1].label, 
                                                                  &ast->directive_or_instrction.instruction.instruction_operands[1].number, 
                                                                  &ast->directive_or_instrction.instruction.instruction_operands[1].register_number); 
        if (operand_option != 'E' && instruction_allowed_operands_table->dest_operand_options == NULL) {
            sprintf(ast->syntax_error, "instruction '%s' expects no operands.", instruction_allowed_operands_table->instruction_name);
            return;
        }
        if (operand_option == 'E') {
            sprintf(ast->syntax_error, "instruction '%s' expects one operand.", instruction_allowed_operands_table->instruction_name);
            return;
        }
        if (operand_option == 'F') {
            sprintf(ast->syntax_error, "overflowed number: '%s' for destination operand.", operands_string); 
            return;
        }
        if (operand_option == 'N') {
            sprintf(ast->syntax_error, "unknown operand '%s' for source operand.", operands_string);
            return;  
        }
        if (strchr(instruction_allowed_operands_table->dest_operand_options, operand_option) == NULL) {
            sprintf(ast->syntax_error, "instruction '%s', destination operand '%s' is not supported.", instruction_allowed_operands_table->instruction_name, operands_string);
            return;
        } 

        ast->directive_or_instrction.instruction.instruction_operands_options[1] = operand_option == '1' ? number : operand_option == '5' ? register_option : label;
    }
}
/**
 * @brief this function handles the filling of the ast with the correct information about the current line.
 * if the function encounters an error in the current line, then the function fills the ast->syntax_error field so
 * in the assembler we can throw an error.
 * 
 * @param ast the function gets the ast, so the function get fill the ast.
 * @param operands_string the current line to check.
 * @param directive_allowed_operands_table the struct which describes the allowed operands for each directive.
 */
void parse_directive_operands(ast* ast, char* operands_string, struct directive_allowed_operands* directive_allowed_operands_table) {
    char* seperator;
    char* sep2;
    int num_count = 0;
    int curr_num;

    if (directive_allowed_operands_table->key <= directive_entry) {
        if (parse_operand(operands_string, &ast->directive_or_instrction.directive.directive_operands.label_name, NULL, NULL) != '3') {
            sprintf(ast->syntax_error, "directive '%s' with invalid operand '%s'.", directive_allowed_operands_table->directive_name, operands_string);
            return;
        }

    } else if (directive_allowed_operands_table->key == directive_string) {
        seperator = strchr(operands_string, '"');
        if (!seperator) {
            sprintf(ast->syntax_error, "directive '%s', has no opening '\"': '%s'.", directive_allowed_operands_table->directive_name, operands_string);
        }
        seperator++;
        sep2 = strrchr(seperator, '"');
        if (!seperator) {
            sprintf(ast->syntax_error, "directive '%s', has no closing '\"': '%s'.", directive_allowed_operands_table->directive_name, operands_string);
        }
        *sep2 = '\0';
        sep2++;
        SKIP_SPACE(sep2);
        if (*sep2 != '\0') {
            sprintf(ast->syntax_error, "directive '%s', has extra text after the string '%s'.", directive_allowed_operands_table->directive_name, sep2);
        }
        ast->directive_or_instrction.directive.directive_operands.string = seperator;
    } else if (directive_allowed_operands_table->key == directive_data) {
        do {
            seperator = strchr(operands_string, ',');
            if (seperator) {
                *seperator = '\0';
            }

            switch (parse_operand(operands_string, NULL, &curr_num, NULL)) {
                case '1':
                    ast->directive_or_instrction.directive.directive_operands.data.data[num_count] = curr_num;
                    num_count++;
                    ast->directive_or_instrction.directive.directive_operands.data.data_counter = num_count;
                break;

                case 'F':
                    sprintf(ast->syntax_error, "directive '%s', overflowed number: '%s'.", directive_allowed_operands_table->directive_name, operands_string);
                    return;
                break;

                case 'E':
                    sprintf(ast->syntax_error, "directive '%s', got empty string, but expected number.", directive_allowed_operands_table->directive_name);
                    return;
                break;

                default:
                    sprintf(ast->syntax_error, "directive '%s', got none number string: '%s'.", directive_allowed_operands_table->directive_name, operands_string);
                    return;
                break;
            }

            if (seperator) {
                operands_string = seperator+1;
            } else {
                break;
            }
        } while (1);
    }
}

/**
 * @brief this function destroys both tries that we used, on for the directive allowed operands and
 * one for the instruction allowed operands.
 */
void deallocate_memory() {
    is_trie_inited = false;
    triedestroy(&directive_trie);
    triedestroy(&instruction_trie);
}
/**
 * @brief the function calls all the functions above and controls every thing in the lexer, and that way fills
 * the ast with the inforamtion that the assembler will need.
 * 
 * @param line the current line for each to fill the ast.
 * @return the function returns an abstract syntax tree also called ast that describes the current assembly line.
 */
ast get_ast(char* line) { 
    ast ast = {0};
    enum is_valid_label lvle;
    struct instruction_allowed_operands* instruction_allowed_operands_table = NULL;
    struct directive_allowed_operands* directive_allowed_operands_table = NULL;
    char* aux, *aux2;

    if (!is_trie_inited) {
        trie_init();
    }

    line[strcspn(line, "\r\n")] = 0;

    SKIP_SPACE(line);
    aux = strchr(line, ':');

    if (aux) {
        aux2 = strchr(aux + 1, ':');

        if (aux2) {
            strcpy(ast.syntax_error, "token ':' appears twice in this line.");
            return ast;
        }

        (*aux) = '\0';

        switch (lvle = is_valid_label(line)) {
            case starts_without_alpha:
                sprintf(ast.syntax_error, "label '%s' starts without alphabetic character.", line);
            break;

            case contains_none_alpha_numeric:   
                sprintf(ast.syntax_error, "label '%s' contains none alphabetic numeric characters.", line);
            break;

            case label_is_too_long:
                sprintf(ast.syntax_error, "label '%s' is longer than max label length: %d", line, MAX_LABEL_LEN);
            break;

            case label_ok:
                strcpy(ast.label_name, line);
            break;
        }

        if (lvle != label_ok) {
            return ast;
        }

        line = aux + 1;
        SKIP_SPACE(line);
    }

    if (*line == '\0' && ast.label_name[0] != '\0') {
        sprintf(ast.syntax_error ,"line contains only label: '%s'", ast.label_name);
        return ast;
    }

    aux = strpbrk(line, SPACE_CHARS);

    if (aux) {
        *aux = '\0';
        aux++;
        SKIP_SPACE(aux);
    }
    
    if (*line == '.') {
        if (!searchtrie(directive_trie, line + 1)) {
            sprintf(ast.syntax_error, "unknown directive: '%s'.", line + 1);
            return ast;
        }

        directive_allowed_operands_table = getcontent(directive_trie, line + 1);
        ast.options = directive;
        ast.directive_or_instrction.directive.directive_options = directive_allowed_operands_table->key;
        parse_directive_operands(&ast, aux, directive_allowed_operands_table);
        return ast;
    }
    
    if (!searchtrie(instruction_trie, line)) {
        sprintf(ast.syntax_error, "unknown keyword: '%s'.", line);
        return ast;
    } else {
        instruction_allowed_operands_table = getcontent(instruction_trie, line);
        ast.options = instruction;
        ast.directive_or_instrction.instruction.instruction_options = instruction_allowed_operands_table->key;
        parse_instruction_operands(&ast, aux, instruction_allowed_operands_table);
    }

    return ast;
}   