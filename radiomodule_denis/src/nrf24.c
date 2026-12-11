#include "nrf24.h"
#include "systick.h"
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/spi.h>

#define NRF24_CSN_PORT  GPIOC
#define NRF24_CSN_PIN   GPIO0
#define NRF24_CE_PORT   GPIOC
#define NRF24_CE_PIN    GPIO1

static void nrf24_CSN(uint8_t state) {
    if (state) gpio_set(NRF24_CSN_PORT, NRF24_CSN_PIN);
    else gpio_clear(NRF24_CSN_PORT, NRF24_CSN_PIN);
}

static void nrf24_CE(uint8_t state) {
    if (state) gpio_set(NRF24_CE_PORT, NRF24_CE_PIN);
    else gpio_clear(NRF24_CE_PORT, NRF24_CE_PIN);
}

static uint8_t nrf24_ReadReg(uint8_t reg) {
    uint8_t cmd = NRF24_CMD_R_REGISTER | (reg & 0x1F);
    uint8_t value;
    nrf24_CSN(0);
    spi_xfer(SPI2, cmd);
    value = spi_xfer(SPI2, 0xFF);
    nrf24_CSN(1);
    return value;
}

static void nrf24_WriteReg(uint8_t reg, uint8_t value) {
    uint8_t cmd = NRF24_CMD_W_REGISTER | (reg & 0x1F);
    nrf24_CSN(0);
    spi_xfer(SPI2, cmd);
    spi_xfer(SPI2, value);
    nrf24_CSN(1);
}

static void nrf24_WriteRegMulti(uint8_t reg, uint8_t *data, uint8_t len) {
    uint8_t cmd = NRF24_CMD_W_REGISTER | (reg & 0x1F);
    nrf24_CSN(0);
    spi_xfer(SPI2, cmd);
    for (uint8_t i = 0; i < len; i++) {
        spi_xfer(SPI2, data[i]);
    }
    nrf24_CSN(1);
}

static void nrf24_SendCmd(uint8_t cmd) {
    nrf24_CSN(0);
    spi_xfer(SPI2, cmd);
    nrf24_CSN(1);
}

uint8_t nrf24_GetStatus(void) {
    uint8_t status;
    nrf24_CSN(0);
    status = spi_xfer(SPI2, NRF24_CMD_NOP);
    nrf24_CSN(1);
    return status;
}

void nrf24_FlushTx(void) {
    nrf24_SendCmd(NRF24_CMD_FLUSH_TX);
}

void nrf24_FlushRx(void) {
    nrf24_SendCmd(NRF24_CMD_FLUSH_RX);
}

void nrf24_Init(void) {
    nrf24_CE(0);
    delay_ms(5);

    nrf24_WriteReg(NRF24_REG_CONFIG, 0x0A);
    nrf24_WriteReg(NRF24_REG_EN_AA, 0x01);
    nrf24_WriteReg(NRF24_REG_EN_RXADDR, 0x01);
    nrf24_WriteReg(NRF24_REG_SETUP_AW, 0x03);
    nrf24_WriteReg(NRF24_REG_SETUP_RETR, 0x1A);
    nrf24_WriteReg(NRF24_REG_RF_CH, 76);
    nrf24_WriteReg(NRF24_REG_RF_SETUP, 0x06);
    nrf24_WriteReg(NRF24_REG_RX_PW_P0, NRF24_PAYLOAD_SIZE);
    nrf24_WriteReg(NRF24_REG_STATUS, 0x70);

    nrf24_FlushTx();
    nrf24_FlushRx();
}

void nrf24_SetAddress(uint8_t *addr) {
    nrf24_WriteRegMulti(NRF24_REG_RX_ADDR_P0, addr, 5);
    nrf24_WriteRegMulti(NRF24_REG_TX_ADDR, addr, 5);
}

void nrf24_Transmit(uint8_t *data, uint8_t len) {
    nrf24_CE(0);
    nrf24_WriteReg(NRF24_REG_CONFIG, 0x0E);

    nrf24_CSN(0);
    spi_xfer(SPI2, NRF24_CMD_W_TX_PAYLOAD);
    for (uint8_t i = 0; i < len; i++) {
        spi_xfer(SPI2, data[i]);
    }
    nrf24_CSN(1);

    nrf24_CE(1);
    delay_ms(1);
    nrf24_CE(0);

    uint8_t status = nrf24_ReadReg(NRF24_REG_STATUS);
    nrf24_WriteReg(NRF24_REG_STATUS, status);

    if (status & NRF24_STATUS_MAX_RT) {
        nrf24_FlushTx();
    }
}

void nrf24_RxMode(void) {
    nrf24_CE(0);
    nrf24_WriteReg(NRF24_REG_CONFIG, 0x0F);
    nrf24_CE(1);
}

uint8_t nrf24_DataReady(void) {
    uint8_t status = nrf24_ReadReg(NRF24_REG_STATUS);
    return (status & NRF24_STATUS_RX_DR) != 0;
}

void nrf24_Receive(uint8_t *buffer, uint8_t len) {
    nrf24_CSN(0);
    spi_xfer(SPI2, NRF24_CMD_R_RX_PAYLOAD);
    for (uint8_t i = 0; i < len; i++) {
        buffer[i] = spi_xfer(SPI2, 0xFF);
    }
    nrf24_CSN(1);

    nrf24_WriteReg(NRF24_REG_STATUS, NRF24_STATUS_RX_DR);
}