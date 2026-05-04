cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(HackRF_Custom_Build C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# HackRF Lib
## Look for libusb package
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBUSB REQUIRED IMPORTED_TARGET libusb-1.0)

## Create static target
add_library(hackrf_static STATIC src/hackrf/hackrf.c)
set_target_properties(hackrf_static PROPERTIES OUTPUT_NAME "hackrf")

target_include_directories(hackrf_static PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/src/hackrf
)

target_link_libraries(hackrf_static PUBLIC PkgConfig::LIBUSB)

# Projects
## P1
add_executable(p1-version src/p1/version.c)
target_link_libraries(p1-version PRIVATE hackrf_static)
target_compile_options(p1-version PRIVATE
  -Wall -Wextra -Wpedantic -Werror -Wconversion
)

add_executable(meter src/p1/meter.c)
target_link_libraries(meter PRIVATE hackrf_static)

## P2
add_executable(stream-saver src/p2/stream-saver.c src/p2/ringbuffer.c)
target_link_libraries(stream-saver PRIVATE hackrf_static)
target_include_directories(stream-saver PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/src/p2
)

add_executable(test-ringbuffer src/p2/test-ringbuffer.c src/p2/ringbuffer.c)
target_link_libraries(test-ringbuffer PRIVATE hackrf_static)
target_include_directories(test-ringbuffer PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/src/p2
)
target_compile_options(test-ringbuffer PRIVATE
  -Wall -Wextra -Wpedantic -Werror -fsanitize=address
)
target_link_options(test-ringbuffer PRIVATE -fsanitize=address)

