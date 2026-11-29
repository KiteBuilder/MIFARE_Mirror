#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "main.h"
#include "app.h"
#include "Terminal.h"
#include "MFRC522DriverSPI.h"
#include "Mifare_API.h"
#include "Key.h"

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

Print_UART uart;

void uart_exec_cmd(terminal_cmd_t *cmd);
void cmd_get_help(void);

uint16_t scan_cnt = 0; //SYSTICKs counter to track KEY_SCAN_PERIOD
Key mode_key; //Mode key object
bool f_keycheck = false; // set to true when necessary to check the key state
void Mode_Key_Handler(key_state_e);
typedef enum{RD_STATE, WR_STATE, CPL_STATE} mode_state_e;

/**
  * @brief Main initialization function
  * @param None
  * @retval None
  */
void initialization(void)
{
    mifare_api.init_board();
    uart.print_uart("MIFARE tool kit\n");

    mode_key.Key_Init(MODE_KEY_GPIO_Port, MODE_KEY_Pin, LO_LEVEL, &Mode_Key_Handler); 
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

    if (f_keycheck == true)
    {
        f_keycheck = false;
        mode_key.Key_CheckState();
    }
}

/** @brief Command execute
  * @param 
  *        cmd: pointer to the command structure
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
  * @brief Print list of commands and their description
  * @param None
  * @retval None
  */
void cmd_get_help()
{
    for (uint32_t i = 0; i < cmd_table_size - 1; i++)
    {
        uart.print_uart("%02d) %s\n", i + 1, uart_cmd_table[i].key);
        uart.print_uart("   %s\n", uart_cmd_description[i]);
    }
}

#define LED_STROBE_SET(flag)    HAL_GPIO_WritePin(STROBE_LED_GPIO_Port, STROBE_LED_Pin, flag)

/**
  * @brief Stroboscope LED on PC13 pin
  * @param None
  * @retval None
  */
static void BlinkingLED()
{
    static uint32_t strbCnt = 0;

    switch (strbCnt)
    {
        case 0:
            LED_STROBE_SET(GPIO_PIN_RESET);
            break;

        case 50:
            LED_STROBE_SET(GPIO_PIN_SET);
            break;

        case 1000:
            strbCnt = 0;
            return;
    }

    ++strbCnt;
}

/**
  * @brief
  * @retval None
  */
void HAL_SYSTICK_Callback()
{
    BlinkingLED();

    if (++scan_cnt == KEY_SCAN_PERIOD)
    {
        scan_cnt = 0;
        f_keycheck = true;
    }
}

/**
  * @brief Key handler
  * @param None
  * @retval None
  */
void Mode_Key_Handler(key_state_e state)
{
    static mode_state_e key_state = RD_STATE;
    if (state == PRESSED)
    {
        switch (key_state)
        {
            case RD_STATE:
                if(mifare_api.keycmd_get_save_uid())
                {
                    key_state = WR_STATE;
                    HAL_GPIO_WritePin(RD_LED_GPIO_Port, RD_LED_Pin, GPIO_PIN_SET);
                }
                break;

            case WR_STATE:
                if(mifare_api.keycmd_set_uid())
                {
                    key_state = CPL_STATE;
                    HAL_GPIO_WritePin(WR_LED_GPIO_Port, WR_LED_Pin, GPIO_PIN_SET);
                }
                else
                {
                    key_state = RD_STATE;
                    HAL_GPIO_WritePin(RD_LED_GPIO_Port, RD_LED_Pin, GPIO_PIN_RESET);
                }
                break;

            case CPL_STATE:
                key_state = RD_STATE;
                HAL_GPIO_WritePin(RD_LED_GPIO_Port, RD_LED_Pin, GPIO_PIN_RESET);
                HAL_GPIO_WritePin(WR_LED_GPIO_Port, WR_LED_Pin, GPIO_PIN_RESET);
                break;
        }
    }
}