#ifndef __ASSEMBLER_H__
#define __ASSEMBLER_H__

#include <ctype.h>
#include <stddef.h>
#include "pre_assembler.h"
#include "../lexer/lexer.h"
#include "../vector/vector.h"
#include "../trie/trie.h"
#include "helpCode.h"
#include "../output_unit/output_unit.h"
#include "common.h"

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
void assembler(int file_count, char** file_names);

#endif
