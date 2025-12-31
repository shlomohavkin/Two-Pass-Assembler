#include "output_unit.h"

#define EXT_EXTENSION ".ext"
#define ENT_EXTENTION ".ent"
#define OB_EXTENSION ".ob"
#define BASE64 "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"

/**
 * @brief this function creates a new file with an .ent extension, and goes through the symbol_table 
 * and if it finds a label which is entry_code or entry_data then the function prints it to the .ent file.
 * 
 * @param ent_file_name the name of the .ent file, with the .ent extension.
 * @param symbol_table the symbol table where all the symbols are stored.
 */
void output_ent_file(const char* ent_file_name, Vector symbol_table) {
    FILE* ent_file;
    void* const* begin;
    void* const* end;

    ent_file = fopen(ent_file_name, "w");
    if (ent_file) {
        VECTOR_FOR_EACH(begin, end, symbol_table) {
            if (*begin) {
                if (((struct symbol*)(*begin))->sym_type >= sym_entry_code) {
                    fprintf(ent_file, "%s\t%u\n", ((struct symbol*)(*begin))->name, ((struct symbol*)(*begin))->address);
                }   
            }
        }
        fclose(ent_file);
    }
}

/**
 * @brief this function creates a new file with an .ext extension, and goes through the extern_calls vector 
 * and prints the name of the extern label and then goes through the vector inside the extern_calles vector whihc is called 
 * call_addresses and prints the call addresses of the extern label.
 * 
 * @param ext_file_name the name of the .ext file, with the .ext extension.
 * @param extern_calls the vector which stores in itself the names of every extern and 
 * where each extern is called.
 */
void output_ext_file(const char* ext_file_name, Vector extern_calls) {
    FILE* ext_file;
    void* const* begin_ext;
    void* const* end_ext;
    void* const* begin_addr;
    void* const* end_addr;

    ext_file = fopen(ext_file_name, "w");
    if (ext_file) {
        VECTOR_FOR_EACH(begin_ext, end_ext, extern_calls) {
            if (*begin_ext) {
                VECTOR_FOR_EACH(begin_addr, end_addr, ((const struct extern_call *)(*begin_ext))->call_addresses) {
                    if (*begin_addr) {
                        fprintf(ext_file, "%s\t%u\n", ((const struct extern_call *)(*begin_ext))->extern_name, *((unsigned int*)(*begin_addr)));
                    }
                }
            }
        }
        fclose(ext_file);
    }
}

/**
 * @brief this function gets the .ob file and the vector which has all the binary representation of the code section.
 * the function translates each 6bit word into base64 and prints it to the .ob file.
 * 
 * @param obj_file the .ob filke to print to.
 * @param memory_section a vector that has all the binary representation of the code section.
 */
void output_memory_section(FILE* obj_file, const Vector memory_section) {
    void *const * begin;
    void *const * end;
    const char * const bs64_chars = BASE64;
    unsigned int msb;
    unsigned int lsb;

    VECTOR_FOR_EACH(begin, end, memory_section) {
        if (*begin) {
            msb = (*(unsigned int *)(*begin) >> 6) & 0x3F; 
            lsb = (*(unsigned int *)(*begin) & 0x3F);

            fprintf(obj_file, "%c%c\n", bs64_chars[msb], bs64_chars[lsb]);
        }
    }
}

/**
 * @brief the main function in the output_unit that creates all the file names for the output files 
 * and calls the functions above to create the .ob file, the .ent file and the .ext file.
 * 
 * @param base_name the basic name without any extension of the input file.
 * @param obj the object_file struct which has all the binary representation of the code section and 
 * the data section, the symbol table, the extrern calls and the symbol_trie.
 * @param out_dir this is the folder to where the output files should go if specified. 
 */
void output(char* base_name, const struct object_file* obj, const char* out_dir) {
    size_t str_len;
    char* ext_file_name;
    char* ent_file_name;
    char* ob_file_name;
    char* ent_file_name_copy;
    char* ext_file_name_copy;
    char* ob_file_name_copy;
    char* base_name_copy;
    FILE* ob_file;
    base_name = out_dir != NULL ? basename(base_name) : base_name;
    base_name_copy = malloc(strlen(out_dir) + strlen(base_name) + 1);
    if (base_name_copy == NULL) {
        perror("malloc didn't work in the output_unit.\n");
        exit(1);
    }
    base_name = strcat(strcpy(base_name_copy, out_dir), base_name);
    str_len = strlen(base_name);
    ent_file_name_copy = malloc(str_len + strlen(ENT_EXTENTION) + 1);
    ext_file_name_copy = malloc(str_len + strlen(EXT_EXTENSION) + 1);
    ob_file_name_copy = malloc(str_len + strlen(OB_EXTENSION) + 1);

    if (ent_file_name_copy == NULL || ext_file_name_copy == NULL || ob_file_name_copy == NULL) {
        perror("malloc didn't work in the output_unit.\n");
        exit(1);
    }

    if (obj->number_of_entries >= 1) {
        ent_file_name = strcat(strcpy(ent_file_name_copy, base_name), ENT_EXTENTION);
        output_ent_file(ent_file_name, obj->symbol_table);
        free(ent_file_name_copy);
    }
    if (vector_get_node_count(obj->extern_calls) > 0) {
        ext_file_name = strcat(strcpy(ext_file_name_copy, base_name), EXT_EXTENSION);
        output_ext_file(ext_file_name, obj->extern_calls);
        free(ext_file_name_copy);
    }
    ob_file_name = strcat(strcpy(ob_file_name_copy, base_name), OB_EXTENSION);
    ob_file = fopen(ob_file_name, "w");
    if (ob_file) {   
        output_memory_section(ob_file, obj->code_section);
        output_memory_section(ob_file, obj->data_section);
        fclose(ob_file);
    }

    free(ob_file_name_copy);
    free(base_name);
}