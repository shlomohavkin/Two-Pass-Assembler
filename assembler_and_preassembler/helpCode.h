#ifndef __HELP_CODE__
#define __HELP_CODE__


#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

#define ANSI_COLOR_RGB(r, g, b) "\x1b[38;2;" #r ";" #g ";" #b "m"
#define ANSI_COLOR_RESET "\x1b[0m"

/**
 * @brief this function is used to print errors to the stdout. this function works like 
 * printf but it adds color to the errors and specifies the file name where the warning is in, and line 
 * in the file where the warning is.
 * 
 * @param file_name the .am or .as file where there is an error.
 * @param line_number the line in the .am or .as file where the is an error.
 * @param fmt the format string to follow in the printing.
 * @param ... the args to add to the error.
 */
void assembler_error(const char* file_name, int line_number, const char* fmt,...);

/**
 * @brief this function is used to print warnings to the stdout. this function works like 
 * printf but it adds color to the warnings and specifies the file name where the warning is in, and line 
 * in the file where the warning is.
 * 
 * @param file_name the .am file where there is a warning.
 * @param line_number the line in the .am file where the is a warning.
 * @param fmt the format string to follow in the printing.
 * @param ... the args to add to the warning.
 */
void assembler_warn(const char* file_name, int line_number, const char* fmt,...);

/*
 * because in c90 there isn't a boolean type then I created an enum that works like a boolean.
*/
typedef enum bool {
    false,
    true
} bool;

/**
 * @brief this function is for the pre_assembler, for when macro is found this function 
 * gets the macro name.
 * 
 * @param str the string from where to get the macro name.
 * @return returns the macro name.
 */
char* get_macro_name(char* str);

/**
 * @brief this function is used in the pre_assembler, the pre_assembler uses this function
 * to determine whether the first word in the line is mcro or endmcro or a call to a macro.
 * 
 * @param text the line to check.
 * @return the function returns the first word in the line.
 */
char *takeFirstWord(const char *text);

/**
 * @brief this function is use in the preassembler to determine how many words there are in each line and 
 * with it to know if a macro is defined correctly and called correctly.
 * 
 * @param text the line of tedxt to check.
 * @return returns an integer number of how many words there are in the specified line.
 */
int howManyWords(char* text);

#endif