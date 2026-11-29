#ifndef APP_H_
#define APP_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"
#include "usbd_cdc_if.h"

#define CMD_UNDEFINED   0x00
#define CMD_GET_UID     0x01
#define CMD_SAVE_UID    0x02
#define CMD_LD_BLK      0x03
#define CMD_SET_UID     0x04
#define CMD_SET_KEY     0x05
#define CMD_RD_SEC      0x06
#define CMD_RD_BLK      0x07
#define CMD_WR_BLK      0x08
#define CMD_GET_HELP    0xFE

#define UART_BUF_SIZE   256

void initialization(void);
void exec(void);

#define KEY_SCAN_PERIOD     10 //in milliseconds

#ifdef __cplusplus
}
#endif

#endif /* APP_H_ */