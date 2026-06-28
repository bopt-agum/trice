cmake_minimum_required(VERSION 3.21)

# Build this example for Raspberry Pi Pico 2 (RP2350A) by default.
set(PICO_BOARD pico2 CACHE STRING "Pico SDK board")
set(PICO_PLATFORM rp2350 CACHE STRING "Pico SDK platform")

# -------------------------------------------------
# SDK location – now a normal CMake cache variable
# -------------------------------------------------
set(PICO_SDK_PATH "" CACHE PATH "Path to the pico‑sdk checkout")

if(PICO_SDK_PATH STREQUAL "")
    message(FATAL_ERROR "PICO_SDK_PATH is not set. Please point it to your pico-sdk checkout.")
endif()

include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(pico2_rp2350a_trice_example C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

pico_sdk_init()

# -----------------------------------------------------------------
# (rest of the file unchanged – only the SDK handling moved above)
# -----------------------------------------------------------------
file(GLOB TRICE_C_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_LIST_DIR}/../../src/*.c"
)

add_executable(pico2_rp2350a_trice_example
  main.c
  ${TRICE_C_SOURCES}
)

target_include_directories(pico2_rp2350a_trice_example PRIVATE
  "${CMAKE_CURRENT_LIST_DIR}"
  "${CMAKE_CURRENT_LIST_DIR}/../../src"
)

target_link_libraries(pico2_rp2350a_trice_example
  pico_stdlib
)

pico_enable_stdio_usb(pico2_rp2350a_trice_example 0)
pico_enable_stdio_uart(pico2_rp2350a_trice_example 0)

pico_add_extra_outputs(pico2_rp2350a_trice_example)
