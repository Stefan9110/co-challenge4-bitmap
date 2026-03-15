cmake_minimum_required(VERSION 3.10)
project(challenge4-framework C ASM)

# Check if on macOS and add -DMACOS flag
if (APPLE)
    message(STATUS "Detected macOS, adding -DMACOS flag")
    add_compile_definitions(MACOS)
    set(CMAKE_OSX_ARCHITECTURES "x86_64" CACHE INTERNAL "" FORCE)
endif ()

# Check if on ARM64 and add -arch x86_64 flag
if (CMAKE_SYSTEM_PROCESSOR STREQUAL "aarch64" OR CMAKE_SYSTEM_PROCESSOR STREQUAL "arm64")
    message(STATUS "Detected ARM64, adding -arch x86_64 flag")
    add_compile_options(-arch x86_64)
    add_link_options(-arch x86_64)
endif ()

if (WIN32)
    message(FATAL_ERROR "Windows is not supported")
endif ()

set(CMAKE_C_COMPILER clang)
set(CMAKE_ASM_COMPILER clang)
set(CMAKE_C_STANDARD 11)
set(CMAKE_ASM_STANDARD 11)
set(CMAKE_C_FLAGS "-g -gdwarf-4 -fPIE -Wall -O0 -fsanitize=address -fno-omit-frame-pointer")
set(CMAKE_ASM_FLAGS ${CMAKE_C_FLAGS})
set(CMAKE_EXE_LINKER_FLAGS "-g -fsanitize=address -fno-omit-frame-pointer")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)
add_executable(bmp-main
        src/main.c
        src/bitmap.c
        src/c4-bitmap.S
)
