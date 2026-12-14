#ifndef NRF24_H
#define NRF24_H

#include <stdint.h>


#define NRF24_CMD_R_REGISTER      0x00
#define NRF24_CMD_W_REGISTER      0x20
#define NRF24_CMD_R_RX_PAYLOAD    0x61
#define NRF24_CMD_W_TX_PAYLOAD    0xA0
#define NRF24_CMD_FLUSH_TX        0xE1
#define NRF24_CMD_FLUSH_RX        0xE2
#define NRF24_CMD_NOP             0xFF

#define NRF24_REG_CONFIG          0x00
#define NRF24_REG_EN_AA           0x01
#define NRF24_REG_EN_RXADDR       0x02
#define NRF24_REG_SETUP_AW        0x03
#define NRF24_REG_SETUP_RETR      0x04
#define NRF24_REG_RF_CH           0x05
#define NRF24_REG_RF_SETUP        0x06
#define NRF24_REG_STATUS          0x07
#define NRF24_REG_RX_ADDR_P0      0x0A
#define NRF24_REG_TX_ADDR         0x10
#define NRF24_REG_RX_PW_P0        0x11
#define NRF24_REG_FIFO_STATUS     0x17
#define NRF24_REG_RPD             0x09

#define NRF24_STATUS_RX_DR        0x40
#define NRF24_STATUS_TX_DS        0x20
#define NRF24_STATUS_MAX_RT       0x10

#define NRF24_PAYLOAD_SIZE 12

void nrf24_Init(void);
void nrf24_SetAddress(uint8_t *addr);
void nrf24_Transmit(uint8_t *data, uint8_t len);
void nrf24_RxMode(void);
uint8_t nrf24_DataReady(void);
void nrf24_Receive(uint8_t *buffer, uint8_t len);
uint8_t nrf24_GetStatus(void);
void nrf24_FlushTx(void);
void nrf24_FlushRx(void);

#endif
