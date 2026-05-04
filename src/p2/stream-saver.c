#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../hackrf/hackrf.h"
#include "ringbuffer.h"

_Atomic int do_exit = 0;
ringbuffer *rib     = new_ringbuffer(4);

static void signal_handler(int sig) { atomic_store(&do_exit, 1); }

static int rx_callback(hackrf_transfer *transfer) {
  // Process received samples in transfer->buffer

  // buffer contains I1 Q1 I2 Q2
  // синфазная и квадратурные составляющие сигнала
  // s(t) = A_1(t)cos(w_0t) - A_2(t)sin(w_0t)
  //               I               Q

  for (int i = 0; i < transfer->valid_length; i += 2) {
    int I = transfer->buffer[i];
    int Q = transfer->buffer[i + 1];
    rib   = push(rib, I);
    rib   = push(rib, Q);
  }

  if (atomic_load(&do_exit)) {
    return 1; // Stop transfers
  }
  return 0;
}

static void *thread_out(void *arg) {
  while (!atomic_load(&do_exit)) {
    if (rib->size > 0) {
      int8_t val = pop(rib);
    }
  }
  return NULL;
}

int main() {
  hackrf_device *device = NULL;
  int            result;

  signal(SIGINT, signal_handler);

  // Initialize library
  result = hackrf_init();
  if (result != HACKRF_SUCCESS) {
    printf("hackrf_init() failed: %s (%d)\n", hackrf_error_name(result), result);
    return EXIT_FAILURE;
  }

  // Open device
  result = hackrf_open(&device);
  if (result != HACKRF_SUCCESS) {
    printf("hackrf_open() failed: %s (%d)\n", hackrf_error_name(result), result);
    hackrf_exit();
    return EXIT_FAILURE;
  }

  // Configure device
  hackrf_set_freq(device, 433000000);       // 433 MHz
  hackrf_set_sample_rate(device, 10000000); // 10 MHz
  hackrf_set_lna_gain(device, 16);          // 16 dB
  hackrf_set_vga_gain(device, 20);          // 20 dB

  // Start receiving
  result = hackrf_start_rx(device, rx_callback, NULL);
  if (result != HACKRF_SUCCESS) {
    printf("hackrf_start_rx() failed: %s (%d)\n", hackrf_error_name(result), result);
    hackrf_close(device);
    hackrf_exit();
    return EXIT_FAILURE;
  }

  // Wait until Ctrl-C is pressed
  while (!atomic_load(&do_exit)) {
    sleep(1);
  }

  // Stop receiving
  hackrf_stop_rx(device);

  // Close device and exit library
  hackrf_close(device);
  hackrf_exit();

  return EXIT_SUCCESS;
}
