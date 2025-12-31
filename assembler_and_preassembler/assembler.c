#include "assembler.h"

#define MAX_LINE_LEN 81
#define BASE_ADDR 100

/**
 * @brief I didn't do two passes through the code, instead I did only one pass through the code and translated all
 * the symbols that I already passed through and all the labels that I didn't pass through and are used, I marked this them,
 * and then in obj->code_section where all the binary code of the code sections is stored I put the missing inforamtion
 * about the missing labels and after that I have all the code section binary code.
 */
struct missing_label {
    char name[MAX_LABEL_LEN + 1];
    int call_line;
    unsigned int* binary_word;
    unsigned int call_address;
};

void* ctor_memory_word(const void* copy) {
    unsigned int* mem = (unsigned int*)calloc(1, sizeof(unsigned int));
    if (mem == NULL) {
        printf("malloc didn't work!");
        exit(1);
    }
    return memcpy(mem, copy, sizeof(unsigned int));
}
void dtor_memory_word(void* item) {
    free(item);
}

void* ctor_label(const void* copy) {
    struct symbol* mem = (struct symbol*)malloc(sizeof(struct symbol));
    if (mem == NULL) {
        perror("malloc didn't work!");
        exit(1);
    }
    return memcpy(mem, copy, sizeof(struct symbol));
}
void dtor_label(void* item) {
    free(item);
}

void* ctor_extern_call(const void* copy) {
    struct extern_call* mem = malloc(sizeof(struct extern_call));
    if (mem == NULL) {
        printf("malloc didn't work!");
        exit(1);
    }
    return memcpy(mem, copy, sizeof(struct extern_call));
}
void dtor_extern_call(void* item) {
    struct extern_call* ex = item;
    vector_destroy(&ex->call_addresses);
    free(ex);
}

void* ctor_missing_label(const void* copy) {
    struct missing_label* mem = malloc(sizeof(struct missing_label));
    if (mem == NULL) {
        printf("malloc didn't work!");
        exit(1);
    }
    return memcpy(mem, copy, sizeof(struct missing_label));
}
void dtor_missing_label(void* item) {
    free(item);
}

/**
 * @brief this function is called when there is a call to an extern label. this function adds the extern label name and where it's 
 * called to the extern_calls vector. the purpose of this function is that in the output_unit the function output could generate the 
 * .ext file.
 * 
 * @param extern_calls the vector to fill.
 * @param extern_name the name of the extern.
 * @param call_addr the address where the extern is called.
 */
void mmn14_assembler_add_extern(Vector extern_calls, const char* extern_name, const unsigned int call_addr) {
    void* const* begin_ex;
    void* const* end_ex;
    struct extern_call new_extern = {0};
    VECTOR_FOR_EACH(begin_ex, end_ex, extern_calls) {
        if (*begin_ex) {
            if (strcmp(extern_name, ((const struct extern_call *)(*begin_ex))->extern_name) == 0) {
                insertvector(((const struct extern_call *)(*begin_ex))->call_addresses, &call_addr);
                return;
            }
        }
    }
    strcpy(new_extern.extern_name, extern_name);
    new_extern.call_addresses = new_vector(ctor_memory_word, dtor_memory_word);
    insertvector(new_extern.call_addresses, &call_addr);
    insertvector(extern_calls, &new_extern);
}

 


/**
 * @brief this is the function that translates each line to binary code with the help of the abstract syntax tree or ast data structure.
 * 
 * @param amfile the am file from where to read the lines of assembly code to translate.
 * @param obj the object_file struct which the function fills out. which then is used in the output_unit.
 * @param amfilename the am file name.
 * @return the function returns a bool value (true or false), if the function returned true is means the function found an error
 * in the assembly code, and if the function returns false it means that the function didn't encounter any errors in the assembly code.
 */
