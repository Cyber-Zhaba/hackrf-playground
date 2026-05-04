#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "ringbuffer.h"

#define NUM_TEST 1000
#define N        1000

static void simple_test(void) {
  printf("[*] Starting simple test ...\n");
  ringbuffer *rib = new_ringbuffer(N);

  for (int i = 0; i < N; i++) {
    rib = push(rib, (int8_t) i);
  }

  for (int i = 0; i < N; i++) {
    assert(pop(rib) == (int8_t) i);
  }

  free(rib);
  printf("[+] Test passed!\n");
}

static void large_test(void) {
  printf("[*] Starting large test ...\n");
  ringbuffer *rib = new_ringbuffer(N * 10);

  for (int i = 0; i < N * 10; i++) {
    rib = push(rib, (int8_t) i);
  }

  for (int i = 0; i < N * 10; i++) {
    assert(pop(rib) == (int8_t) i);
  }

  free(rib);
  printf("[+] Test passed!\n");
}

static void random_test(void) {
  printf("[*] Starting random test ...\n");
  srand(time(NULL));

  for (int test = 0; test < NUM_TEST; test++) {
    int         cap  = (rand() % N) + 4;
    ringbuffer *rib  = new_ringbuffer(cap);
    int8_t      next = 0;

    int ops = rand() % 1000;
    for (int op = 0; op < ops; op++) {
      if (rand() % 2 == 0) {
        rib = push(rib, next);
        next++;
      }
      if (ringbuffer_available_to_read(rib) > 0) {
        int8_t val = pop(rib);
        (void) val;
      }
    }

    free(rib);
  }

  printf("[+] Test passed!\n");
}

int main(void) {
  simple_test();
  large_test();
  random_test();
}