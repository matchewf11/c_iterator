#ifndef ITERATOR_H
#define ITERATOR_H

#include <stddef.h>

typedef struct iterator Iterator;

typedef enum {
  ITERATOR_OK,    // Was able to take out a value
  ITERATOR_EMPTY, // Want not able to take out a value
} IteratorState;

// Builds an iterator from an array.
//
// @param arr Array that we will copy over to the iterator
// @param len Length of the array that is passed in
// @param data_size Size of the data in bytes
// @return Iterator* if ok | NULL if failed to allocate
//
// @note make sure to free iterator when done
// @note make sure array is not NULL
Iterator *iterator_from_array(const void *arr, size_t len, size_t data_size);

// Frees an allocated iterator
//
// @param itr Iterator to free
void iterator_free(Iterator *itr);

// Get the next item in an iterator.
//
// @param itr Iterator we will take from
// @param out Pointer that we will write the result to
// @return ITERATOR_EMPTY if no more values | ITERATOR_OK if value is consumed
//
// @note itr or out can't be NULL
IteratorState iterator_next(Iterator *itr, void *out);

#endif
