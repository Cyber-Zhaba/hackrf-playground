#ifndef RINGBUFFER
#define RINGBUFFER

#include <stdatomic.h>
#include <stdint.h>

typedef struct ringbuffer ringbuffer;

struct ringbuffer {
  _Atomic int head;
  _Atomic int tail;
  int         cap;
  int8_t      buffer[];
};

ringbuffer *new_ringbuffer(int n);
int         ringbuffer_size(const ringbuffer *rib);
int         ringbuffer_capacity(const ringbuffer *rib);

ringbuffer *push(ringbuffer *rib, int8_t val);
int8_t      pop(ringbuffer *rib);

int ringbuffer_available_to_read(const ringbuffer *rib);
int ringbuffer_available_to_write(const ringbuffer *rib);

int8_t *ringbuffer_write_ptr(ringbuffer *rib, int *write_len);
int8_t *ringbuffer_read_ptr(const ringbuffer *rib, int *read_len);

void ringbuffer_advance_write(ringbuffer *rib, int len);
void ringbuffer_advance_read(ringbuffer *rib, int len);

#endif // !RINGBUFFER
