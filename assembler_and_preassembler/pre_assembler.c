#include "pre_assembler.h"

#define MACRO "mcro"
#define END_MACRO "endmcro"
#define AM_FILE_EXTENSION ".am"
#define AS_FILE_EXTENSION ".as"
#define SKIP_SPACES(s) while(*s && isspace(*s)) s++
#define MAX_LINE_LENGTH 81

/**
 * @brief the functions gets a string which represents an assembly line, the function
 * deletes all the uneccesary spaces, and if the line is a comment then the function
 * returns an empty string.
 * 
 * @param line the line to clean.
 * @return the function returns a copy of the line but clean.
 */
char* cleanLine(const char* line) {
    size_t i;
    int counter = 2;
    char* resLine = (char*)malloc((strlen(line) + 2) * sizeof(char));
    if (resLine == NULL) {
        printf("malloc didn't work in function cleanLine for the input: %s", line);
        return NULL;
    }

    if (line[0] == ';') {
        resLine[0] = '\0';
        return resLine;
    }
    SKIP_SPACES(line);
    if (*line == '\0') {
        resLine[0] = '\0';
        return resLine;
    }
    
    for (i = 0; i < strlen(line) && (line[i] != '\n' && line[i] != '\r' && line[i] != '\t' && line[i] != '\f' && line[i] != '\v'); i++) {
        if (i >= 1) {
            if (isspace(line[i - 1]) > 0 && isspace(line[i])) {
                continue;
            }
        } else if (isspace(line[i])) {
            continue;
        }
        resLine[counter - 2] = line[i];
        counter++;
    }
    resLine[counter - 2] = '\n';
    resLine[counter - 1] = '\0';
    return resLine;
}

/**
 * @brief the function opens a new file with the same name but with the extension: ".am"
 * the function goes through the .as file line by line with fgets, and for every line the function calls the function
 * cleanLine which deletes the unnecessary spaces and if the line is a comment it returns emty string. then the function
 * checks if the line is a macro, if yes, then the macro flag is turned on and the function stores the lines until
 * "endmcro" is found and stores them in the trie data structure. then if the name of the macro is called the function
 * searches the trie and prints to the .am file the macro lines. if the macro flag is off and the line is not the beginning
 * of a new macro the function copies the clean line to the .am file. at the end the function returns the name of the .am file.
 * 
 * @param filename the file name without the extension.
 * @param out_dir where to create the am file if specified.
 * @return const char* 
 */
