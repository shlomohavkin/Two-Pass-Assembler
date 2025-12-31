#ifndef __PREASSEMBLER_H__
#define __PREASSEMBLER_H__

#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <libgen.h>
#include "../trie/trie.h"
#include "helpCode.h"


/*
 * the function opens a new file with the same name but with the extension: ".am"
 * the function goes through the .as file line by line with fgets, and for every line the function calls the function
 * cleanLine which deletes the unnecessary spaces and if the line is a comment it returns emty string. then the function
 * checks if the line is a macro, if yes, then the macro flag is turned on and the function stores the lines until
 * "endmcro" is found and stores them in the trie data structure. then if the name of the macro is called the function
 * searches the trie and prints to the .am file the macro lines. if the macro flag is off and the line is not the beginning
 * of a new macro the function copies the clean line to the .am file. at the end the function returns the name of the .am file.
*/
const char* preassembler(char* filename, const char* out_dir);

#endif

