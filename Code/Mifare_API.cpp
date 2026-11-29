/*
 * Mifare_API.cpp
 *
 *  Created on: November 25, 2026
 *      Author: Kitebuilder
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "Mifare_API.h"

/**
  * @brief Initialize board
  * @param None
  * @retval None
  */
 void Mifare_API::init_board()
 {
    // Prepare key - all keys are set to FFFFFFFFFFFFh at chip delivery from the factory.
    for (uint32_t i = 0; i < MFRC522::MIFARE_Misc::MF_KEY_SIZE; i++) 
    {
        key.keyuint8_t[i] = 0xFF;
    }

    mfrc522.PCD_Init();   // Init MFRC522 board.
 }

/**
  * @brief Read card info
  * @param None
  * @retval status code (true, false)
  */
bool Mifare_API::read_card_info(void)
{
    if ( !mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial() )
    {
        uart.print_uart("Card not connected\n");
        return false;
    }
    return true;
}

/**
  * @brief Set card UID
  * @param 
  *       uid: pointer to uid data
  *       len: lenght of UID in bytes
  * @retval status code (true, false)
  */
bool Mifare_API::set_card_uid(uint8_t *uid, uint8_t len)
{
   bool status = false;

   if (len != mfrc522.uid.size)
   {
       uart.print_uart("Incorrect length of UID (%d != %d)\n", len, mfrc522.uid.size);
   }
   else
   {
       if (mfrc522Hack.MIFARE_SetUid(uid, len, key, true))
       {
           uart.print_uart("UID set - Success.\n");
           status = true;
       }
       else
       {
           uart.print_uart("UID set - Failure!\n");
       }
   }

   return status;
}

/**
  * @brief Read block
  * @param
  *       cmd: PICC_CMD_MF_AUTH_KEY_A or PICC_CMD_MF_AUTH_KEY_B
  *       blk_addr: block to read from
  *       buf: pointer to block data
  *       buf_size: number of bytes to read
  * @retval status code (true, false)
  */
bool Mifare_API::rd_card_blk(uint8_t cmd, uint8_t blk_addr, uint8_t *buf, uint8_t *buf_size)
{
    bool status = false;
    MFRC522::StatusCode rd_status;

    if(!read_card_info())
    {
        return status;
    }

    rd_status = mfrc522.PCD_Authenticate(cmd, blk_addr, &key, &mfrc522.uid);
    if(rd_status != MFRC522::StatusCode::STATUS_OK) 
    {
        uart.print_uart("Authentification failed! Status code:%d\n", rd_status);
    }
    else
    {
        rd_status = mfrc522.MIFARE_Read(blk_addr, buf, buf_size);
        if (rd_status != MFRC522::StatusCode::STATUS_OK) 
        {
            uart.print_uart("Block:%02X. Read failed! Satatus code:%d\n", blk_addr, rd_status);
        }
        else
        {
            status = true;
        }
        mfrc522.PCD_StopCrypto1();
    }
    
    mfrc522.PICC_HaltA(); // Halt the PICC

    return status;
}

/**
  * @brief Write block
  * @param 
  *       cmd: PICC_CMD_MF_AUTH_KEY_A or PICC_CMD_MF_AUTH_KEY_B
  *       blk_addr: block to write to
  *       buf: pointer to block data
  * @retval status code (true, false)
  */
bool Mifare_API::wr_card_blk(uint8_t cmd, uint8_t blk_addr, uint8_t *buf)
{
    bool status = false;
    MFRC522::StatusCode wr_status;

    if(!read_card_info())
    {
        return status;
    }

    wr_status = mfrc522.PCD_Authenticate(cmd, blk_addr, &key, &mfrc522.uid);
    if(wr_status != MFRC522::StatusCode::STATUS_OK) 
    {
        uart.print_uart("Authentification failed! Status code:%d\n", wr_status);
    }
    else
    {
        wr_status = mfrc522.MIFARE_Write(blk_addr, buf, BLOCK_LEN);
        if (wr_status != MFRC522::StatusCode::STATUS_OK) 
        {
            uart.print_uart("Block:%02X. Write failed! Satatus code:%d\n", blk_addr, wr_status);
        }
        else
        {
            uart.print_uart("Block%02X write Success.\n", blk_addr);
            status = true;
        }
        mfrc522.PCD_StopCrypto1();
    }

    mfrc522.PICC_HaltA(); // Halt the PICC

    return status;
}

/**
  * @brief Get UID
  * @param None
  * @retval None
  */
