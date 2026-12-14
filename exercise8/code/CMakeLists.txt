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

project(ex8 C CXX ASM)

# Pick ONE program: sensors, climate, climate_display, devices or thermostat
set(PROGRAM sensors)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

if(PROGRAM STREQUAL "sensors")
    add_executable(ex8
            sensors/sensors.cpp
            sensors/adc_sensor.cpp
            sensors/analog_sensors.cpp
            sensors/button.cpp
    )
    target_link_libraries(ex8 hardware_adc)
elseif(PROGRAM STREQUAL "climate")
    add_executable(ex8
            climate/climate.cpp
            climate/i2c_bus.cpp
            climate/shtc3.cpp
    )
    target_link_libraries(ex8 hardware_i2c)
elseif(PROGRAM STREQUAL "climate_display")
    add_executable(ex8
            climate_display/climate_display.cpp
            climate_display/ssd1306.cpp
            climate/i2c_bus.cpp
            climate/shtc3.cpp
    )
    target_include_directories(ex8 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/climate)
    target_link_libraries(ex8 hardware_i2c)
else()
    add_executable(ex8 ${PROGRAM}.cpp)
endif()

pico_set_program_name(ex8 "ex8")
pico_set_program_version(ex8 "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(ex8 1)
pico_enable_stdio_usb(ex8 0)

target_link_libraries(ex8
        pico_stdlib)

pico_add_extra_outputs(ex8)
