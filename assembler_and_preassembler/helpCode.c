#include "helpCode.h"

#define MAX_LINE_LENGTH 81
#define SKIP_SPACE(s) while (*s && isspace(*s)) s++;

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
void assembler_warn(const char* file_name, int line_number, const char* fmt,...) {
    va_list vl;
    va_start(vl, fmt);
    
    printf("%s:%d " ANSI_COLOR_RGB(255,165,0) "warning: " ANSI_COLOR_RESET, file_name, line_number);
    vprintf(fmt, vl);
    printf("\n");
    
    
    va_end(vl);
}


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
void assembler_error(const char* file_name, int line_number, const char* fmt,...) {
    va_list vl;
    va_start(vl, fmt);
    
    printf("%s:%d " ANSI_COLOR_RGB(255,0,0) "error: " ANSI_COLOR_RESET, file_name, line_number);
    vprintf(fmt, vl);
    printf("\n");
    
    
    va_end(vl);
}

/**
 * @brief this function is use in the preassembler to determine how many words there are in each line and 
 * with it to know if a macro is defined correctly and called correctly.
 * 
 * @param text the line of tedxt to check.
 * @return returns an integer number of how many words there are in the specified line.
 */
int howManyWords(char* text) {
    int i = 0, counter = 0;
    while (text[i] != '\n' && text[i] != EOF && text[i] != '\0') {
        while (isspace(text[i]) > 0) {
            i++;
        }

        if (isalnum(text[i]) > 0) {
            counter++;
        }

        while (isalnum(text[i]) > 0) {
            i++;
        }
    }
    return counter;
}

/**
 * @brief this function is used in the pre_assembler, the pre_assembler uses this function
 * to determine whether the first word in the line is mcro or endmcro or a call to a macro.
 * 
 * @param text the line to check.
 * @return the function returns the first word in the line.
 */
char *takeFirstWord(const char *text) {
    char *firstWord;
    int wordLength = 0;
    int i = 0;
    int j = 0;

    while (isspace(text[i]) > 0 && text[i] != '\0') {
        i++;
        j = i;
    }
    while (!isspace(text[i])) {
        i++;
        wordLength++;
    }

    firstWord = (char *)malloc((wordLength + 1) * sizeof(char));
    if (firstWord == NULL) {
        printf("malloc didn't work in function takeFirstWord.\n");
        return NULL;
    }

    for (i = 0; i < wordLength; i++) {
        firstWord[i] = text[j];
        j++;
    }

    firstWord[wordLength] = '\0';

    return firstWord;
}

/**
 * @brief this function is used to skip all the white space in 
 * from the the pointer starts in the strPtr string provided.
 * 
 * @param strPtr a pointer to a string from where to delete the white spaces.
 */
void skipWhitespace(char** strPtr) {
    char* str = *strPtr;
    while (*str && isspace(*str)) {
        str++;
    }
    *strPtr = str;
}

/**
 * @brief this function is for the pre_assembler, for when macro is found this function 
 * gets the macro name.
 * 
 * @param str the string from where to get the macro name.
 * @return returns the macro name.
 */
char* get_macro_name(char* str) {
    char *name;
    int end, i = 0, start;

    while (isspace(str[i])) {
        i++;
    }
    while (isalnum(str[i])){
        i++;
    }
    while (isspace(str[i])) {
        i++;
    }
    start = i;
    while (isalnum(str[i])) {
        i++;
    }
    end = i;
    name = (char*)malloc(((end - start) + 1) * sizeof(char));
    if (name == NULL) {
        printf("error in malloc in function get_macro_name.");
        return NULL;
    }
    for (i = 0; start < end; i++, start++) {
        name[i] = str[start];
    }
    name[i] = '\0';
    return name;
}
