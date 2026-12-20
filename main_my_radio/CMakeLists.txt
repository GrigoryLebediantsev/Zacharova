cmake_minimum_required(VERSION 3.18)

# Полный ARM GNU Toolchain для микроконтроллера:
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
file(GLOB ARM_COMPILERS "/Applications/ArmGNUToolchain/*/arm-none-eabi/bin/arm-none-eabi-gcc")
list(SORT ARM_COMPILERS COMPARE NATURAL ORDER DESCENDING)
find_program(ARM_GCC_IN_PATH arm-none-eabi-gcc)
if(ARM_GCC_IN_PATH)
    list(APPEND ARM_COMPILERS "${ARM_GCC_IN_PATH}")
endif()
foreach(ARM_GCC IN LISTS ARM_COMPILERS)
    get_filename_component(ARM_BIN_DIR "${ARM_GCC}" DIRECTORY)
    execute_process(COMMAND "${ARM_GCC}" -print-file-name=libc.a
        OUTPUT_VARIABLE ARM_LIBC OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    if(EXISTS "${ARM_LIBC}" AND EXISTS "${ARM_BIN_DIR}/arm-none-eabi-objcopy"
       AND EXISTS "${ARM_BIN_DIR}/arm-none-eabi-size")
        set(ARM_TOOLCHAIN_DIR "${ARM_BIN_DIR}")
        break()
    endif()
endforeach()
if(NOT ARM_TOOLCHAIN_DIR)
    message(FATAL_ERROR "Установите полный ARM GNU Toolchain с библиотекой newlib; инструкция в README")
endif()
set(CMAKE_C_COMPILER "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-gcc" CACHE FILEPATH "Компилятор C" FORCE)
project(main_my_radio LANGUAGES C)

# Исходники libopencm3 и отдельная рабочая копия для GNU Make
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(libopencm3
    URL https://codeload.github.com/libopencm3/libopencm3/tar.gz/2da12dc96e0b9e42a3332348dd9b02a0a17981f8
    URL_HASH SHA256=b1003f8b08bc722855e756141b02c7648178142928ace844e72911596770a21d
)
FetchContent_MakeAvailable(libopencm3)

set(LOCM3 "${CMAKE_CURRENT_BINARY_DIR}/libopencm3")
set(TOOLCHAIN_STAMP "${LOCM3}/.toolchain")
if(EXISTS "${TOOLCHAIN_STAMP}")
    file(READ "${TOOLCHAIN_STAMP}" PREVIOUS_TOOLCHAIN)
    if(NOT PREVIOUS_TOOLCHAIN STREQUAL ARM_TOOLCHAIN_DIR)
        file(REMOVE_RECURSE "${LOCM3}")
    endif()
endif()
file(COPY "${libopencm3_SOURCE_DIR}/" DESTINATION "${LOCM3}"
    PATTERN "*.o" EXCLUDE PATTERN "*.a" EXCLUDE PATTERN "*.d" EXCLUDE
    PATTERN ".stamp_failure_*" EXCLUDE
)
file(WRITE "${TOOLCHAIN_STAMP}" "${ARM_TOOLCHAIN_DIR}")
set(OPENCM3_LIBRARY "${LOCM3}/lib/libopencm3_stm32f4.a")
find_program(GNU_MAKE NAMES gmake make REQUIRED)
add_custom_target(opencm3
    COMMAND "${GNU_MAKE}" -C "${LOCM3}" "PREFIX=${ARM_TOOLCHAIN_DIR}/arm-none-eabi-" TARGETS=stm32/f4
    BYPRODUCTS "${OPENCM3_LIBRARY}"
    VERBATIM
)

# Скрипт размещения прошивки во Flash и RAM:
set(LINKER_SCRIPT "${CMAKE_CURRENT_BINARY_DIR}/linker.ld")
add_custom_command(
    OUTPUT "${LINKER_SCRIPT}"
    COMMAND "${CMAKE_C_COMPILER}" -x assembler-with-cpp -P -E
        -D_ROM=1024K -D_RAM=128K -D_CCM=64K -D_CCM_OFF=0x10000000
        -D_ROM_OFF=0x08000000 -D_RAM_OFF=0x20000000
        "${LOCM3}/ld/linker.ld.S" -o "${LINKER_SCRIPT}"
    DEPENDS "${LOCM3}/ld/linker.ld.S"
    VERBATIM
)
add_custom_target(linker_script DEPENDS "${LINKER_SCRIPT}")

# Сборка прошивки и файла HEX:
add_executable(firmware
    src/main.c
    src/led.c
    src/nrf24.c
    src/sensor_frame.c
    src/systick.c
    src/uart.c
)
add_dependencies(firmware linker_script opencm3)
set_target_properties(firmware PROPERTIES
    SUFFIX .elf
    C_STANDARD 11
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO
)
target_include_directories(firmware PRIVATE "${LOCM3}/include")
target_compile_definitions(firmware PRIVATE STM32F4 STM32F4CCM STM32F407VGT6)
target_compile_options(firmware PRIVATE
    -Os -Wall -Wextra -ffunction-sections -fdata-sections -fno-common
    -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
)
target_link_options(firmware PRIVATE
    -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
    -nostartfiles -specs=nano.specs -specs=nosys.specs
    "-T${LINKER_SCRIPT}" -Wl,--gc-sections
)
target_link_libraries(firmware PRIVATE "${OPENCM3_LIBRARY}")
set(ARM_OBJCOPY "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-objcopy")
set(ARM_SIZE "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-size")
add_custom_command(TARGET firmware POST_BUILD
    COMMAND "${ARM_OBJCOPY}" -O ihex "$<TARGET_FILE:firmware>" "${CMAKE_CURRENT_BINARY_DIR}/firmware.hex"
    COMMAND "${ARM_SIZE}" "$<TARGET_FILE:firmware>"
    VERBATIM
)

# Запись и проверка прошивки через ST-LINK:
find_program(OPENOCD openocd)
set(STLINK_SERIAL "" CACHE STRING "Серийный номер ST-LINK")
if(OPENOCD)
    set(OPENOCD_SERIAL_ARGS)
    if(STLINK_SERIAL)
        list(APPEND OPENOCD_SERIAL_ARGS -c "adapter serial ${STLINK_SERIAL}")
    endif()
    add_custom_target(flash
        COMMAND "${OPENOCD}" -f interface/stlink.cfg -f target/stm32f4x.cfg
            ${OPENOCD_SERIAL_ARGS} -c "program $<TARGET_FILE:firmware> verify reset exit"
        DEPENDS firmware
        VERBATIM
    )
endif()