bool assembler_compiler(FILE* amfile, struct object_file* obj, const char* amfilename) {
    char line_buffer[MAX_LINE_LEN] = {0};
    ast ast;
    struct symbol local_sym = {0};
    struct symbol* find_sym;
    struct missing_label m_symbol;
    Vector missing_symbol_table = new_vector(ctor_missing_label, dtor_missing_label);

    void* const * begin; 
    void* const * end;

    char* data_str;
    unsigned int extern_call_addr = 0;
    unsigned int line_counter = 1;
    unsigned int binary_word = 0;
    int i;
    unsigned int* just_inserted_m_word;
    bool isError = false;


    while (fgets(line_buffer, MAX_LINE_LEN, amfile) != NULL)
    {
        ast = get_ast(line_buffer);
        if (ast.syntax_error[0] != '\0') {
            assembler_error(amfilename, line_counter, "%s", ast.syntax_error);
            isError = true;
            line_counter++;
            continue;
        }

        if (ast.label_name[0] != '\0') {
            strcpy(local_sym.name, ast.label_name);
            find_sym = getcontent(obj->symbol_trie, ast.label_name);
            if (ast.options == instruction) {
                if (find_sym) {
                    if (find_sym->sym_type != sym_entry) {
                        /* ERROR REDEF */
                        assembler_error(amfilename, line_counter, "label '%s' was already defined as '%s' in line '%d'.", find_sym->name, symbol_type_strings[find_sym->sym_type], find_sym->declared_line);
                        isError = true;
                    } else {
                        find_sym->sym_type = sym_entry_code;
                        find_sym->address = (unsigned int)vector_get_node_count(obj->code_section) + BASE_ADDR;
                    }
                } else {
                    local_sym.sym_type = sym_code;
                    local_sym.address = (unsigned int)vector_get_node_count(obj->code_section) + BASE_ADDR;
                    local_sym.declared_line = line_counter;
                    trieinsert(&obj->symbol_trie, local_sym.name, insertvector(obj->symbol_table, &local_sym));
                }
            } else {
                if (ast.directive_or_instrction.directive.directive_options <= directive_entry) {
                    /* WARNING neglecting label of extern and entry, it has no meaning. */
                    assembler_warn(amfilename, line_counter, "neglecting label '%s', because it is '%s'.", ast.label_name, symbol_type_strings[ast.directive_or_instrction.directive.directive_options]);
                } else {
                    if (find_sym) {
                        if (ast.directive_or_instrction.directive.directive_options >= directive_string) {
                            if (find_sym->sym_type != sym_entry) {
                                /* ERROR REDEF */
                                assembler_error(amfilename, line_counter, "label '%s' was already defined as '%s' in line '%d'.", find_sym->name, symbol_type_strings[find_sym->sym_type]);
                                isError = true;
                            } else {
                                find_sym->sym_type = sym_entry_data;
                                find_sym->address = vector_get_node_count(obj->data_section);
                                find_sym->declared_line = line_counter;
                            }
                        }
                    } else {
                        if (ast.directive_or_instrction.directive.directive_options >= directive_string) {
                            local_sym.sym_type = sym_data;
                            local_sym.address = (unsigned int)vector_get_node_count(obj->data_section);
                            local_sym.declared_line = line_counter;
                            trieinsert(&obj->symbol_trie, local_sym.name, insertvector(obj->symbol_table, &local_sym));
                        }
                    }
                }
            }
        }
        switch (ast.options)
        {
            case instruction:
                binary_word = ast.directive_or_instrction.instruction.instruction_operands_options[1] << 2; /* the destination bits */
                binary_word |= ast.directive_or_instrction.instruction.instruction_operands_options[0] << 9; /* the source bits */
                binary_word |= ast.directive_or_instrction.instruction.instruction_options << 5; /* the instruction bits */
                insertvector(obj->code_section, &binary_word);
                if (ast.directive_or_instrction.instruction.instruction_options >= mov &&
                    ast.directive_or_instrction.instruction.instruction_options <= jsr) {
                    if (ast.directive_or_instrction.instruction.instruction_operands_options[1] == register_option &&
                        ast.directive_or_instrction.instruction.instruction_operands_options[0] == register_option) {
                        binary_word = ast.directive_or_instrction.instruction.instruction_operands[1].register_number << 2;
                        binary_word |= ast.directive_or_instrction.instruction.instruction_operands[0].register_number << 7;
                        insertvector(obj->code_section, &binary_word);
                    } else {
                        for (i = 0; i < 2; i++) {
                            switch (ast.directive_or_instrction.instruction.instruction_operands_options[i]) {
                                case number:
                                    binary_word = ast.directive_or_instrction.instruction.instruction_operands[i].number << 2; 
                                    insertvector(obj->code_section, &binary_word);
                                break;

                                case label:
                                    find_sym = getcontent(obj->symbol_trie, ast.directive_or_instrction.instruction.instruction_operands[i].label);
                                    if (find_sym && find_sym->sym_type != sym_entry) {
                                        binary_word = find_sym->address << 2;
                                        if (find_sym->sym_type == sym_extern) {
                                            binary_word |= 1;
                                            extern_call_addr = vector_get_node_count(obj->code_section) + BASE_ADDR;
                                            mmn14_assembler_add_extern(obj->extern_calls, find_sym->name, extern_call_addr);
                                        } else {
                                            binary_word |= 2;
                                        }
                                    }
                                    just_inserted_m_word = insertvector(obj->code_section, &binary_word);
                                    if (!find_sym || (find_sym && find_sym->sym_type == sym_entry)) {
                                        /* this symbol wasnt found, but we might find it later. save name and ic for completion */
                                        strcpy(m_symbol.name, ast.directive_or_instrction.instruction.instruction_operands[i].label);
                                        m_symbol.binary_word = just_inserted_m_word;
                                        m_symbol.call_line = line_counter;
                                        m_symbol.call_address = extern_call_addr = vector_get_node_count(obj->code_section) + BASE_ADDR - 1;
                                        insertvector(missing_symbol_table, &m_symbol);
                                    }
                                break;

                                case register_option:
                                    binary_word = ast.directive_or_instrction.instruction.instruction_operands[i].register_number << (7 - (i * 5));
                                    insertvector(obj->code_section, &binary_word);
                                break;

                                case none:
                                break;
                            }
                        }
                    }
                } else {} /* else if rts or stop - do nothing because only one machine word, and its already entered. */
            break;
            case directive:
                if (ast.directive_or_instrction.directive.directive_options <= directive_data 
                    && ast.directive_or_instrction.directive.directive_options >= directive_string 
                    && ast.label_name[0] == '\0') {
                        assembler_warn(amfilename, line_counter, "neglecting %s directive, it has no label.", ast.directive_or_instrction.directive.directive_options == directive_data ? ".data" : ".string");
                        break;
                }
                switch (ast.directive_or_instrction.directive.directive_options)
                {
                    case directive_string:
                        for (i = 0, data_str = ast.directive_or_instrction.directive.directive_operands.string; *data_str; data_str++) {
                            binary_word = *data_str;
                            insertvector(obj->data_section, &binary_word);
                        }
                        binary_word = 0;
                        insertvector(obj->data_section, &binary_word);
                    break;

                    case directive_data:
                        for (i = 0; i < ast.directive_or_instrction.directive.directive_operands.data.data_counter; i++) {
                            insertvector(obj->data_section, &ast.directive_or_instrction.directive.directive_operands.data.data[i]);
                        }
                    break;

                    case directive_extern: case directive_entry:
                        find_sym = getcontent(obj->symbol_trie, ast.directive_or_instrction.directive.directive_operands.label_name);
                        if (find_sym) {
                            if (ast.directive_or_instrction.directive.directive_options == directive_entry) {
                                if (find_sym->sym_type == sym_entry || find_sym->sym_type >= sym_entry_code) {
                                    /* REDEF WARNING*/
                                    assembler_warn(amfilename, line_counter, "label '%s' was already defined as '%s' in line '%d'.", find_sym->name, symbol_type_strings[find_sym->sym_type], find_sym->declared_line);
                                } else if (find_sym->sym_type == sym_extern) {
                                    /* ERROR- declared as extern and now declared as entry. */
                                    assembler_error(amfilename, line_counter, "label '%s' was already defined as '%s' in line '%d'.", find_sym->name, symbol_type_strings[find_sym->sym_type], find_sym->declared_line);
                                    isError = true;
                                } else {
                                    find_sym->sym_type = find_sym->sym_type == sym_code ? sym_entry_code : sym_entry_data;
                                }
                            } else { 
                                if (find_sym->sym_type == sym_extern) {
                                    /* REDEF WARNING */
                                    assembler_warn(amfilename, line_counter, "label '%s' was already defined as '%s' in line '%d'.", find_sym->name, symbol_type_strings[find_sym->sym_type], find_sym->declared_line);
                                } else {
                                    /* ERROR- was decalred as X and now being declared as extern. */
                                    assembler_error(amfilename, line_counter, "label '%s' was already defined as '%s' in line '%d'.", find_sym->name, symbol_type_strings[find_sym->sym_type], find_sym->declared_line);
                                    isError = true;
                                }
                            }
                        } else {
                            strcpy(local_sym.name, ast.directive_or_instrction.directive.directive_operands.label_name);
                            local_sym.sym_type = ast.directive_or_instrction.directive.directive_options;
                            local_sym.declared_line = line_counter;
                            local_sym.address = 0;
                            local_sym.declared_line = line_counter;
                            trieinsert(&obj->symbol_trie, local_sym.name, insertvector(obj->symbol_table, &local_sym));
                        }
                    break;
                }
        }
        line_counter++;
    }
    VECTOR_FOR_EACH(begin, end, obj->symbol_table) {
        if (*begin) {
            if (((struct symbol*)(*begin))->sym_type == sym_entry) {
                /* ERROR- X was declared at line Y but was never defined in amfile. */
                assembler_error(amfilename, line_counter, "label '%s', was delcared as '%s' in line '%d', but was never defined in this file.", ((struct symbol*)(*begin))->name, symbol_type_strings[((struct symbol*)(*begin))->sym_type], ((struct symbol*)(*begin))->declared_line);
                isError = true;
            } else if (((struct symbol*)(*begin))->sym_type >= sym_entry_code) {
                obj->number_of_entries++;
            }   
            if (((struct symbol*)(*begin))->sym_type == sym_entry_data || ((struct symbol*)(*begin))->sym_type == sym_data) {
                ((struct symbol*)(*begin))->address += vector_get_node_count(obj->code_section) + BASE_ADDR; /* DC + IC + BASE ADDR */
            }
        }
    }
    VECTOR_FOR_EACH(begin, end, missing_symbol_table) {
        if (*begin) {
            find_sym = getcontent(obj->symbol_trie, ((struct missing_label*)(*begin))->name);
            if (find_sym && find_sym->sym_type != sym_entry) {
                *((struct missing_label*)(*begin))->binary_word = find_sym->address << 2;
                if (find_sym->sym_type == sym_extern) {
                    *((struct missing_label*)(*begin))->binary_word |= 1;
                    mmn14_assembler_add_extern(obj->extern_calls, find_sym->name, ((struct missing_label*)(*begin))->call_address);
                } else {
                    *((struct missing_label*)(*begin))->binary_word |= 2;
                }
            } else {
                /* ERROR- missing symbol, calling label at line X and it was not found in the symbol table.*/
                assembler_error(amfilename, line_counter, "missing label '%s' was refered in line '%d', but was never defined in this file.", ((struct missing_label*)(*begin))->name, ((struct missing_label*)(*begin))->call_line);
                isError = true;
            }
        }
    }
    vector_destroy(&missing_symbol_table);
    return isError;
}
/**
 * @brief this function create the object_file struct using the vector data structure function new_vector 
 * which uses dedicated constructor and distructor functions for each vector, and initializes the symbol_trie to NULL.
 * 
 * @return the function returns the newly created object_file struct. 
 */
