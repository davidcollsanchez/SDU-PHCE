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

project(ex9 C CXX ASM)

# Pick ONE program: gui, dispatch, crtp, average or devices_static
set(PROGRAM gui)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

if(PROGRAM STREQUAL "gui")
    add_executable(ex9
            gui/gui.cpp
            oled/i2c_bus.cpp
            oled/ssd1306.cpp
            gui/shape.cpp
            gui/text.cpp
            gui/progress_bar.cpp
    )
    target_include_directories(ex9 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/gui ${CMAKE_CURRENT_LIST_DIR}/oled)
    target_link_libraries(ex9 hardware_i2c hardware_adc)
elseif(PROGRAM STREQUAL "dispatch")
    add_executable(ex9
            dispatch/dispatch.cpp
            oled/i2c_bus.cpp
            oled/ssd1306.cpp
            gui/shape.cpp
            gui/text.cpp
            gui/progress_bar.cpp
    )
    target_include_directories(ex9 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/gui ${CMAKE_CURRENT_LIST_DIR}/oled)
    target_link_libraries(ex9 hardware_i2c)
elseif(PROGRAM STREQUAL "crtp")
    add_executable(ex9
            crtp/crtp.cpp
            oled/i2c_bus.cpp
            oled/ssd1306.cpp
            crtp/widgets.cpp
            crtp/progress_bar.cpp
    )
    target_include_directories(ex9 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/crtp ${CMAKE_CURRENT_LIST_DIR}/oled)
    target_link_libraries(ex9 hardware_i2c)
else()
    add_executable(ex9 ${PROGRAM}.cpp)
endif()

pico_set_program_name(ex9 "ex9")
pico_set_program_version(ex9 "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(ex9 1)
pico_enable_stdio_usb(ex9 0)

target_link_libraries(ex9
        pico_stdlib)

pico_add_extra_outputs(ex9)
