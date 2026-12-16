cmake_minimum_required(VERSION 3.20)

# Load ARM GCC cross-compilation toolchain before project()
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi.cmake")

project(MH22xx_Template C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# SDK root (SDK RELEASE/)
get_filename_component(SDK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
get_filename_component(TEMPLATE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

# MCU architecture flags (Cortex-M3)
set(MCU_FLAGS
    -mcpu=cortex-m3
    -mthumb
)

set(LINKER_SCRIPT "${SDK_ROOT}/Libraries/Device/MH22xx/Source/startup/gcc/mh22xx_flash.ld")

# Sources
file(GLOB FWLIB_SOURCES "${SDK_ROOT}/Libraries/MH22xxLib/src/*.c")

set(SOURCES
    "${TEMPLATE_ROOT}/src/main.c"
    "${TEMPLATE_ROOT}/src/mh22xx_it.c"
    "${SDK_ROOT}/BSP/bsp_delay.c"
    "${SDK_ROOT}/Libraries/Device/MH22xx/Source/system_mh22xx.c"
    "${SDK_ROOT}/Libraries/Device/MH22xx/Source/startup/gcc/startup_mh22xx_gcc.s"
    ${FWLIB_SOURCES}
)

add_executable(${PROJECT_NAME}.elf ${SOURCES})

target_include_directories(${PROJECT_NAME}.elf PRIVATE
    "${TEMPLATE_ROOT}/inc"
    "${SDK_ROOT}/BSP"
    "${SDK_ROOT}/Libraries/CMSIS/Include"
    "${SDK_ROOT}/Libraries/Device/MH22xx/Include"
    "${SDK_ROOT}/Libraries/MH22xxLib/inc"
)

target_compile_definitions(${PROJECT_NAME}.elf PRIVATE
    MH22XX_USE_STDPERIPH
    ARM_MATH_CM3
)

target_compile_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -Wall
    -Wextra
    -fdata-sections
    -ffunction-sections
    $<$<CONFIG:Debug>:-Og -g3>
    $<$<CONFIG:Release>:-O2>
)

target_link_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    "-T${LINKER_SCRIPT}"
    --specs=nano.specs
    --specs=nosys.specs
    -u _printf_float
    "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map,--cref"
    -Wl,--gc-sections
    -Wl,--print-memory-usage
)

target_link_libraries(${PROJECT_NAME}.elf PRIVATE c m nosys)

# Generate .hex, .bin and print size after build
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}.elf> "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.hex"
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.bin"
    COMMAND ${CMAKE_SIZE}              $<TARGET_FILE:${PROJECT_NAME}.elf>
    COMMENT "Generating HEX/BIN and printing size..."
)
