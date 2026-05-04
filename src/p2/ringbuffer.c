#include "ringbuffer.h"

#include <assert.h>
#include <stdlib.h>

int ringbuffer_available_to_read(const ringbuffer *rib) {
  int tail = atomic_load(&rib->tail);
  int head = atomic_load(&rib->head);
  if (tail >= head) {
    return tail - head;
  }
  return rib->cap - head + tail;
}

int ringbuffer_available_to_write(const ringbuffer *rib) {
  return rib->cap - ringbuffer_available_to_read(rib);
}

ringbuffer *new_ringbuffer(int n) {
  assert(n > 0);
  ringbuffer *ptr = (ringbuffer *) malloc(sizeof(ringbuffer) + (sizeof(int8_t) * (unsigned int) n));

  if (ptr) {
    atomic_init(&ptr->head, 0);
    atomic_init(&ptr->tail, 0);
    ptr->cap = n;
  }

  return ptr;
}

ringbuffer *push(ringbuffer *rib, int8_t val) {
  int tail                     = atomic_load(&rib->tail);
  rib->buffer[tail % rib->cap] = val;
  atomic_store(&rib->tail, (tail + 1) % rib->cap);

  return rib;
}

int8_t pop(ringbuffer *rib) {
  int    head = atomic_load(&rib->head);
  int8_t val  = rib->buffer[head % rib->cap];
  atomic_store(&rib->head, (head + 1) % rib->cap);

  return val;
}

int8_t *ringbuffer_write_ptr(ringbuffer *rib, int *write_len) {
  int tail = atomic_load(&rib->tail);
  int head = atomic_load(&rib->head);

  if ((tail + 1) % rib->cap == head) {
    *write_len = 0;
    return NULL;
  }

  int contig;
  if (head <= tail) {
    contig = rib->cap - tail;
  } else {
    contig = head - tail - 1;
  }
  if (contig <= 0) {
    *write_len = 0;
    return NULL;
  }

  *write_len = contig;
  return &rib->buffer[tail];
}

int8_t *ringbuffer_read_ptr(const ringbuffer *rib, int *read_len) {
  int tail = atomic_load(&rib->tail);
  int head = atomic_load(&rib->head);

  if (head == tail) {
    *read_len = 0;
    return NULL;
  }

  int contig = rib->cap - head;
  if (head < tail) {
    contig = tail - head;
  }

  *read_len = contig;
  return (int8_t *) &rib->buffer[head];
}

void ringbuffer_advance_write(ringbuffer *rib, int len) {
  int tail = atomic_load(&rib->tail);
  atomic_store(&rib->tail, (tail + len) % rib->cap);
}

void ringbuffer_advance_read(ringbuffer *rib, int len) {
  int head = atomic_load(&rib->head);
  atomic_store(&rib->head, (head + len) % rib->cap);
}