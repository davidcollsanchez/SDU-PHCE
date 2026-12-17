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

project(ex11 C CXX ASM)

# Pick ONE program: tasks, rpc, dual_gui, lambdas or functor
set(PROGRAM tasks)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

if(PROGRAM STREQUAL "tasks")
    add_executable(ex11
            tasks/tasks.cpp
            sensor/i2c_bus.cpp
            sensor/shtc3.cpp
    )
    target_include_directories(ex11 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/sensor)
    target_link_libraries(ex11 hardware_i2c)
elseif(PROGRAM STREQUAL "rpc")
    add_executable(ex11
            rpc/rpc.cpp
            rpc/core_rpc.cpp
    )
    target_include_directories(ex11 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/rpc)
    target_link_libraries(ex11 pico_multicore)
elseif(PROGRAM STREQUAL "dual_gui")
    add_executable(ex11
            dual_gui/dual_gui.cpp
            sensor/i2c_bus.cpp
            sensor/shtc3.cpp
            oled/ssd1306.cpp
            gui/shape.cpp
            gui/text.cpp
            gui/progress_bar.cpp
    )
    target_include_directories(ex11 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/sensor
            ${CMAKE_CURRENT_LIST_DIR}/oled ${CMAKE_CURRENT_LIST_DIR}/gui)
    target_link_libraries(ex11 hardware_i2c hardware_adc pico_multicore)
elseif(PROGRAM STREQUAL "lambdas")
    add_executable(ex11
            lambdas/lambdas.cpp
            lambdas/click_handler.cpp
            lambdas/led.cpp
            lambdas/rgb_led.cpp
            sensor/i2c_bus.cpp
            oled/ssd1306.cpp
    )
    target_include_directories(ex11 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/lambdas
            ${CMAKE_CURRENT_LIST_DIR}/sensor ${CMAKE_CURRENT_LIST_DIR}/oled)
    target_link_libraries(ex11 hardware_i2c pico_status_led)
    target_compile_definitions(ex11 PRIVATE PICO_DEFAULT_WS2812_PIN=6)
else()
    add_executable(ex11 functor.cpp)
endif()

pico_set_program_name(ex11 "ex11")
pico_set_program_version(ex11 "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(ex11 1)
pico_enable_stdio_usb(ex11 0)

target_link_libraries(ex11
        pico_stdlib)

pico_add_extra_outputs(ex11)
