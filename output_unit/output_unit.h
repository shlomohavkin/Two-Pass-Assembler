#ifndef __OUTPUT_UNIT_H__
#define __OUTPUT_UNIT_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include "../assembler_and_preassembler/helpCode.h"
#include "../assembler_and_preassembler/common.h"


/**
 * @brief the main function in the output_unit that creates all the file names for the output files 
 * and calls the function in the output_unit to create the .ob file, the .ent file and the .ext file.
 * 
 * @param base_name the basic name without any extension of the input file.
 * @param obj the object_file struct which has all the binary representation of the code section and 
 * the data section, the symbol table, the extrern calls and the symbol_trie.
 * @param out_dir this is the folder to where the output files should go if specified. 
 */
void output(char* base_name, const struct object_file* obj, const char* out_dir);




#endif