void Mifare_API::cmd_get_uid_handler(void)
{
    uint8_t bufATQA[2] = {0};
    uint8_t size = sizeof(bufATQA);

    if(!read_card_info())
    {
        return;
    }

    mfrc522.PICC_HaltA();
    mfrc522.PICC_WakeupA(bufATQA, &size);

    uart.print_uart("UID:");
    for (uint32_t i = 0; i < mfrc522.uid.size; i++)
    {
        uart.print_uart(" %02X", mfrc522.uid.uiduint8_t[i]);
    }
    uart.print_uart("\nSAK: %d\n", mfrc522.uid.sak);
    uart.print_uart("ATQA %02X %02X\n", bufATQA[0], bufATQA[1]);

    get_card_info(mfrc522.uid.sak);
}

/**
  * @brief Save UID
  * @param None
  * @retval None
  */
void Mifare_API::cmd_save_uid_handler(void)
{
    if (copy_buf != NULL)
    {
        delete []copy_buf;
        copy_buf = NULL;
        copy_buf_size = 0;
    }

    if (mfrc522.uid.size != 0)
    {
        copy_buf = new uint8_t[mfrc522.uid.size];
        memcpy(copy_buf, mfrc522.uid.uiduint8_t, mfrc522.uid.size);
        copy_buf_size = mfrc522.uid.size;

        uart.print_uart("saved UID:");
        for (uint32_t i = 0; i < mfrc522.uid.size; i++)
        {
            uart.print_uart(" %02X", copy_buf[i]);
        }
        uart.print_uart("\n");
    }
    else
    {
        uart.print_uart("UID wasn't read!\n");
    }
}

/**
  * @brief Set UID
  * @param 
  *       data: pointer to parameters
  *       len: number of parameters
  * @retval None
  */
void Mifare_API::cmd_set_uid_handler(uint8_t *data, uint8_t len)
{
    if(!read_card_info())
    {
        return;
    }

    uart.print_uart("old UID:");
    for (uint32_t i = 0; i < mfrc522.uid.size; i++)
    {
        uart.print_uart(" %02X", mfrc522.uid.uiduint8_t[i]);
    }
    uart.print_uart("\n");

    if (len != 0)
    {
        if (!set_card_uid(data, len))
        {
            return;
        }
    }
    else if (copy_buf != NULL)
    {
        if (!set_card_uid(copy_buf, copy_buf_size))
        {
            return;
        }
    }
    else
    {
        uart.print_uart("There is no UID in the buffer and it was't explicitly specified.\n");
        return;
    }

    mfrc522.PICC_HaltA(); // Halt PICC and re-select it.
    if(!read_card_info())
    {
        return;
    }

    uart.print_uart("new UID:");
    for (uint32_t i = 0; i < mfrc522.uid.size; i++)
    {
        uart.print_uart(" %02X", mfrc522.uid.uiduint8_t[i]);
    }
    uart.print_uart("\n");
}

/**
  * @brief Set UID
  * @param
  *       data: pointer to parameters
  *       len: number of parameters
  * @retval None
  */
void Mifare_API::cmd_set_key_handler(uint8_t *data, uint8_t len)
{
    if (len == MFRC522::MIFARE_Misc::MF_KEY_SIZE)
    {
        uart.print_uart("New Key:");
        for (uint32_t i = 0; i < len; i++) {
            key.keyuint8_t[i] = data[i];
            uart.print_uart(" %02X", key.keyuint8_t[i]);
        }
        uart.print_uart("\n");
    }
    else
    {
        uart.print_uart("Incorrect Key length %d, should be %d\n", len, MFRC522::MIFARE_Misc::MF_KEY_SIZE);
    }
}

/**
  * @brief Read Sector, four blocks, sixteen bytes
  * @param 
  *       data: pointer to parameters
  *       len: number of parameters
  * @retval None
  */
void Mifare_API::cmd_rd_sector_handler(uint8_t *data, uint8_t len)
{
    if (len == 0)
    {
        uart.print_uart("Sector wasn't specified\n");
        return;
    }

    uint8_t sector = data[0]; //get sector number
    uint8_t num_blocks;

    // Determine position and size of sector.
    if(sector < 32) // Sectors 0..31 has 4 blocks each
    { 
        num_blocks = 4;
    } 
    else if(sector < 40) // Sectors 32-39 has 16 blocks each
    {
        num_blocks = 16;
    } 
    else // Illegal input, no MIFARE Classic PICC has more than 40 sectors. 
    { 
        uart.print_uart("Illegal sector input\n");
        return;
    }

    uint8_t block_addr = sector * num_blocks;
    uint8_t block_buf[BLOCK_LEN + 2];
    uint8_t block_cnt = 0;

    for (uint8_t offset = 0; offset < num_blocks; offset++)
    {
        block_cnt = sizeof(block_buf);

        if (rd_card_blk(MFRC522::PICC_Command::PICC_CMD_MF_AUTH_KEY_A, block_addr, block_buf, &block_cnt))
        {
            uart.print_uart("Block%02X:", block_addr);
            for (uint32_t i = 0; i < BLOCK_LEN; i++)
            {
                uart.print_uart(" %02X", block_buf[i]);
            }
            uart.print_uart("\n");

            if (offset == num_blocks - 1)
            {
                decode_access_bits(block_buf);
            }
        }

        ++block_addr;
    }
}

