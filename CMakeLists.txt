message(CHECK_START "\tSources")


# Название прошивки определяется названием проекта (определено в основном сценарии cmake)
add_executable(${CMAKE_PROJECT_NAME}
    main.c
)

target_include_directories(${CMAKE_PROJECT_NAME}
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# nano.specs - облегчённая newlib (snprintf для вывода по UART занимает меньше места)
# Map-файл помогает смотреть расход Flash/RAM (у F303VC: 256 КБ Flash, 40 КБ SRAM)
target_link_options(${CMAKE_PROJECT_NAME}
    PRIVATE
    -specs=nano.specs
    -specs=nosys.specs
    -Wl,-Map=${CMAKE_BINARY_DIR}/firmware.map
)

# Папки библиотек должны включаться в основной сценарии заранее
# Цель libopencm3 должна давать -DSTM32F3, -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard
# и линкер-скрипт для stm32f303vct6 (генерируется по DEVICE)
target_link_libraries(${CMAKE_PROJECT_NAME}
    PRIVATE
    libopencm3
)

set_target_properties(${CMAKE_PROJECT_NAME}
    PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED YES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

# Копирование готовой прошивки в папку сборки проекта для отладчика cortex-debug
add_custom_command(TARGET ${CMAKE_PROJECT_NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
            $<TARGET_FILE:${CMAKE_PROJECT_NAME}> ${CMAKE_BINARY_DIR}/firmware
)

# Дистрибьюция: листинг, bin/hex для прошивки через ST-LINK, размер прошивки
add_custom_command(TARGET ${CMAKE_PROJECT_NAME}
    POST_BUILD
    COMMAND arm-none-eabi-objdump -D ${CMAKE_BINARY_DIR}/firmware > ${CMAKE_BINARY_DIR}/firmware.lst
    COMMAND arm-none-eabi-objcopy -O binary ${CMAKE_BINARY_DIR}/firmware ${CMAKE_BINARY_DIR}/firmware.bin
    COMMAND arm-none-eabi-objcopy -O ihex   ${CMAKE_BINARY_DIR}/firmware ${CMAKE_BINARY_DIR}/firmware.hex
    COMMAND arm-none-eabi-size ${CMAKE_BINARY_DIR}/firmware
)


message(CHECK_PASS "Done")