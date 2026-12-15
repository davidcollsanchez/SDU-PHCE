# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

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
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(ex10 C CXX ASM)

# Pick ONE program: logging, errors, watchdog, checked or adc_guard
set(PROGRAM logging)

if(PROGRAM STREQUAL "errors")
    set(PICO_CXX_ENABLE_EXCEPTIONS 1)
endif()

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

if(PROGRAM STREQUAL "logging")
    add_executable(ex10
            logging/logging.cpp
            sensor/i2c_bus.cpp
            sensor/shtc3.cpp
    )
    target_include_directories(ex10 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/logging ${CMAKE_CURRENT_LIST_DIR}/sensor)
    target_link_libraries(ex10 hardware_i2c)
elseif(PROGRAM STREQUAL "errors")
    add_executable(ex10
            errors/errors.cpp
            sensor/i2c_bus.cpp
            sensor/shtc3.cpp
    )
    target_include_directories(ex10 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/errors ${CMAKE_CURRENT_LIST_DIR}/sensor)
    target_link_libraries(ex10 hardware_i2c)
elseif(PROGRAM STREQUAL "watchdog")
    add_executable(ex10
            watchdog/watchdog.cpp
            sensor/i2c_bus.cpp
            sensor/shtc3.cpp
    )
    target_include_directories(ex10 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/watchdog ${CMAKE_CURRENT_LIST_DIR}/sensor)
    target_link_libraries(ex10 hardware_i2c hardware_watchdog)
elseif(PROGRAM STREQUAL "checked")
    add_executable(ex10 checked.cpp)
    target_include_directories(ex10 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/errors)
else()
    add_executable(ex10 adc_guard.cpp)
    target_link_libraries(ex10 hardware_adc)
endif()

pico_set_program_name(ex10 "ex10")
pico_set_program_version(ex10 "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(ex10 1)
pico_enable_stdio_usb(ex10 0)

target_link_libraries(ex10
        pico_stdlib)

pico_add_extra_outputs(ex10)
