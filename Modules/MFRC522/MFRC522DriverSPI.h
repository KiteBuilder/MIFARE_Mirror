/* SPDX-License-Identifier: LGPL-2.1 */
#pragma once

#include <MFRC522Driver.h>

#include <stm32f1xx_hal.h>

typedef struct{
    GPIO_TypeDef* gpio;
    uint16_t pin;
} MIFARE_SPI_Port;

class MFRC522DriverSPI : public MFRC522Driver {
public:
   
    /////////////////////////////////////////////////////////////////////////////////////
    // Basic interface functions for communicating with the MFRC522.
    /////////////////////////////////////////////////////////////////////////////////////
    void PCD_WriteRegister(PCD_Register reg, uint8_t value) override;
    void PCD_WriteRegister(PCD_Register reg, uint8_t count, uint8_t *values) override;
    uint8_t PCD_ReadRegister(PCD_Register reg) override;
    void PCD_ReadRegister(PCD_Register reg, uint8_t count, uint8_t *values, uint8_t rxAlign = 0) override;
    void PCD_HardwareReset() override;
        
    // Advanced init with custom chip select method, e.g. with i2c port expander or multiplexer.
    MFRC522DriverSPI(SPI_HandleTypeDef *p_handler, MIFARE_SPI_Port *p_port_cs, MIFARE_SPI_Port *p_port_rst) : 
                                                        MFRC522Driver(), p_cs(p_port_cs), p_rst(p_port_rst), p_spi(p_handler)
    {
        //p_spi = p_handler;
        //p_cs = p_port_cs;
        //p_rst = p_port_rst;
    }

protected:
    // Pins.
    MIFARE_SPI_Port *p_cs, *p_rst;
    // SPI communication.
    SPI_HandleTypeDef *p_spi;
};