/**
  * @brief Read card block
  * @param 
  *       data: pointer to parameters
  *       len: number of parameters
  * @retval None
  */
void Mifare_API::cmd_rd_blk_handler(uint8_t *data, uint8_t len)
{
   if (len == 0)
    {
        uart.print_uart("Block wasn't specified\n");
        return;
    }

    uint8_t block_addr = data[0];
    uint8_t block_buf[BLOCK_LEN + 2];
    uint8_t block_cnt = sizeof(block_buf);;

    if (rd_card_blk(MFRC522::PICC_Command::PICC_CMD_MF_AUTH_KEY_A, block_addr, block_buf, &block_cnt))
    {
        uart.print_uart("Block%02X:", block_addr);
        for (uint32_t i = 0; i < BLOCK_LEN; i++)
        {
            uart.print_uart(" %02X", block_buf[i]);
        }
        uart.print_uart("\n");

        //copy block to the memory buffer
        if (copy_buf != NULL)
        {
            delete []copy_buf;
            copy_buf = NULL;
            copy_buf_size = 0;
        }

        copy_buf = new uint8_t[BLOCK_LEN];
        memcpy(copy_buf, block_buf, BLOCK_LEN);
        copy_buf_size = BLOCK_LEN;
        uart.print_uart("Saved in memory\n");
    }
}

/**
  * @brief Write card block
  * @param
  *       data: pointer to parameters
  *       len: number of parameters
  * @retval None
  */
 void Mifare_API::cmd_wr_blk_handler(uint8_t *data, uint8_t len)
 {
   if (len == 0)
    {
        uart.print_uart("Block wasn't specified\n");
        return;
    }

    if (copy_buf != NULL && copy_buf_size == BLOCK_LEN)
    {
        uint8_t block_addr = data[0];

        if (!wr_card_blk(MFRC522::PICC_Command::PICC_CMD_MF_AUTH_KEY_A, block_addr, copy_buf))
        {
            uart.print_uart("Try authenticate with Key B\n");

            wr_card_blk(MFRC522::PICC_Command::PICC_CMD_MF_AUTH_KEY_B, block_addr, copy_buf);
        }
    }
    else
    {
        uart.print_uart("There is no data in the buffer.\n");
        return;
    }
 }

/**
  * @brief Load block 16 bytes to the memory buffer
  * @param
  *       data: pointer to parameters
  *       len: number of parameters
  * @retval None
  */
void Mifare_API::cmd_ld_blk_handler(uint8_t *data, uint8_t len)
{
    if (copy_buf != NULL)
    {
        delete []copy_buf;
        copy_buf = NULL;
        copy_buf_size = 0;
    }

    if (len == BLOCK_LEN)
    {
        copy_buf = new uint8_t[BLOCK_LEN];
        memcpy(copy_buf, data, len);
        copy_buf_size = len;

        uart.print_uart("loaded data block:");
        for (uint32_t i = 0; i < copy_buf_size; i++)
        {
            uart.print_uart(" %02X", copy_buf[i]);
        }
        uart.print_uart("\n");
    }
    else
    {
       uart.print_uart("Incorrect block length %d, should be %d\n", len, BLOCK_LEN);
    }
}

/**
  * @brief Decode and print access bits
   The access bits are stored in a peculiar fashion.
   There are four groups:
  		g[3]	Access bits for the sector trailer, block 3 (for sectors 0-31) or block 15 (for sectors 32-39)
  		g[2]	Access bits for block 2 (for sectors 0-31) or blocks 10-14 (for sectors 32-39)
  		g[1]	Access bits for block 1 (for sectors 0-31) or blocks 5-9 (for sectors 32-39)
  		g[0]	Access bits for block 0 (for sectors 0-31) or blocks 0-4 (for sectors 32-39)
   Each group has access bits [C1 C2 C3]. In this code C1 is MSB and C3 is LSB.
   The four CX bits are stored together in a nible cx and an inverted nible cx_.
  * @param 
  *         buf : pointer to block data array
  * @retval None
  */
