cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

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

set(PICO_BOARD pico2_w CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(security_alarm C CXX ASM)

set(PICO_CXX_ENABLE_EXCEPTIONS 1)

pico_sdk_init()

add_executable(security_alarm
    security_alarm.cpp
    microblue.cpp
    microblue_protocol.cpp
)

pico_set_program_name(security_alarm "security_alarm")
pico_set_program_version(security_alarm "0.1")

target_include_directories(security_alarm PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

target_compile_definitions(security_alarm PRIVATE
    COMMANDER_DIAGNOSTICS=1
    CYW43_LWIP=0
    PICO_STDIO_USB_STDOUT_TIMEOUT_US=0
    PICO_STDIO_DEADLOCK_TIMEOUT_MS=0
)

target_link_libraries(security_alarm PRIVATE
    pico_stdlib
    hardware_adc
    hardware_pwm
    pico_btstack_ble
    pico_btstack_cyw43
    pico_cyw43_arch_poll
)

pico_btstack_make_gatt_header(
    security_alarm PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/microblue_profile.gatt"
)

pico_enable_stdio_usb(security_alarm 1)
pico_enable_stdio_uart(security_alarm 0)

pico_add_extra_outputs(security_alarm)