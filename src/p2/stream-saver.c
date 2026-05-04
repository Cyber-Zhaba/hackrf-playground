#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../hackrf/hackrf.h"
#include "ringbuffer.h"

#define BUFFER_SIZE    (10 * 1024 * 1024)
#define RECORD_SECONDS 5
#define FREQ           433000000
#define SAMPLE_RATE    10000000
#define LNA_GAIN       16
#define VGA_GAIN       20

_Atomic int  do_exit = 0;
ringbuffer  *rib     = NULL;
static FILE *outfile = NULL;

static void signal_handler(int sig) {
  (void) sig;
  atomic_store(&do_exit, 1);
}

static int rx_callback(hackrf_transfer *transfer) {
  int len   = transfer->valid_length;
  int avail = ringbuffer_available_to_write(rib);

  while (avail < len) {
    usleep(1000);
    avail = ringbuffer_available_to_write(rib);
    if (atomic_load(&do_exit)) {
      return 1;
    }
  }

  int     write_avail = 0;
  int8_t *dst         = ringbuffer_write_ptr(rib, &write_avail);

  if (dst == NULL || write_avail < len) {
    return 0;
  }

  memcpy(dst, transfer->buffer, len);
  ringbuffer_advance_write(rib, len);

  return 0;
}

static void *thread_out(void *arg) {
  (void) arg;
  while (!atomic_load(&do_exit)) {
    int avail = ringbuffer_available_to_read(rib);
    if (avail > 0) {
      int           read_len = 0;
      const int8_t *ptr      = ringbuffer_read_ptr(rib, &read_len);
      if (read_len > 0) {
        if (fwrite(ptr, 1, read_len, outfile) == read_len) {
          ringbuffer_advance_read(rib, read_len);
        }
      }
    }
  }

  int avail = ringbuffer_available_to_read(rib);
  while (avail > 0) {
    int           read_len = 0;
    const int8_t *ptr      = ringbuffer_read_ptr(rib, &read_len);
    if (read_len > 0) {
      if (fwrite(ptr, 1, read_len, outfile) == read_len) {
        ringbuffer_advance_read(rib, read_len);
      }
      avail -= read_len;
    }
  }

  return NULL;
}

static void *thread_timer(void *arg) {
  (void) arg;
  sleep(RECORD_SECONDS);
  atomic_store(&do_exit, 1);
  return NULL;
}

int main() {
  hackrf_device *device = NULL;
  int            result;

  (void) signal(SIGINT, signal_handler);

  outfile = fopen("capture.bin", "wb");
  if (!outfile) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  rib = new_ringbuffer(BUFFER_SIZE);

  result = hackrf_init();
  if (result != HACKRF_SUCCESS) {
    printf("hackrf_init() failed: %s (%d)\n", hackrf_error_name(result), result);
    return EXIT_FAILURE;
  }

  result = hackrf_open(&device);
  if (result != HACKRF_SUCCESS) {
    printf("hackrf_open() failed: %s (%d)\n", hackrf_error_name(result), result);
    hackrf_exit();
    return EXIT_FAILURE;
  }

  hackrf_set_freq(device, FREQ);
  hackrf_set_sample_rate(device, SAMPLE_RATE);
  hackrf_set_lna_gain(device, LNA_GAIN);
  hackrf_set_vga_gain(device, VGA_GAIN);

  result = hackrf_start_rx(device, rx_callback, NULL);
  if (result != HACKRF_SUCCESS) {
    printf("hackrf_start_rx() failed: %s (%d)\n", hackrf_error_name(result), result);
    hackrf_close(device);
    hackrf_exit();
    return EXIT_FAILURE;
  }

  pthread_t tid_out;
  pthread_t tid_timer;
  pthread_create(&tid_out, NULL, thread_out, NULL);
  pthread_create(&tid_timer, NULL, thread_timer, NULL);

  pthread_join(tid_out, NULL);
  pthread_join(tid_timer, NULL);

  hackrf_stop_rx(device);
  hackrf_close(device);
  hackrf_exit();

  free(rib);

  if (outfile != NULL) {
    if (fclose(outfile) != 0) {
      perror("fclose");
    }
  }

  return EXIT_SUCCESS;
}
