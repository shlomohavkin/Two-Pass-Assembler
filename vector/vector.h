#ifndef __VECTOR_H__
#define __VECTOR_H__

#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

struct vector;

typedef struct vector * Vector;

/**
 * @brief this function allocated memory for a new vector and returns the new vector.
 * 
 * @param ctor the constructor function.
 * @param dtor the distructor function.
 * @return the function returns the Vector created.
 */
Vector new_vector(void* (*ctor)(const void *copy), void (*dtor)(void* node));

/**
 * @brief this function insertes into the vector a new node. and returns a pointer the that node.
 * 
 * @param v the vector to insert to.
 * @param copy_node the node to insert into the vector.
 * @return the function returns a pointer the newly created node.
 */
void* insertvector(Vector v, const void* copy_node);

/**
 * @brief this function is used to destroy a vector meaning to free all the allocated memory.
 * 
 * @param v the pointer to the vector to destroy.
 */
void vector_destroy(Vector *v);

/**
 * @brief the function returns a pointer to the first node in the vector.
 * 
 * @param v the vector.
 * @return the function returns a pointer to the first node in the vector.
 */
void *const * vector_begin(const Vector v);

/**
 * @brief the function returns a pointer to the last node in the vector.
 * 
 * @param v the vector.
 * @return the function returns a pointer to the last node in the vector.
 */
void *const * vector_end(const Vector v);

/**
 * @brief the function returns how many nodes there are in the vector.
 * 
 * @param v the vector to check.
 * @return the number of the nodes in the vector.
 */
size_t vector_get_node_count(const Vector b);

/**
 * @brief for comfortabillily I created two macros that work as a for loop in the vector.
 */
#define VECTOR_FOR_EACH(begin, end, v) for(begin = vector_begin(v), end = vector_end(v); begin <= end; begin++)
#define VECTOR_FOR_EACH_R(begin, end, v) for(begin = vector_begin(v), end = vector_end(v); begin <= end; end--)
#endif