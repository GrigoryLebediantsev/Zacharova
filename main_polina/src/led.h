#pragma once

// Настраивает светодиоды платы.
void led_init(void);

// Включает LD10 на время настройки датчика.
void led_sensor_init_begin(void);

// Гасит LD10 после завершения настройки датчика.
void led_sensor_init_end(void);

// Переключает LD3 после отправки кадра.
void led_frame_sent(void);