const char* preassembler(char* filename, const char* out_dir) {
    char* as_filename_copy;
    char* as_filename;
    char* am_filename_copy;
    char* amFILEname;
    FILE* asFILE;
    FILE* amFILE;
    TrieNode *root = NULL;
    bool ismacro = false;
    int contentCap = MAX_LINE_LENGTH;
    size_t contentCounter =  0;
    char* firstWord = NULL, *macroName = NULL, 
        *line = (char*)calloc(MAX_LINE_LENGTH,sizeof(char)),
        *content = (char*)calloc(contentCap, sizeof(char)), 
        *content_copy = NULL, *filename_copy = NULL,
        *clean_line = NULL;
    int line_counter = 1;
    bool isError = false;

    if (line == NULL) {
        perror("malloc didn't work in function preassembler.\n");
        if (out_dir) {
            free(filename);
        }
        return NULL;
    }
    if (content == NULL) {
        perror("malloc didn't work in function preassembler.\n");
        if (out_dir) {
            free(filename);
        }
        free(line);
        return NULL;
    }


    as_filename_copy = malloc(strlen(filename) + strlen(AS_FILE_EXTENSION) + 1);
    if (as_filename_copy == NULL) {
        perror("malloc didn't work in function preassembler.\n");
        free(line);
        free(content);
        if (out_dir) {
            free(filename);
        }
        return NULL;
    }
    as_filename = strcat(strcpy(as_filename_copy, filename), AS_FILE_EXTENSION);

    filename = out_dir != NULL ? basename(filename) : filename;
    filename_copy = malloc(strlen(out_dir) + strlen(filename) + 1);
    if (filename_copy == NULL) {
        perror("malloc didn't work in function preassembler.\n");
        free(line);
        free(content);
        if (out_dir) {
            free(filename);
        }
        return NULL;
    }
    filename = strcat(strcpy(filename_copy, out_dir), filename);

    am_filename_copy = malloc(strlen(filename) + strlen(AM_FILE_EXTENSION) + 1);
    if (am_filename_copy == NULL) {
        perror("malloc didn't work in function preassembler.\n");
        free(line);
        free(content);
        free(am_filename_copy);
        free(filename_copy);
        if (out_dir) {
            free(filename);
        }
        return NULL;
    }
    amFILEname = strcat(strcpy(am_filename_copy, filename), AM_FILE_EXTENSION);
    if (amFILEname == NULL) {
        perror("malloc didn't work in function preassembler.\n");
        free(as_filename);
        free(amFILEname);
        free(line);
        free(content);
        if (out_dir) {
            free(filename);
        }
        return NULL;
    }

    as_filename[strlen(as_filename)] = '\0';
    amFILEname[strlen(amFILEname)] = '\0';

    asFILE = fopen(as_filename, "r");
    if (asFILE == NULL) {
        printf("couldn't open file as_file in pre assembler: '%s'\n", as_filename);
        free(as_filename);
        free(amFILEname);
        free(line);
        free(content);
        if (out_dir != NULL) {
            free(filename);
        }
        return NULL;
    }

    amFILE = fopen(amFILEname, "w");  
    if (amFILE == NULL) {
        printf("couldn't open file amFILE in pre assembler: '%s'.\n", amFILEname);
        free(as_filename);
        free(amFILEname);
        free(line);
        free(content);
        if (out_dir != NULL) {
            free(filename);
        }
        fclose(asFILE);
        return NULL;
    }



    while ((fgets(line, MAX_LINE_LENGTH, asFILE)) != NULL) {
        clean_line = cleanLine(line);
        firstWord = takeFirstWord(clean_line);

        if (clean_line && firstWord) {

            if (ismacro == true) {
                if (strcmp(firstWord, END_MACRO) == 0 && howManyWords(clean_line) == 1) {
                    ismacro = false;
                    if (!searchtrie(root, macroName)) {
                        if (content_copy == NULL) {
                            content_copy = (char*)malloc((contentCounter + 1) * sizeof(char));
                        } else {
                            content_copy = (char*)realloc(content_copy, (contentCounter + 1) * sizeof(char));
                        }
                        if (content_copy == NULL) {
                            printf("realloc didn't work in function preassembler for: %s", clean_line);
                            free(as_filename);
                            free(amFILEname);
                            free(clean_line);
                            free(line);
                            free(content);
                            free(firstWord);
                            if (out_dir != NULL) {
                                free(filename);
                            }
                            if (macroName != NULL) {
                                free(macroName);
                            }
                            fclose(asFILE);
                            fclose(amFILE);
                            return NULL;
                        } 
                        strcpy(content_copy, content);
                        trieinsert(&root, macroName, content_copy);

                    }
                    contentCounter = 0;
                    content[0] = '\0';
                } else if (strcmp(firstWord, END_MACRO) == 0 && howManyWords(clean_line) != 1) {
                    /* ERROR- more words than needs to be in macro ending. */
                    assembler_error(as_filename, line_counter, "found more words in macro ending other than 'endmcro'.", macroName);
                    isError = true;
                    line_counter++;
                    free(clean_line);
                    free(firstWord);
                    continue;
                } else {
                    if (contentCounter + strlen(clean_line) + 1 >= contentCap) {
                        contentCap += MAX_LINE_LENGTH;
                        content = (char *) realloc(content, contentCap);
                        if (content == NULL) {
                            printf("realloc didn't work in function preassembler for: %s", clean_line);
                            free(as_filename);
                            free(amFILEname);
                            free(line);
                            free(clean_line);
                            free(firstWord);
                            fclose(asFILE);
                            fclose(amFILE);
                            if (out_dir != NULL) {
                                free(filename);
                            }
                            if (macroName != NULL) {
                                free(macroName);
                            }
                            return NULL;
                        }
                    }
                    strcat(content, clean_line);
                    contentCounter += strlen(clean_line) + 1;
                }
            } else {
                if (strcmp(firstWord, MACRO) == 0 && howManyWords(clean_line) == 2) {
                    macroName = get_macro_name(clean_line);
                    if (searchtrie(root, macroName)) {
                        /* ERROR- macro redefinition.*/
                        assembler_error(as_filename, line_counter, "macro: '%s' is defined more than once in the as file.", macroName);
                        isError = true;
                        line_counter++;
                        free(clean_line);
                        free(firstWord);
                        continue;
                    }
                    if (isalpha(macroName[0]) == 0) {
                        /* ERROR- the first char of the name of the macro can't be a number or a symbol, only a letter. */
                        assembler_error(as_filename, line_counter, "macro: '%s', the first character of the macro name has to be a alphabetic letter.", macroName);
                        isError = true;
                    } else
                        ismacro = true;
                    line_counter++;
                    free(clean_line);
                    free(firstWord);
                    continue;
                } else if (strcmp(firstWord, MACRO) == 0 && howManyWords(clean_line) != 2) {
                    /* ERROR- more words than needs to be in the macro definition. */
                    assembler_error(as_filename, line_counter, "there can't more than 2 words in macro definition.");
                    isError = true;
                    line_counter++;
                    free(clean_line);
                    free(firstWord);
                    continue;
                } else if (searchtrie(root, firstWord) && howManyWords(clean_line) == 1) {
                    fputs((char*)getcontent(root, firstWord), amFILE);
                    line_counter++;
                    free(clean_line);
                    free(firstWord);
                    continue;
                } else if (searchtrie(root, firstWord) && howManyWords(clean_line) != 1) {
                    /* ERROR- incorrect call of macro, more words than needs to be. */
                    assembler_error(as_filename, line_counter, "when calling a macro, the only word that needs to be is the macro name.");
                    isError = true;
                    line_counter++;
                    free(clean_line);
                    free(firstWord);
                    continue;
                }
                fputs(clean_line, amFILE);
            }
            line_counter++;
            free(clean_line);
            free(firstWord);
        }
    }
    
    if (out_dir) {
        free(filename_copy);
    }
    if (root != NULL) {
        triedestroy(&root);
    }
    if (content_copy != NULL) {
        free(content_copy);
    }
    if (macroName != NULL) {
        free(macroName);
    }
    free(as_filename);
    free(line);
    free(content);
    fclose(asFILE);
    fclose(amFILE);
    if (isError == true) {
        return NULL;
    }
    return amFILEname;
}
