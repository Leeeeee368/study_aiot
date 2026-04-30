cmake_minimum_required(VERSION 3.10)
project(zephyr C CXX)

# Architecture detection
execute_process(
    COMMAND uname -m
    OUTPUT_VARIABLE ARCH
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
message(STATUS "Detected architecture: ${ARCH}")

# C/C++ standards
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release")
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Compiler flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wno-error=stringop-overflow")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2 -DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O0 -g -DDEBUG")

add_definitions(-D_GNU_SOURCE)
add_definitions(-D_REENTRANT)
add_definitions(-D_LINUX_)

if(ARCH STREQUAL "aarch64")
    set(HAS_RKNN ON)
    message(STATUS "RKNN NPU SDK: ENABLED (aarch64)")
    add_definitions(-DHAS_RKNN)
    link_directories(${RKNN_DIR}/lib)
else()
    set(HAS_RKNN OFF)
    message(STATUS "RKNN NPU SDK: STUB mode (${ARCH})")
endif()

# Include directories (common)
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include/smf/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/tutorial
)

# Project source files (common, backend-independent)
set(PROJECT_SOURCES_COMMON
    ${CMAKE_CURRENT_SOURCE_DIR}/include/smf/src/smf.c
    src/cmd_parser_smf.c
)

# Main executable (命令解析器示例)
add_executable(smf src/main.c ${PROJECT_SOURCES_COMMON})

# 教程示例可执行文件
add_executable(step1_flat_smf src/tutorial/step1_flat_smf.c ${PROJECT_SOURCES_COMMON})
add_executable(step2_hierarchical src/tutorial/step2_hierarchical.c ${PROJECT_SOURCES_COMMON})
add_executable(step3_event_driven src/tutorial/step3_event_driven.c ${PROJECT_SOURCES_COMMON})

# 为step3添加pthread链接库
target_link_libraries(step3_event_driven pthread)

# Print summary
message(STATUS "==========================================")
message(STATUS "OK")
message(STATUS "==========================================")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Build tests: ${BUILD_TESTS}")
message(STATUS "==========================================")