struct object_file create_new_obj() {
    struct object_file ret = {0};
    ret.code_section = new_vector(ctor_memory_word, dtor_memory_word);
    ret.data_section = new_vector(ctor_memory_word, dtor_memory_word);
    ret.symbol_table = new_vector(ctor_label, dtor_label);
    ret.extern_calls = new_vector(ctor_extern_call, dtor_extern_call);
    ret.symbol_trie = NULL; 
    return ret;
}
/**
 * @brief this function destroys the object_file struct, meaning it frees all the dinamically allocated 
 * for the vectors and the trie using dedicated function from the trie and vector data structures.
 * 
 * @param obj the object_file struct to destroy.
 */
void destroy_obj(struct object_file* obj) {
    vector_destroy(&obj->code_section);
    vector_destroy(&obj->data_section);
    vector_destroy(&obj->symbol_table);
    vector_destroy(&obj->extern_calls);
    triedestroy(&obj->symbol_trie);
}


/**
 * @brief this is the main function that represents the assembler, the function gets the file count
 * and the file names from the main function. first the function calls the pre_assembler function
 * to create the .am file. then function calls the assembler_compiler function to 
 * fill in the object_file struct. then the function calls the the function output
 * which gets the object_file struct, this function translates the biunary code to base64,
 * and prints it to the .ob file, and creates the files .ent and .ext if needed.
 * 
 * @param file_count the number of files got as an input from the user.
 * @param file_names the file names got as an input from the user.
 */
void assembler(int file_count, char** file_names) {
    int i;
    const char* amfilename;
    FILE* amfile;
    struct object_file current_obj;
    const char* out_dir;

    for (i = 0; i < file_count; i++) {
        if (file_names[i] == NULL) {
            continue;
        }
        if (strcmp(file_names[i], "-o") == 0) {
            out_dir = file_names[i + 1];
            file_names[i] = NULL;
            file_names[i + 1] = NULL;
        }
    }
    
    for(i = 0; i < file_count; i++) {
        if (file_names[i] == NULL) {
            continue;
        }
        amfilename = preassembler(file_names[i], out_dir);

        if (amfilename) {
            amfile = fopen(amfilename, "r");
            if (amfile) {
                current_obj = create_new_obj();
                if (assembler_compiler(amfile, &current_obj, amfilename) == false) {
                    output(file_names[i], &current_obj, out_dir);
                }
                fclose(amfile);
                destroy_obj(&current_obj);
            }
            free((void*)amfilename);
        }
    }
}   

