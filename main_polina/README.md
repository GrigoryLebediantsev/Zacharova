# main_polina

Плата: **STM32F3DISCOVERY**. Принимает данные датчика LSM303 и отправляет их по USART1: TX — PC4.

UART настроен на 9600 бод, 8N1. Каждый кадр содержит шесть значений `int16_t`
в порядке `ax, ay, az, mx, my, mz` и CRC-16/CCITT-FALSE по 12 байтам показаний.
Кадр начинается с двух байтов `AA 55`, затем идут показания и CRC. Числа и CRC
записаны младшим байтом вперёд.

## Исходный код

- `src/main.c` — запуск платы, считывание показаний и отправка кадров.
- `src/lsm303.c` — настройка I2C и датчика, чтение ускорения и магнитного поля.
- `src/sensor_frame.c` — упаковка показаний в кадр UART со стартовыми байтами и CRC.
- `src/uart.c` — настройка USART1 и отправка байтов.
- `src/systick.c` и `src/led.c` — задержки и индикация на плате.

## Подготовка

Нужны CMake, ARM GNU Toolchain (`arm-none-eabi-gcc`, `arm-none-eabi-objcopy`),
GNU Make, Python 3 и OpenOCD. На macOS инструменты
можно установить через Homebrew:

```sh
brew install cmake open-ocd
brew install --cask gcc-arm-embedded
```

CMake автоматически находит полный ARM GNU Toolchain. При первой настройке
нового каталога сборки CMake скачивает фиксированную версию libopencm3 с GitHub
в `build/_deps` и проверяет SHA-256 архива. Для этого нужен доступ к интернету.
Библиотека собирается вместе с прошивкой. Для сборки нужны GNU Make и Python 3.

Если исходники библиотеки уже есть на компьютере, можно собрать проект без сети.
При настройке укажите путь к ним, например
`cmake -S . -B build -DFETCHCONTENT_SOURCE_DIR_LIBOPENCM3="$PWD/libopencm3"`.

## Сборка и прошивка

Команды выполняются из этой папки. Подключите плату через ST-LINK:

```sh
cmake -S . -B build
cmake --build build
cmake --build build --target flash
```

Если папка `build` была настроена со старым компилятором, один раз выполните
`cmake --fresh -S . -B build`, а затем повторите сборку.

Сборка создаёт `build/firmware.elf` и `build/firmware.hex`. Цель `flash` записывает
ELF, проверяет запись и перезапускает плату. Подключите только нужный ST-LINK или
укажите его серийный номер при настройке: `cmake -S . -B build -DSTLINK_SERIAL=номер`.

Эту папку можно открыть в IDE как CMake-проект; выбрать для сборки цель `firmware`,
а для прошивки — `flash`. OpenOCD должен быть установлен до настройки CMake.
