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
  * @brief 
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
  * @brief 
  * @param None
  * @retval None
  */
bool Mifare_API::read_card_info(void)
{
    if ( !mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial() ) 
    {
        printf("Card not connected\n");
        return false;
    }
    return true;
}

/**
  * @brief 
  * @param None
  * @retval None
  */
bool Mifare_API::set_card_uid(uint8_t *uid, uint8_t len)
{
   bool status = false;

   if (len != mfrc522.uid.size)
   {
       printf("Incorrect length of UID (%d != %d)\n", len, mfrc522.uid.size);
   }
   else
   {
       if (mfrc522Hack.MIFARE_SetUid(uid, len, key, true))
       {
           printf("UID set - Success.\n");
           status = true;
       }
       else
       {
           printf("UID set - Failure!\n");
       }
   }

   return status;
}

/**
  * @brief Write block
  * @param None
  * @retval None
  */
bool Mifare_API::rd_card_blk(uint8_t cmd, uint8_t blk_addr, uint8_t *buf, uint8_t *buf_size)
{
    bool status = false;
    MFRC522::StatusCode rd_status;

    if(!read_card_info())
    {
        return status;
    }

    rd_status = mfrc522.PCD_Authenticate(MFRC522::PICC_Command::PICC_CMD_MF_AUTH_KEY_A, blk_addr, &key, &mfrc522.uid);
    if(rd_status != MFRC522::StatusCode::STATUS_OK) 
    {
        printf("Authentification failed! Status code:%d\n", rd_status);
    }
    else
    {
        rd_status = mfrc522.MIFARE_Read(blk_addr, buf, buf_size);
        if (rd_status != MFRC522::StatusCode::STATUS_OK) 
        {
            printf("Block:%02X. Read failed! Satatus code:%d\n", blk_addr, rd_status);
        }
        else
        {
            status = true;
        }
    }
    
    mfrc522.PCD_StopCrypto1();
    mfrc522.PICC_HaltA(); // Halt the PICC before stopping the encrypted session.

    return status;
}

/**
  * @brief Write block
  * @param None
  * @retval None
  */
bool Mifare_API::wr_card_blk(uint8_t cmd, uint8_t blk_addr, uint8_t *buf, uint8_t buf_size)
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
        printf("Authentification failed! Status code:%d\n", wr_status);
    }
    else
    {
        wr_status = mfrc522.MIFARE_Write(blk_addr, buf, buf_size);
        if (wr_status != MFRC522::StatusCode::STATUS_OK) 
        {
            printf("Block:%02X. Write failed! Satatus code:%d\n", blk_addr, wr_status);
        }
        else
        {
            printf("Block%02X write Success.\n", blk_addr);
            status = true;
        }
    }

    mfrc522.PCD_StopCrypto1();
    mfrc522.PICC_HaltA(); // Halt the PICC before stopping the encrypted session.    

    return status;
}

/**
  * @brief Get UID
  * @param None
  * @retval None
  */
void Mifare_API::cmd_get_uid_handler(void)
{
    if(!read_card_info())
    {
        return;
    }

    printf("UID:");
    for (uint32_t i = 0; i < mfrc522.uid.size; i++)
    {
        printf(" %02X", mfrc522.uid.uiduint8_t[i]);
    }
    printf(", SAK: %d", mfrc522.uid.sak);
    printf("\n");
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

        printf("saved UID:");
        for (uint32_t i = 0; i < mfrc522.uid.size; i++)
        {
            printf(" %02X", copy_buf[i]);
        }
        printf("\n");
    }
    else
    {
        printf("UID wasn't read!\n");
    }
}

/**
  * @brief Set UID
  * @param None
  * @retval None
  */
