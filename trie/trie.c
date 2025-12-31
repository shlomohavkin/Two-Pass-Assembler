#include "trie.h"

/**
 * @brief this function creates a new node in the trie using dinamic memory allocation 
 * and sets the children[] parameter of the trieNode to point to NULLs.
 * 
 * @return the function returns a pointer to the created node in the trie.
 */
TrieNode *createnode() {
    TrieNode *newNode = malloc(sizeof *newNode);
    int i;
    if (newNode == NULL) {
        printf("malloc didn't work in function createnode in trie\n");
        return NULL;
    }

    for (i = 0; i < NUM_OF_CHARS; i++) {
        newNode->children[i] = NULL;
    }

    newNode->terminal = false;
    return newNode;
}

/**
 * @brief this function inserts a new word into the trie and puts the content parameter equal to the content 
 * parameter in the function.
 * 
 * @param root a pointer to the root of the trie.
 * @param text the word to add to the trie.
 * @param content the content to save with the word.
 * @return the function returns true if secceeded, false if not.
 */
bool trieinsert(TrieNode **root, const char *text, void *content) {
    int i;
    int length;
    TrieNode *tmp;

    if  (*root == NULL) {
        *root = createnode();
    }
    tmp = *root;
    length = (int) strlen(text);

    for (i = 0; i < length; i++) {
        if (tmp->children[(int)text[i]] == NULL) {
            /* create child */
            tmp->children[(int)text[i]] = createnode();
        }
        tmp = (TrieNode *) tmp->children[(int)text[i]];
    }

    if (tmp->terminal) {
        return false;
    } else {
        tmp->terminal = true;
        tmp->content = content;
        return true;
    }
}


void printtrie_rec(TrieNode *node, char* prefix, int length) {
    char *newprefix = calloc(length + 2, sizeof(char));
    int i;
    if (newprefix == NULL) {
        printf("calloc didn't work in function printtrie_rec in trie.\n");
    }
    memcpy(newprefix, prefix, length);
    newprefix[length+1] = 0;

    if (node->terminal) {
        printf("Word: %s\n", prefix);
    }
    for (i = 0; i < NUM_OF_CHARS; i++) {
        if (node->children[i] != NULL) {
            newprefix[length] = (char) i;
            printtrie_rec((TrieNode *) node->children[i], newprefix, length + 1);
        }
    }
}

/**
 * @brief this function prints the words in the trie using the function printtrie_rec.
 * 
 * @param root the root of the trie to print.
 */
void printtrie(TrieNode *root) {
    if (root == NULL) {
        printf("Trie is empty.\n");
        return;
    }
    printtrie_rec(root, NULL, 0);
}

/**
 * @brief this function searches the trie for word and if it finds the word it 
 * returns true else it returns false.
 * 
 * @param root the root of the trie to search in.
 * @param text the word to search in the trie.
 * @return the function returns true if found the owrd in the trie else returns false.
 */
bool searchtrie(TrieNode *root, const char *text) {
    int length = (int) strlen(text);
    TrieNode *tmp = root;
    int i;

    if (root == NULL) {
        return false;
    }
    if (text == NULL) {
        return false;
    }

    for (i = 0; i < length; i++) {
        if (tmp->children[(int)text[i]] == NULL) {
            return false;
        }
        tmp = (TrieNode *) tmp->children[(int) text[i]];
    }
    if (tmp->terminal == true) {
        return true;
    } else {
        return false;
    }
}

/**
 * @brief this function searches the trie for text provided and returns the content that
 * is saved with the text in the trie. if the functio doesn't find the text in the trie the ufnction returns NULL.
 * 
 * @param root the root of the trie to search in.
 * @param text the text to search in the trie.
 * @return returns the content which is saved with the text in the trie if the text 
 * isn't stored in the trie the function returns NULL.
 */
void* getcontent(TrieNode *root, const char *text) {
    int length = (int) strlen(text);
    TrieNode *tmp = root;
    int i;

    if (root == NULL) {
        return NULL;
    }

    for (i = 0; i < length; i++) {
        if (tmp->children[(int)text[i]] == NULL) {
            return NULL;
        }
        tmp = (TrieNode *) tmp->children[(int) text[i]];
    }
    if (tmp->terminal == true) {
        return tmp->content;
    }
    return NULL;
}

bool node_has_children(TrieNode *node) {
    int i;

    if (node == NULL) return false;

    for (i = 0; i < NUM_OF_CHARS; i++) {
        if (node->children[i] != NULL) {
            /* there is at least one child */
            return true;
        }
    }
    return false;
}

TrieNode* deletestr_rec(TrieNode *node, char* text, bool *deleted) {
    if (node == NULL) return node;
    if (text == NULL) {
        return NULL;
    }

    if (*text == '\0') {
        if (node->terminal) {
            node->terminal = false;
            *deleted = true;

            if (node_has_children(node) == false) {
                free(node);
                node = NULL;
            }
        }
        return node;
    }

    node->children[(int)text[0]] = deletestr_rec((TrieNode *) node->children[(int) text[0]], text + 1, deleted);
    if (*deleted && node_has_children(node) == false && node->terminal == false) {
        free(node);
        node = NULL;
    }
    return node;
}

/**
 * @brief this function deletes a word from the trie, using recursion and the function 
 * node_has_children.
 * 
 * @param root a pointer to the root of the trie..
 * @param text the word to delete.
 * @return returns true if seccessful else returns false.
 */
bool deletestr(TrieNode **root, char* text) {
    bool result = false;

    if (*root == NULL) {
        return false;
    }

    *root = deletestr_rec(*root, text, &result);
    return result;
}

void triedestroy_rec(TrieNode* t) {
    int i;
    for (i = 0; i < NUM_OF_CHARS; i++) {
        if (t->children[i] != NULL) {
            triedestroy_rec(t->children[i]);
            t->children[i] = NULL;
        }
    }
    free(t);
}

/**
 * @brief a function to destroy the trie, meaning to free all the allocated memory. 
 * 
 * @param trie a pointer to the root of the trie.
 */
void triedestroy(TrieNode** trie) {
    int i;
    TrieNode* t = *trie;
    if (*trie != NULL) {
        for (i = 0; i < NUM_OF_CHARS; i++) {
            if (t->children[i] != NULL) {
                triedestroy_rec(t->children[i]);
            }
        }
        free(*trie);
        (*trie) = NULL;
    }
}