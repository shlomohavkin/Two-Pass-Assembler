#ifndef __TRIE_H__
#define __TRIE_H__

#define NUM_OF_CHARS 128

#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "../assembler_and_preassembler/helpCode.h"

/**
 * @brief this is the trie data structure, the trie dat structure is a data structure that 
 * enables to access strings very efficient. the trie is built that each node or level in the trie has 128 pointers
 * which represent the ascii table, and at the beginning they are all set to NULL, but when you enter a 
 * word into the trie then the letters of the word are set to point to the net letter, and in the last letter
 * there is a flag that says its the end of the word and also there the content of that word word is stored. 
 * so the every trienode has 128 pointers to another trienodes, content and terminal which tells you if this 
 * node is the last in the word.
 */
typedef struct TrieNode {
    struct TrieNode *children[NUM_OF_CHARS];
    void* content;
    bool terminal; /* this tells you that you have reached the end of the string */
} TrieNode;

/**
 * @brief this function inserts a new word into the trie and puts the content parameter equal to the content 
 * parameter in the function.
 * 
 * @param root a pointer to the root of the trie.
 * @param text the word to add to the trie.
 * @param content the content to save with the word.
 * @return the function returns true if secceeded, false if not.
 */
bool trieinsert(TrieNode **root, const char *text, void *content);

/**
 * @brief this function prints the words in the trie using the function printtrie_rec.
 * 
 * @param root the root of the trie to print.
 */
void printtrie(TrieNode *root);

/**
 * @brief this function searches the trie for word and if it finds the word it 
 * returns true else it returns false.
 * 
 * @param root the root of the trie to search in.
 * @param text the word to search in the trie.
 * @return the function returns true if found the owrd in the trie else returns false.
 */
bool searchtrie(TrieNode *root, const char *text);

/**
 * @brief this function deletes a word from the trie, using recursion and the function 
 * node_has_children.
 * 
 * @param root a pointer to the root of the trie..
 * @param text the word to delete.
 * @return returns true if seccessful else returns false.
 */
bool deletestr(TrieNode **root, char *text);

/**
 * @brief this function searches the trie for text provided and returns the content that
 * is saved with the text in the trie. if the functio doesn't find the text in the trie the ufnction returns NULL.
 * 
 * @param root the root of the trie to search in.
 * @param text the text to search in the trie.
 * @return returns the content which is saved with the text in the trie if the text 
 * isn't stored in the trie the function returns NULL.
 */
void* getcontent(TrieNode *root, const char *text);

/**
 * @brief a function to destroy the trie, meaning to free all the allocated memory. 
 * 
 * @param trie a pointer to the root of the trie.
 */
void triedestroy(TrieNode** trie);

#endif