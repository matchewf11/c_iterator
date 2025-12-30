#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "iterator.h"

struct iterator {
  size_t data_size;
  size_t length;
  size_t idx;
  void *data;
};

Iterator *iterator_from_array(const void *arr, size_t len, size_t data_size) {
  assert(arr != NULL);

  Iterator *itr = malloc(sizeof(Iterator));
  if (itr == NULL) {
    return NULL;
  }

  void *data = malloc(len * data_size);
  if (data == NULL) {
    free(itr);
    return NULL;
  }

  itr->data_size = data_size;
  itr->length = len;
  itr->idx = 0;
  itr->data = data;
  return itr;
}

void iterator_free(Iterator *itr) {
  if (itr == NULL) {
    return;
  }
  free(itr->data);
  free(itr);
}

IteratorState iterator_next(Iterator *itr, void *out) {
  assert(itr != NULL);
  assert(out != NULL);

  if (itr->idx >= itr->length) {
    return ITERATOR_EMPTY;
  }
  memcpy(out, (char *)itr->data_size + (itr->data_size * itr->idx),
         itr->data_size);
  itr->idx++;
  return ITERATOR_OK;
}
