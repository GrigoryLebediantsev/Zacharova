# main_my_radio

Плата **STM32F4DISCOVERY** принимает двоичные кадры по USART2 (RX — PA3) и отправляет
показания через nRF24L01 по SPI2.

UART настроен на 115200 бод, 8N1. Кадр содержит шесть значений `int16_t` в порядке
`ax, ay, az, mx, my, mz` и CRC-16/CCITT-FALSE по 12 байтам показаний. Числа и CRC
записаны младшим байтом вперёд. Эти 14 байт кодируются COBS и завершаются `0x00`.

## Подготовка

Нужны CMake, ARM GNU Toolchain (`arm-none-eabi-gcc`, `arm-none-eabi-g++`,
`arm-none-eabi-objcopy`), GNU Make, Python 3 и OpenOCD. На macOS инструменты
можно установить через Homebrew:

```sh
brew install cmake open-ocd
brew install --cask gcc-arm-embedded
```

CMake автоматически находит полный ARM GNU Toolchain. libopencm3 находится в папке
проекта и собирается автоматически вместе с прошивкой.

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

Радиомодуль: SCK — PB13, MISO — PB14, MOSI — PB15, CSN — PC0, CE — PC1,
питание — 3,3 В, GND — общий.

Для второго nRF24L01 задайте режим приёма на pipe 0, адрес `E7 E7 E7 E7 E7`,
канал 76, скорость 1 Мбит/с, двухбайтовый CRC, Auto ACK и фиксированную длину
`RX_PW_P0 = 12`. Синий LD6 переключается при приёме корректного кадра по UART,
зелёный LD4 — при радиоподтверждении. Красный LD5 загорается при ошибке и остаётся
включённым до перезапуска платы.
