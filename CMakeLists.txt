cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()

set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)

set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)

if(EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================

# Select Raspberry Pi Pico 2 W
set(PICO_BOARD pico2_w CACHE STRING "Board type")

# Import Raspberry Pi Pico SDK
include(pico_sdk_import.cmake)

# Project name
project(FinalProject C CXX ASM)

# Initialize Raspberry Pi Pico SDK
pico_sdk_init()

# Add C++ source file
add_executable(FinalProject
    FinalProject.cpp
)

# Program information
pico_set_program_name(FinalProject "FinalProject")
pico_set_program_version(FinalProject "0.1")

# Enable USB serial monitor communication
pico_enable_stdio_usb(FinalProject 1)

# Disable UART to prevent GPIO conflicts
pico_enable_stdio_uart(FinalProject 0)

# Required libraries
target_link_libraries(FinalProject
    pico_stdlib
)

# Include project directory
target_include_directories(FinalProject PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

# Generate UF2, ELF and BIN files
pico_add_extra_outputs(FinalProject)