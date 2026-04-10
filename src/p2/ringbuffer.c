#include "ringbuffer.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>

int ringbuffer_size(const ringbuffer *rib) { return rib->size; }

static bool is_empty(const ringbuffer *rib) { return rib->size == 0; }

ringbuffer *new_ringbuffer(int n) {
  assert(n > 0);
  ringbuffer *ptr = (ringbuffer *) malloc(sizeof(ringbuffer) + (sizeof(int8_t) * (unsigned int) n));

  if (ptr) {
    ptr->size = 0;
    ptr->cap  = n;
    ptr->head = 0;
    ptr->tail = 0;
  }

  return ptr;
}

static ringbuffer *realloc_ringbuffer(ringbuffer *old_rib) {
  int         cap = old_rib->cap * 2;
  ringbuffer *rib = new_ringbuffer(cap);

  while (!is_empty(old_rib)) {
    rib = push(rib, pop(old_rib));
  }

  free(old_rib);

  return rib;
}

ringbuffer *push(ringbuffer *rib, int8_t val) {
  if (rib->size == rib->cap) {
    rib = realloc_ringbuffer(rib);
  }

  rib->buffer[rib->tail] = val;

  rib->size++;
  rib->tail = (rib->tail + 1) % rib->cap;

  return rib;
}

int8_t pop(ringbuffer *rib) {
  assert(rib->size > 0);
  int8_t last_element = rib->buffer[rib->head];
  rib->size--;
  rib->head = (rib->head + 1) % rib->cap;
  return last_element;
}
