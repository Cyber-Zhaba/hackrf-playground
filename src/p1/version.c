#include <stdio.h>
#include <stdlib.h>

#include "../hackrf/hackrf.h"

int main() {
    // Library Initialization
    int result = hackrf_init();
    if (result != HACKRF_SUCCESS) {
        fprintf(stderr, "hackrf_init() failed: %s (%d)\n", hackrf_error_name(result), result);
        return EXIT_FAILURE;
    }

    // Open first available device
    // source
    // https://deepwiki.com/greatscottgadgets/hackrf/4.1-libhackrf-library#:~:text=Opening%20the%20first%20available%20device%3A
    hackrf_device *device = NULL;
    result                = hackrf_open(&device);

    // Get board ID
    uint8_t board_id = BOARD_ID_UNDETECTED;
    hackrf_board_id_read(device, &board_id);
    printf("Board ID: %s\n", hackrf_board_id_name(board_id));

    // Get firmware version
    char version[255 + 1];
    hackrf_version_string_read(device, version, sizeof(version) - 1);

    // Get USB API version
    uint16_t usb_version;
    hackrf_usb_api_version_read(device, &usb_version);
    printf("Firmware Version: %s (API:%x.%02x)\n", version, (usb_version >> 8) & 0xFF,
           usb_version & 0xFF);

    // Cleanup
    hackrf_exit();

    return EXIT_SUCCESS;
}
