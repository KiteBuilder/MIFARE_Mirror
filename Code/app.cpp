#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "main.h"
#include "app.h"
#include "Terminal.h"
#include "MFRC522DriverSPI.h"
#include "Mifare_API.h"

char uart_rx_buf[UART_BUF_SIZE];
bool f_rx_ready = false;
uint32_t uart_rx_len = 0;

const hash_table_t uart_cmd_table[] = {
    {"get_uid"  , CMD_GET_UID},
    {"save_uid" , CMD_SAVE_UID},
    {"ld_blk"   , CMD_LD_BLK},
    {"set_uid"  , CMD_SET_UID},
    {"set_key"  , CMD_SET_KEY},
    {"rd_sec"   , CMD_RD_SEC},
    {"rd_blk"   , CMD_RD_BLK},
    {"wr_blk"   , CMD_WR_BLK},
    {"help"     , CMD_GET_HELP}
};
const size_t cmd_table_size = sizeof(uart_cmd_table) / sizeof(uart_cmd_table[0]);

const char *uart_cmd_description[] = 
{
    {"Get UID from the card"},
    {"Save UID to the memory buffer"},
    {"Load block data to the memory buffer: (ld_blk FF FF FF FF FF FF FF 07 80 69 FF FF FF FF FF FF)"},
    {"Set new UID: get from the memory (get_uid) or set explicitly (get_uid AA BB CC DD) "},
    {"Set new key: set_key FF FF FF FF FF FF"},
    {"Read sector: (rd_sec 0)"},
    {"Read block: (rd_blk 0) and save in the memory buffer"},
    {"Write block: (wr_blk 0)"},
    {"Help"}
};

Terminal uart_terminal(uart_cmd_table, cmd_table_size);

extern SPI_HandleTypeDef hspi1;
MIFARE_SPI_Port cs  = {CS_GPIO_Port , CS_Pin };
MIFARE_SPI_Port rst = {RESET_GPIO_Port, RESET_Pin};
Mifare_API mifare_api(&hspi1, &cs, &rst);

void print_uart(const char *__restrict format, ...);
void uart_exec_cmd(terminal_cmd_t *cmd);
void cmd_get_help(void);

/**
  * @brief Main initialization function
  * @param None
  * @retval None
  */
void initialization(void)
{
    mifare_api.init_board();
    print_uart("MIFARE tool kit\n");
}

/**
  * @brief Main loop function
  * @param None
  * @retval None
  */
void exec(void)
{
    if (f_rx_ready)
    {
        f_rx_ready = false;
        for (uint32_t i = 0; i < uart_rx_len; i++)
        {
            uart_terminal.Get_And_Parse(uart_rx_buf[i]);
        }

        if (uart_terminal.Is_StrParsed())
        {
            terminal_cmd_t uart_cmd;
            uart_terminal.Get_Cmd(&uart_cmd);
            uart_exec_cmd(&uart_cmd);
        }
    }
}

/**
  * @brief
  * @param None
  * @retval None
  */
void print_uart(const char *__restrict format, ...)
{
    char uart_tx_buf[UART_BUF_SIZE];
    va_list args;
    va_start(args, format);
    vsprintf(uart_tx_buf, format, args);
    while (CDC_Transmit_FS((uint8_t *)uart_tx_buf, strlen(uart_tx_buf)) == USBD_BUSY)
    {
        // Wait for USB IN transfer to complete
    }    
    va_end(args);
}
  
/** @brief Command execute
  * @param None
  * @retval None
  */
void uart_exec_cmd(terminal_cmd_t *cmd)
{
    switch(cmd->opcode)
    {
        case CMD_GET_UID:
            mifare_api.cmd_get_uid_handler();
            break;

        case CMD_SAVE_UID:
            mifare_api.cmd_save_uid_handler();
            break;

        case CMD_SET_UID:
            mifare_api.cmd_set_uid_handler(cmd->data, cmd->len);
            break;

        case CMD_SET_KEY:
            mifare_api.cmd_set_key_handler(cmd->data, cmd->len);
            break;

        case CMD_RD_SEC:
            mifare_api.cmd_rd_sector_handler(cmd->data, cmd->len);
            break;

        case CMD_RD_BLK:
            mifare_api.cmd_rd_blk_handler(cmd->data, cmd->len);
            break;

        case CMD_WR_BLK:
            mifare_api.cmd_wr_blk_handler(cmd->data, cmd->len);
            break;

        case CMD_LD_BLK:
            mifare_api.cmd_ld_blk_handler(cmd->data, cmd->len);
            break;            

        case CMD_GET_HELP:
            cmd_get_help();
            break;
    }
}

/**
  * @brief Get Help
  * @param None
  * @retval None
  */
void cmd_get_help()
{
    for (uint32_t i = 0; i < cmd_table_size - 1; i++)
    {
        print_uart("%02d) %s\n", i + 1, uart_cmd_table[i].key);
        print_uart("   %s\n", uart_cmd_description[i]);
    }
}