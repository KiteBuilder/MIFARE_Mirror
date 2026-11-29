/*
 * Mifare_API.h
 *
 *  Created on: November 25, 2026
 *      Author: Kitebuilder
 */

#ifndef MIFARE_API_H_
#define MIFARE_API_H_

#include <stm32f1xx_hal.h>

#include "MFRC522Driver.h"
#include "MFRC522DriverSPI.h"
#include "MFRC522v2.h"
#include "MFRC522Constants.h"
#include "MFRC522Hack.h"
#include "print_uart.h"

class Mifare_API
{
    #define BLOCK_LEN 16
    #define UART_BUF_SIZE   256

    uint8_t *copy_buf = NULL;
    uint16_t copy_buf_size = 0;

    Print_UART uart;

    MFRC522DriverSPI driver; // Create SPI driver.
    MFRC522 mfrc522; // Create MFRC522 instance.
    MFRC522Hack mfrc522Hack; // Create MFRC522Hack instance.

    MFRC522::MIFARE_Key key;

    bool read_card_info(void);
    bool set_card_uid(uint8_t *uid, uint8_t len);
    bool rd_card_blk(uint8_t cmd, uint8_t blk_addr, uint8_t *buf, uint8_t *buf_size);
    bool wr_card_blk(uint8_t cmd, uint8_t blk_addr, uint8_t *buf);
    void decode_access_bits(uint8_t *buf);
    void get_card_info(uint8_t sak);
    void print_uart(const char *__restrict format, ...);

public :

    void init_board();

    void cmd_get_uid_handler(void);
    void cmd_save_uid_handler(void);
    void cmd_set_uid_handler(uint8_t *data, uint8_t len);
    void cmd_set_key_handler(uint8_t *data, uint8_t len);
    void cmd_rd_sector_handler(uint8_t *data, uint8_t len);
    void cmd_rd_blk_handler(uint8_t *data, uint8_t len);
    void cmd_wr_blk_handler(uint8_t *data, uint8_t len);
    void cmd_ld_blk_handler(uint8_t *data, uint8_t len);

    bool keycmd_get_save_uid(void);
    bool keycmd_set_uid(void);

    Mifare_API(SPI_HandleTypeDef *p_spi, MIFARE_SPI_Port *p_cs, MIFARE_SPI_Port *p_rst): driver(p_spi, p_cs, p_rst), mfrc522(driver), mfrc522Hack(mfrc522, false){}
    ~Mifare_API() = default;

};

#endif //MIFARE_API_H_