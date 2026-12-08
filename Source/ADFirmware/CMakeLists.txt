cmake_minimum_required(VERSION 3.22)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

project(ADFirmware_CM7 C ASM)

set(PRJ_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(LINKER_SCRIPT ${PRJ_ROOT}/CM7/STM32H755ZITX.ld)

set(CPU_PARAMETERS
    -mcpu=cortex-m7
    -mfpu=fpv5-d16
    -mfloat-abi=hard
    -mthumb)

add_compile_options(
    ${CPU_PARAMETERS}
    -ffunction-sections
    -fdata-sections
    -fcommon
    -Wall
    -Wno-error=implicit-function-declaration
    -Wno-error=incompatible-pointer-types
    -Wno-error=return-mismatch
    $<$<CONFIG:Debug>:-O0>
    $<$<CONFIG:Debug>:-g3>
    $<$<CONFIG:Release>:-Os>
    $<$<CONFIG:Release>:-g0>)

add_compile_definitions(
    CORE_CM7
    DATA_IN_D2_SRAM
    STM32H755xx
    USE_HAL_DRIVER
    $<$<CONFIG:Debug>:DEBUG>)

set(INCLUDE_DIRS
    ${PRJ_ROOT}/CM7/Core/Application/Inc
    ${PRJ_ROOT}/CM7/Core/Configuration
    ${PRJ_ROOT}/CM7/Core/HAL/BQ25150
    ${PRJ_ROOT}/CM7/Core/HAL/BQ25180
    ${PRJ_ROOT}/CM7/Core/HAL/M24C32
    ${PRJ_ROOT}/CM7/Core/HAL/AT24CS01
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/LwIP
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/Interrupts
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/System
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/AnalogIN
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/AnalogIN/ADS9224R
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/AnalogOUT
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/GPIO
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/SPI
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/I2C
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/UART
    ${PRJ_ROOT}/CM7/Core/Drivers/Platform/Timer
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/System
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/Network
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/Charger
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/Configuration
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/Logging
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/Control
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/DPControl
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/Load
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/SamplesStream
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/ED
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/EezDib
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/FSystem
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/FSystem/littlefs
    ${PRJ_ROOT}/Drivers/STM32H7xx_HAL_Driver/Inc
    ${PRJ_ROOT}/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy
    ${PRJ_ROOT}/Drivers/CMSIS/Device/ST/STM32H7xx/Include
    ${PRJ_ROOT}/Drivers/CMSIS/Include
    ${PRJ_ROOT}/Drivers/BSP/Components/lan8742
    ${PRJ_ROOT}/Middlewares/Third_Party/FreeRTOS/Source/include
    ${PRJ_ROOT}/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2
    ${PRJ_ROOT}/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F
    ${PRJ_ROOT}/Middlewares/Third_Party/LwIP/src/include
    ${PRJ_ROOT}/Middlewares/Third_Party/LwIP/system
    ${PRJ_ROOT}/Middlewares/Third_Party/LwIP/system/arch)

file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
    ${PRJ_ROOT}/CM7/Core/*.c
    ${PRJ_ROOT}/Common/*.c
    ${PRJ_ROOT}/Drivers/STM32H7xx_HAL_Driver/Src/*.c
    ${PRJ_ROOT}/Drivers/BSP/Components/lan8742/*.c
    ${PRJ_ROOT}/Middlewares/Third_Party/FreeRTOS/Source/*.c
    ${PRJ_ROOT}/Middlewares/Third_Party/LwIP/src/*.c
    ${PRJ_ROOT}/Middlewares/Third_Party/LwIP/system/*.c)

list(REMOVE_ITEM APP_SOURCES
    ${PRJ_ROOT}/CM7/Core/Middlewares/Services/Network/lwip.c)

set(STARTUP_SOURCE ${PRJ_ROOT}/CM7/Core/Startup/startup_stm32h755zitx.s)

add_executable(${CMAKE_PROJECT_NAME} ${APP_SOURCES} ${STARTUP_SOURCE})

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${INCLUDE_DIRS})

target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    ${CPU_PARAMETERS}
    -T${LINKER_SCRIPT}
    --specs=nano.specs
    --specs=nosys.specs
    -u_printf_float
    -u_scanf_float
    -Wl,--gc-sections
    -Wl,--start-group -lc -lm -Wl,--end-group
    -Wl,--print-memory-usage
    -Wl,-Map=${CMAKE_PROJECT_NAME}.map)

set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES
    LINK_DEPENDS ${LINKER_SCRIPT})

add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${CMAKE_PROJECT_NAME}>)

add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${CMAKE_PROJECT_NAME}> ${CMAKE_PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${CMAKE_PROJECT_NAME}> ${CMAKE_PROJECT_NAME}.bin)
