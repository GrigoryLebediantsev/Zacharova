#pragma once

#include "sensor_frame.h"

// Запускает приём кадров через USART2 с прерыванием. Требует настройки светодиодов.
void uart_init(void);

// Забирает самые старые показания из очереди. false означает, что очередь пуста.
bool uart_read(SensorPayload *payload);

// Возвращает и сбрасывает признак ошибки приёма.
bool uart_take_error(void);
