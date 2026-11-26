/*
 * Terminal.h
 *
 *  Created on: November 21, 2026
 *      Author: Kitebuilder
 */

#ifndef TERMINAL_H_
#define TERMINAL_H_

#include "print_uart.h"

typedef struct {
    const char *key;
    uint8_t value;
} hash_table_t;

#define MAX_DATA_LEN 64
typedef struct _terminal_cmd_t
{
    uint8_t opcode;
    uint8_t data[MAX_DATA_LEN];
    uint8_t len;
} terminal_cmd_t;

class Terminal
{
    #define SEPARATOR           0x20 //Space
    #define MAX_OPCODE_LEN      10
    #define MAX_STR_LEN         (MAX_DATA_LEN * 3 + MAX_OPCODE_LEN)
  
    //End of line symbols
    #define CR                0x0D 
    #define LF                0x0D
    
    typedef enum{OPCODE_STATE = 0, DATA_STATE} cmd_state;

    terminal_cmd_t terminal_cmd = {0};
    char terminal_str[MAX_STR_LEN] = {0};
    uint32_t str_len = 0;
    bool f_parsed = false;
    const hash_table_t *cmd_table = NULL;
    uint32_t num_cmd = 0;

    bool Parse_StrLine(const char *str, uint32_t len);
    uint8_t Get_CmdOpcode(const char *key);
    uint8_t Str_ToHex(char *str);

    Print_UART uart;

public:

    void Get_And_Parse(char ch);
    bool Is_StrParsed()
    {
        if (f_parsed)
        {
            f_parsed = false;
            return true;
        }
        
        return false;
    }

    void Get_Cmd(terminal_cmd_t *p_cmd)
    {
        memcpy(p_cmd, &terminal_cmd, sizeof(terminal_cmd_t));
    }

    Terminal(const hash_table_t *cmd_table, uint32_t n) : cmd_table(cmd_table), num_cmd(n)
    {
        str_len = 0;
        f_parsed = false;
    }

    ~Terminal() = default;
};

#endif //TERMINAL_H_