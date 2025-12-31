#include "vector.h"

#define VECTOR_BEGIN_SIZE 12

/**
 * @brief the vector has nodes, pointer count meaning how much memory the vector is taking,
 * the node count is the number of how much memory is actually used, and functions constructor and distructor
 * that tell how to create the vector.
 */
struct vector {
    void** nodes;
    size_t pointer_count;
    size_t node_count;
    void* (*ctor)(const void* copy);
    void (*dtor)(void* item);
};

/**
 * @brief this function allocated memory for a new vector and returns the new vector.
 * 
 * @param ctor the constructor function.
 * @param dtor the distructor function.
 * @return the function returns the Vector created.
 */
Vector new_vector(void* (*ctor)(const void *copy), void (*dtor)(void* node)) {
    Vector new = calloc(1, sizeof(struct vector));
    if (new == NULL) 
        return NULL;
    new->pointer_count = VECTOR_BEGIN_SIZE;
    new->nodes = calloc(VECTOR_BEGIN_SIZE, sizeof(void*));
    if (new->nodes == NULL) {
        free(new);
        return NULL;
    }
    new->ctor = ctor;
    new->dtor = dtor;
    new->node_count = 0;
    return new;
}

/**
 * @brief this function insertes into the vector a new node. and returns a pointer the that node.
 * 
 * @param v the vector to insert to.
 * @param copy_node the node to insert into the vector.
 * @return the function returns a pointer the newly created node.
 */
void* insertvector(Vector v, const void* copy_node) {
    size_t i;
    void** temp;
    
    if (v->node_count == v->pointer_count) {
        v->pointer_count *= 2;
        temp = realloc(v->nodes, v->pointer_count * sizeof(void*));
        if (temp == NULL) {
            v->pointer_count /= 2;
            return NULL;
        }
        v->nodes = temp;
        v->nodes[v->node_count] = v->ctor(copy_node);
        if (v->nodes[v->node_count] == NULL)
            return NULL;
        v->node_count++;

        for (i = v->node_count; i < v->pointer_count; i++) {
            v->nodes[i] = NULL;
        }
    } else {
        for (i = 0; i < v->pointer_count; i++) {
            if (v->nodes[i] == NULL) {
                v->nodes[i] = v->ctor(copy_node);
                if (v->nodes[i] != NULL) {
                    v->node_count++;
                    break;
                }
                return NULL;
            }
        }
    }
    return v->nodes[v->node_count - 1];
}

/**
 * @brief this function is used to destroy a vector meaning to free all the allocated memory.
 * 
 * @param v the pointer to the vector to destroy.
 */
void vector_destroy(Vector *v) {
    size_t i;
    if (*v != NULL) {
        if ((*v)->dtor != NULL) { 
            for (i = 0; i < (*v)->pointer_count; i++) {
                if ((*v)->nodes[i] != NULL) {
                    (*v)->dtor((*v)->nodes[i]);
                }
            }
        } 
        free((*v)->nodes);
        free(*v);
        *v = NULL;
    }
}

/**
 * @brief the function returns a pointer to the first node in the vector.
 * 
 * @param v the vector.
 * @return the function returns a pointer to the first node in the vector.
 */
void *const * vector_begin(const Vector v) {
    return v->nodes;
}

/**
 * @brief the function returns a pointer to the last node in the vector.
 * 
 * @param v the vector.
 * @return the function returns a pointer to the last node in the vector.
 */
void *const * vector_end(const Vector v) {
    return &v->nodes[v->pointer_count - 1];
}

/**
 * @brief the function returns how many nodes there are in the vector.
 * 
 * @param v the vector to check.
 * @return the number of the nodes in the vector.
 */
size_t vector_get_node_count(const Vector v) {
    return v->node_count;
}