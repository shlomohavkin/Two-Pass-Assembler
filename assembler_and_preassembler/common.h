#ifndef __COMMON_H__
#define __COMMON_H__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../vector/vector.h"
#include "../trie/trie.h"

/* this is a file that i used to store common thins that are used in different 
files in the assemler.*/

/* this is a variable that is used in the output_unit to specify the label type. */
extern const char* symbol_type_strings[6];

/**
 * @brief this struct has all the inforamation that the assembler needs 
 * for each label. each label has a type, a name, an address where the symbol is called, and 
 * where is the symbol declared.
 */
struct symbol {
    enum {
        sym_extern,
        sym_entry,
        sym_code,
        sym_data,
        sym_entry_code,
        sym_entry_data
    }sym_type;
    unsigned int address;
    unsigned int declared_line;
    char name[31 + 1];
};

/**
 * @brief this struct describes an object file representation of compiled assembly language.
 * @param code_section an array of 12bit binary codes, representing the code region of the program.
 * @param data_section an array of 12bit binary codes, representing the data region of the program.
 * @param symbol_table an array of symbols which is defined above, this is the symbol table.
 * @param extern_calls an array of mapping which extern symbol is being called at what address.
 * @param symbol_table_lookup a trie for searching efficiently symbols in the symbol tabel.
 * @param number_of_entries the amount of symbols that are entries in the symbol table. (entry code or entry data)
 */
struct object_file {
    Vector code_section;
    Vector data_section;
    Vector symbol_table;
    Vector extern_calls;
    TrieNode* symbol_trie;
    int number_of_entries;
}; 

/**
 * @brief this struct describes every extern in the current file. each extern has a name, and a vector of 
 * addresses of where the extern label is called.
 * @param extern_name
 * @param call_addresses
 */
struct extern_call {
    char extern_name[31 + 1];
    Vector call_addresses;
};

#endif