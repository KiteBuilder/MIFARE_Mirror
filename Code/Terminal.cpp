/*
 * Terminal.cpp
 *
 *  Created on: November 21, 2026
 *      Author: Kitebuilder
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "Terminal.h"

/**
  * @brief Save terminal string - char by char
  * @param 
  *        ch: Received char symbol
  * @retval None
  */
void Terminal::Get_And_Parse(char ch)
{
    if (ch != CR  and ch != LF)
    {
        terminal_str[str_len++] = ch;
    }
    else
    {
        if (ch == CR)
        {
            terminal_str[str_len++] = ch;
            f_parsed = Parse_StrLine(terminal_str, str_len);
            str_len = 0;
        }
    }

    if (str_len >= MAX_STR_LEN)
    {
        str_len = 0;
        uart.print_uart("Input string longer than %d symbols\n", MAX_STR_LEN);
    }
}

/**
  * @brief Parse terminal string - char by char
  * @param 
  *        str: Received string of chars
  *        len: string length in bytaes
  * @retval status code (true, false)
  */
bool Terminal::Parse_StrLine(const char *str, uint32_t len)
{
    char tmp_str[MAX_OPCODE_LEN];
    uint32_t ch_cnt = 0; //number of symbols
    bool f_status= true;
    cmd_state state = OPCODE_STATE; //First step in getting opcode

    terminal_cmd.opcode = 0;
    terminal_cmd.len = 0;
    memset(terminal_cmd.data, 0, MAX_DATA_LEN);

    for (uint32_t i = 0; i < len; i++)
    {
        if (state == OPCODE_STATE) //gettting command opcode name
        {
            if (str[i] == SEPARATOR || str[i] == CR)
            {
                tmp_str[ch_cnt] = '\0'; //terminate opcode string with a null terminator
                terminal_cmd.opcode = Get_CmdOpcode(tmp_str);
                if (terminal_cmd.opcode == 0) 
                {
                    f_status = false;
                    uart.print_uart("Incorrect command name!\n");
                    break;
                }
                state = DATA_STATE;
                ch_cnt = 0;
            }
            else
            {
                 if (ch_cnt >= MAX_OPCODE_LEN)
                 {
                    f_status = false;
                    uart.print_uart("Command name longer than %d symbols!\n", MAX_OPCODE_LEN);
                    break;
                 }
                 tmp_str[ch_cnt++] = str[i];
             }
         }
         else if (state == DATA_STATE) //getting command opcode data 
         {
             if (str[i] == SEPARATOR || str[i] == CR)
             {
                if (ch_cnt == 0)
                {
                    continue;
                }

                if (terminal_cmd.len == MAX_DATA_LEN)
                {
                   f_status = false;
                   uart.print_uart("Data restricted by %d elemens!\n", MAX_DATA_LEN);
                   break;
                }
                tmp_str[ch_cnt] = '\0'; //terminate data string with a null terminator
                terminal_cmd.data[terminal_cmd.len++] = Str_ToHex(tmp_str);
                ch_cnt = 0;
             }
             else
             {
                 if ((str[i] >= '0' && str[i] <= '9') || (str[i] >= 'A' && str[i] <= 'F') || (str[i] >= 'a' && str[i] <= 'f'))
                 {
                     if (ch_cnt >= 2)
                     {
                        f_status = false;
                        uart.print_uart("Data field longer than 2 symbols!\n");
                        break;
                     }
                     tmp_str[ch_cnt++] = str[i];
                 }
                 else
                 {
                    f_status = false;
                    uart.print_uart("Incorrect symbol (%c - %02X) in data field!\n", str[i], str[i]);
                    break;
                 }
             }
         }
     }

    return f_status;
}

/**
  * @brief Get terminal command opcode by command name
  * @param 
  *         key : command name, null terminated string
  * @retval Command opcode
  */
uint8_t Terminal::Get_CmdOpcode(const char *key)
{
    uint8_t cmd_opc = 0;

    for (uint32_t i = 0; i < num_cmd; i++)
    {
        if (strcmp((cmd_table[i].key), key) == 0)
        {
            cmd_opc = cmd_table[i].value;
            break;
        }
    }

    return cmd_opc;
}

/**
  * @brief Convert 2 chars string to uint8_t hex
  * @param str - two sybols hex string
  * @retval converted uint8_t value
  */
uint8_t Terminal::Str_ToHex(char *str)
{
    uint8_t res = 0;

    int size = strlen(str);
    for(int i = 0; i < 2; i++)
    {
        if(str[i] >= '0' && str[i]<= '9')
        {
            res |= ((uint8_t)str[i] - 0x30) << 4 * (size - i - 1);
        }
        else if(str[i] >= 'A' && str[i]<= 'F')
        {
            res |= ((uint8_t)str[i] - 0x41 + 0x0A) << 4 * (size - i - 1);
        }
        else if(str[i] >= 'a' && str[i]<= 'f')
        {
            res |= ((uint8_t)str[i] - 0x61 + 0x0A) << 4 * (size - i - 1);
        }
    }

    return res;
}