cmake_minimum_required(VERSION 3.20)

project(HackRF_Custom_Build C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBUSB REQUIRED libusb-1.0)

add_library(hackrf_static STATIC src/hackrf/hackrf.c)

target_include_directories(hackrf_static PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${LIBUSB_INCLUDE_DIRS}
)

set_target_properties(hackrf_static PROPERTIES OUTPUT_NAME "hackrf")
