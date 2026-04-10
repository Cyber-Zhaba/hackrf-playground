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
int         ringbuffer_size(const ringbuffer *rib);

ringbuffer *push(ringbuffer *rib, int8_t val);
int8_t      pop(ringbuffer *rib);

#endif // !RINGBUFFER
