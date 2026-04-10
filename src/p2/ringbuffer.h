#ifndef RINGBUFFER
#define RINGBUFFER

#include "../hackrf/hackrf.h"

typedef struct ringbuffer ringbuffer;

struct ringbuffer {
  int    size;
  int    cap;
  int    head;
  int    tail;
  int8_t buffer[];
};

ringbuffer *new_ringbuffer(int n);
ringbuffer *realloc_ringbuffer(ringbuffer *old_rib);

ringbuffer *push(ringbuffer *rib, int8_t val);
int8_t      pop(ringbuffer *rib);

bool is_empty(ringbuffer *rib);

#endif // !RINGBUFFER
