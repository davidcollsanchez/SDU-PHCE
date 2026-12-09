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

project(ex7 C CXX ASM)

# Pick ONE program: fraction, fraction_unary, catfact or webserver
set(PROGRAM fraction)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

if(PROGRAM STREQUAL "catfact")
    add_executable(ex7 catfact/catfact.cpp catfact/example_http_client_util.c)
    target_include_directories(ex7 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/catfact)
    target_link_libraries(ex7
            pico_cyw43_arch_lwip_threadsafe_background
            pico_lwip_http
            pico_lwip_mbedtls
            pico_mbedtls
    )
    include(${CMAKE_CURRENT_LIST_DIR}/wifi.cmake)
    target_compile_definitions(ex7 PRIVATE
            WIFI_SSID="${WIFI_SSID}"
            WIFI_PASSWORD="${WIFI_PASSWORD}"
    )
elseif(PROGRAM STREQUAL "webserver")
    add_executable(ex7 webserver/webserver.cpp webserver/Connection.cpp)
    target_include_directories(ex7 PRIVATE ${CMAKE_CURRENT_LIST_DIR}/webserver)
    target_link_libraries(ex7
            pico_cyw43_arch_lwip_threadsafe_background
            pico_lwip_http
            pico_lwip_mdns
            pico_httpd_content
            hardware_adc
    )
    pico_add_library(pico_httpd_content NOFLAG)
    pico_set_lwip_httpd_content(pico_httpd_content INTERFACE
            ${CMAKE_CURRENT_LIST_DIR}/webserver/content/404.html
            ${CMAKE_CURRENT_LIST_DIR}/webserver/content/index.shtml
    )
    include(${CMAKE_CURRENT_LIST_DIR}/wifi.cmake)
    target_compile_definitions(ex7 PRIVATE
            AP_SSID="${AP_SSID}"
            AP_PASSWORD="${AP_PASSWORD}"
    )
    target_sources(ex7 PRIVATE
            ${PICO_SDK_PATH}/lib/btstack/3rd-party/lwip/dhcp-server/dhserver.c
    )
    target_include_directories(ex7 PRIVATE
            ${PICO_SDK_PATH}/lib/btstack/3rd-party/lwip/dhcp-server
    )
else()
    add_executable(ex7 ${PROGRAM}.cpp)
endif()

pico_set_program_name(ex7 "ex7")
pico_set_program_version(ex7 "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(ex7 1)
pico_enable_stdio_usb(ex7 0)

target_link_libraries(ex7
        pico_stdlib)

pico_add_extra_outputs(ex7)
