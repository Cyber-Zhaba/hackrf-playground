cmake_minimum_required(VERSION 3.20)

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
target_compile_options(p1-version PRIVATE -Wall -Wextra -Wpedantic -Werror -Wconversion)

add_executable(meter src/p1/meter.c)
target_link_libraries(meter PRIVATE hackrf_static)

