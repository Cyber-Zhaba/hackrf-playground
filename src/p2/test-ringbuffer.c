#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "ringbuffer.h"

#define NUM_TEST 100000
#define NUM_BUF  100000
#define N        1000

static void simple_test(void) {
  printf("[*] Starring simple test ...\n");
  ringbuffer *rib = new_ringbuffer(4);

  for (int i = 0; i < N; i++) {
    rib = push(rib, i);
  }

  for (int i = 0; i < N; i++) {
    assert(pop(rib) == (int8_t) i);
  }

  free(rib);
  printf("[+] Test passed!\n");
}

static void large_test(void) {
  printf("[*] Starring large test ...\n");
  ringbuffer *arr[NUM_BUF];

  for (int i = 0; i < NUM_BUF; i++) {
    arr[i] = new_ringbuffer(i + 1);
  }

  for (int i = 0; i < NUM_BUF; i++) {
    for (int j = 0; j < N; j++) {
      arr[i] = push(arr[i], j);
    }
  }

  for (int i = 0; i < NUM_BUF; i++) {
    for (int j = 0; j < N; j++) {
      assert(pop(arr[i]) == (int8_t) j);
    }
  }

  for (int i = 0; i < NUM_BUF; i++) {
    free(arr[i]);
  }
  printf("[+] Test passed!\n");
}

static void small_random_test(void) {
  printf("[*] Starring small_random test ...\n");
  srand(time(NULL));

  for (int test = 0; test < NUM_TEST; test++) {
    ringbuffer *rib = new_ringbuffer((rand() % N) + 1);

    int size = (rand() % N) + 1;

    for (int i = 0; i < size; i++) {
      rib = push(rib, i);
    }

    for (int i = 0; i < size; i++) {
      assert(pop(rib) == (int8_t) i);
    }

    free(rib);
  }
  printf("[+] Test passed!\n");
}

static void big_random_test(void) {
  printf("[*] Starring big_random test ...\n");
  srand(time(NULL));

  for (int test = 0; test < NUM_TEST; test++) {
    ringbuffer *rib     = new_ringbuffer(1);
    int8_t      counter = 0;
    int8_t      next    = 0;

    for (int oper = 0; oper < 2; oper++) {
      int si = (rand() % N) + 1;

      for (int i = 0; i < si; i++) {
        rib = push(rib, counter);
        counter++;
      }

      si = rand() % (ringbuffer_size(rib) + 1);

      for (int i = 0; i < si; i++) {
        assert(pop(rib) == next);
        next++;
      }
    }

    free(rib);
  }

  printf("[+] Test passed!\n");
}

int main(void) {
  simple_test();
  large_test();
  small_random_test();
  big_random_test();
}
