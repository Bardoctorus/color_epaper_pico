cmake_minimum_required(VERSION 3.13)

# Project
project(pico2_epd5in65f C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Pico SDK
if (NOT DEFINED ENV{PICO_SDK_PATH})
	message(FATAL_ERROR "PICO_SDK_PATH not set. Please export PICO_SDK_PATH to your Pico SDK checkout.")
endif()
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

pico_sdk_init()

add_subdirectory(src)