void Mifare_API::cmd_set_uid_handler(uint8_t *data, uint8_t len)
{
    if(!read_card_info())
    {
        return;
    }

    printf("old UID:");
    for (uint32_t i = 0; i < mfrc522.uid.size; i++)
    {
        printf(" %02X", mfrc522.uid.uiduint8_t[i]);
    }
    printf("\n");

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
        printf("There is no UID in the buffer and it was't explicitly specified.\n");
        return;
    }

    if(!read_card_info())
    {
        return;
    }

    printf("new UID:");
    for (uint32_t i = 0; i < mfrc522.uid.size; i++)
    {
        printf(" %02X", mfrc522.uid.uiduint8_t[i]);
    }
    printf("\n");
}

/**
  * @brief Set UID
  * @param None
  * @retval None
  */
void Mifare_API::cmd_set_key_handler(uint8_t *data, uint8_t len)
{
    if (len == MFRC522::MIFARE_Misc::MF_KEY_SIZE)
    {
        printf("New Key:");
        for (uint32_t i = 0; i < len; i++) {
            key.keyuint8_t[i] = data[i];
            printf(" %02X", key.keyuint8_t[i]);
        }
        printf("\n");
    }
    else
    {
        printf("Incorrect Key length %d, should be %d\n", len, MFRC522::MIFARE_Misc::MF_KEY_SIZE);
    }
}

/**
  * @brief Read Sector, four blocks, sixteen bytes
  * @param None
  * @retval None
  */
void Mifare_API::cmd_rd_sector_handler(uint8_t *data, uint8_t len)
{
    if (len == 0)
    {
        printf("Sector wasn't specified\n");
        return;
    }

    uint8_t sector = data[0];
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
        printf("Illegal sector input\n");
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
            printf("Block%02X:", block_addr);
            for (uint32_t i = 0; i < BLOCK_LEN; i++)
            {
                printf(" %02X", block_buf[i]);
            }
            printf("\n");
        }

        ++block_addr;
    }
}

/**
  * @brief Read card block
  * @param None
  * @retval None
  */
void Mifare_API::cmd_rd_blk_handler(uint8_t *data, uint8_t len)
{
   if (len == 0)
    {
        printf("Block wasn't specified\n");
        return;
    }

    uint8_t block_addr = data[0];
    uint8_t block_buf[BLOCK_LEN + 2];
    uint8_t block_cnt = sizeof(block_buf);;
    
    if (rd_card_blk(MFRC522::PICC_Command::PICC_CMD_MF_AUTH_KEY_A, block_addr, block_buf, &block_cnt))
    {
        printf("Block%02X:", block_addr);
        for (uint32_t i = 0; i < 16; i++)
        {
            printf(" %02X", block_buf[i]);
        }
        printf("\n");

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
        printf("Saved in memory\n");
    }
}

/**
  * @brief Write card block
  * @param None
  * @retval None
  */
 void Mifare_API::cmd_wr_blk_handler(uint8_t *data, uint8_t len)
 {
   if (len == 0)
    {
        printf("Block wasn't specified\n");
        return;
    }

    if (copy_buf != NULL && copy_buf_size == 16)
    {
        uint8_t block_addr = data[0];

        if (!wr_card_blk(MFRC522::PICC_Command::PICC_CMD_MF_AUTH_KEY_A, block_addr, copy_buf, copy_buf_size))
        {
            printf("Try authenticate with Key B\n");

            if(!read_card_info())
            {
                return;
            }
            
            wr_card_blk(MFRC522::PICC_Command::PICC_CMD_MF_AUTH_KEY_B, block_addr, copy_buf, copy_buf_size);
        }
    }
    else
    {
        printf("There is no data in the buffer.\n");
        return;
    }
 }

/**
  * @brief Load block 16 bytes to the memory buffer
  * @param None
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

        printf("loaded data block:");
        for (uint32_t i = 0; i < copy_buf_size; i++)
        {
            printf(" %02X", copy_buf[i]);
        }
        printf("\n");
    }
    else
    {
       printf("Incorrect block length %d, should be %d\n", len, BLOCK_LEN);
    }
}