void Mifare_API::decode_access_bits(uint8_t *buf)
{
    uint8_t c1, c2, c3; // Nibbles
    uint8_t c1_, c2_, c3_; // Inverted nibbles
    bool invertedError; // True if one of the inverted nibbles did not match
    uint8_t g[4]; // Access bits for each of the four groups.

    c1 = buf[7] >> 4;
    c2 = buf[8] & 0xF;
    c3 = buf[8] >> 4;
    c1_ = buf[6] & 0xF;
    c2_ = buf[6] >> 4;
    c3_ = buf[7] & 0xF;

    invertedError = (c1 != (~c1_ & 0xF)) || (c2 != (~c2_ & 0xF)) || (c3 != (~c3_ & 0xF));

    g[0] = ((c1 & 1) << 2) | ((c2 & 1) << 1) | ((c3 & 1) << 0);
    g[1] = ((c1 & 2) << 1) | ((c2 & 2) << 0) | ((c3 & 2) >> 1);
    g[2] = ((c1 & 4) << 0) | ((c2 & 4) >> 1) | ((c3 & 4) >> 2);
    g[3] = ((c1 & 8) >> 1) | ((c2 & 8) >> 2) | ((c3 & 8) >> 3);

    uart.print_uart("Access Bits: %02X %02X %02X %02X\n", g[0], g[1], g[2], g[3]);

    if(invertedError) 
    {
        uart.print_uart("Inverted access bits did not match!\n");
    }

    for (uint8_t i = 0; i < 4; i++)
    {
        uart.print_uart("C1%d:%d C2%d:%d C3%d:%d\n", i, (c1 >> i) & 1, i, (c2 >> i) & 1, i, (c3 >> i) & 1);
    }
}

/**
 * @brief Print card type and other info
 * @param 
 *       sak : card SAK byte
 * @return None
 */
void Mifare_API::get_card_info(uint8_t sak)
{
    MFRC522Constants::PICC_Type piccType = mfrc522.PICC_GetType(sak);
    uart.print_uart("Card type: ");
    switch(piccType) 
    {
        case MFRC522Constants::PICC_Type::PICC_TYPE_ISO_14443_4:
            uart.print_uart("PICC compliant with ISO/IEC 14443-4\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_ISO_18092:
            uart.print_uart("PICC compliant with ISO/IEC 18092 (NFC)\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_MIFARE_MINI:
            uart.print_uart("MIFARE Mini, 320 bytes\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_MIFARE_1K:
            uart.print_uart("MIFARE 1KB\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_MIFARE_4K:
            uart.print_uart("MIFARE 4KB\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_MIFARE_UL:
            uart.print_uart("MIFARE Ultralight or Ultralight C");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_MIFARE_PLUS:
            uart.print_uart("MIFARE Plus\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_MIFARE_DESFIRE:
            uart.print_uart("MIFARE DESFire\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_TNP3XXX:
            uart.print_uart("MIFARE TNP3XXX\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_NOT_COMPLETE:
            uart.print_uart("SAK indicates UID is not complete.\n");
            break;
        case MFRC522Constants::PICC_Type::PICC_TYPE_UNKNOWN:
        default:
            uart.print_uart("Unknown type\n");
    }

    MFRC522Constants::PCD_Version version = mfrc522.PCD_GetVersion();
    uart.print_uart("Firmware Version: %02X = ", version);
    switch(version) 
    {
        case 0xb2:
            uart.print_uart("FM17522_1\n");
            break;
        case 0x88:
            uart.print_uart("FM17522\n");
            break;
        case 0x89:
            uart.print_uart("FM17522E\n");
            break;
        case 0x90:
            uart.print_uart("v0.0\n");
            break;
        case 0x91:
            uart.print_uart("v1.0\n");
            break;
        case 0x92:
            uart.print_uart("v2.0\n");
            break;
        case 0x12:
            uart.print_uart("counterfeit chip\n");
            break;
        case 0x82:
            uart.print_uart("China Clone chip\n");
            break;
        default:
            uart.print_uart("Unknown type\n");
    }  
}

/**
 * @brief Get and Save UID in memory buffer
 * @param  None
 * @return None
 */
bool Mifare_API::keycmd_get_save_uid(void)
{
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial())
    {
        return false;
    }

    mfrc522.PICC_HaltA();

    if (mfrc522.uid.size != 0)
    {

        if (copy_buf != NULL)
        {
            delete []copy_buf;
            copy_buf = NULL;
            copy_buf_size = 0;
        }

        copy_buf = new uint8_t[mfrc522.uid.size];
        memcpy(copy_buf, mfrc522.uid.uiduint8_t, mfrc522.uid.size);
        copy_buf_size = mfrc522.uid.size;

        return true;
    }

    return false;
}

/**
 * @brief Set uid to the new card
 * @param None
 * @return None
 */
bool Mifare_API::keycmd_set_uid(void)
{
    bool status = false;

    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial())
    {
        return false;
    }

    if (copy_buf != NULL && copy_buf_size == mfrc522.uid.size)
    {
        if (mfrc522Hack.MIFARE_SetUid(copy_buf, copy_buf_size, key, true))
        {
            status = true;
        }
    }

    mfrc522.PICC_HaltA(); // Halt PICC and re-select it.

    return status;
}