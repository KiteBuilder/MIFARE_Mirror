/* SPDX-License-Identifier: LGPL-2.1 */
#include "MFRC522DriverSPI.h"

/**
 * Writes a uint8_t to the specified register in the MFRC522DriverSPI chip.
 * The interface is described in the datasheet section 8.1.2.
 */
void MFRC522DriverSPI::PCD_WriteRegister(PCD_Register reg,    ///< The register to write to. One of the PCD_Register enums.
                                         uint8_t value            ///< The value to write.
                                        ) {
    uint8_t addr = (reg << 1) & 0x7E; // MSB == 0 is for writing. LSB is not used in address. Datasheet section 8.1.2.3.

     HAL_GPIO_WritePin(p_cs->gpio, p_cs->pin, GPIO_PIN_RESET);    // Select slave
    // When using SPI all addresses are shifted one bit left in the "SPI address uint8_t" (section 8.1.2.3)
    HAL_SPI_Transmit(p_spi, &addr, 1, HAL_MAX_DELAY);
    HAL_SPI_Transmit(p_spi, &value, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(p_cs->gpio, p_cs->pin, GPIO_PIN_SET);    // Release slave again
} // End PCD_WriteRegister()

/**
 * Writes a number of uint8_ts to the specified register in the MFRC522DriverSPI chip.
 * The interface is described in the datasheet section 8.1.2.
 */
void MFRC522DriverSPI::PCD_WriteRegister(PCD_Register reg,    ///< The register to write to. One of the PCD_Register enums.
                                         uint8_t count,            ///< The number of uint8_ts to write to the register.
                                         uint8_t *values        ///< The values to write. uint8_t array.
                                        ) {
    uint8_t addr = (reg << 1) & 0x7E; // MSB == 0 is for writing. LSB is not used in address. Datasheet section 8.1.2.3.

    HAL_GPIO_WritePin(p_cs->gpio, p_cs->pin, GPIO_PIN_RESET);    // Select slave
    HAL_SPI_Transmit(p_spi, &addr, 1, HAL_MAX_DELAY);
    for(uint8_t index = 0; index < count; index++) 
    {
        HAL_SPI_Transmit(p_spi, &values[index], 1, HAL_MAX_DELAY);
    }
    HAL_GPIO_WritePin(p_cs->gpio, p_cs->pin, GPIO_PIN_SET);    // Release slave again
} // End PCD_WriteRegister()

/**
 * Reads a uint8_t from the specified register in the MFRC522DriverSPI chip.
 * The interface is described in the datasheet section 8.1.2.
 */
uint8_t MFRC522DriverSPI::PCD_ReadRegister(PCD_Register reg    ///< The register to read from. One of the PCD_Register enums.
                                       ) {
    uint8_t value = 0;
    uint8_t addr = ((reg << 1) & 0x7E) | 0x80;  // MSB == 1 is for reading. LSB is not used in address. Datasheet section 8.1.2.3.

    HAL_GPIO_WritePin(p_cs->gpio, p_cs->pin, GPIO_PIN_RESET);      // Select slave
    HAL_SPI_Transmit(p_spi, &addr, 1, HAL_MAX_DELAY);
    HAL_SPI_Receive(p_spi, &value, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(p_cs->gpio, p_cs->pin, GPIO_PIN_SET);      // Release slave again

    return value;
} // End PCD_ReadRegister()

/**
 * Reads a number of uint8_ts from the specified register in the MFRC522DriverSPI chip.
 * The interface is described in the datasheet section 8.1.2.
 */
void MFRC522DriverSPI::PCD_ReadRegister(PCD_Register reg,    ///< The register to read from. One of the PCD_Register enums.
                                        uint8_t count,            ///< The number of uint8_ts to read.
                                        uint8_t *values,        ///< uint8_t array to store the values in.
                                        uint8_t rxAlign        ///< Only bit positions rxAlign..7 in values[0] are updated.
                                       ) {
  if(count == 0) {
    return;
  }
    uint8_t addr = ((reg << 1) & 0x7E) | 0x80;        // MSB == 1 is for reading. LSB is not used in address. Datasheet section 8.1.2.3.
    uint8_t index    = 0;              // Index in values array.
    HAL_GPIO_WritePin(p_cs->gpio, p_cs->pin, GPIO_PIN_RESET);      // Select slave
    
    HAL_SPI_Transmit(p_spi, &addr, 1, HAL_MAX_DELAY);   // Tell MFRC522 which address we want to read
    if(rxAlign) 
    {   // Only update bit positions rxAlign..7 in values[0]
        // Create bit mask for bit positions rxAlign..7
        uint8_t mask  = (uint8_t)(0xFF << rxAlign) & 0xFF;
        uint8_t value = 0;

        // Read value and tell that we want to read the same address again.
        HAL_SPI_TransmitReceive(p_spi, &addr, &value, 1, HAL_MAX_DELAY);
  
        // Apply mask to both current value of values[0] and the new data in value.
        values[0] = (values[0] & ~mask) | (value & mask);
        index++;
    }

    while(index < count - 1) 
    {
        HAL_SPI_TransmitReceive(p_spi, &addr, &values[index], 1, HAL_MAX_DELAY);        
        index++;
    }

    addr = 0;
    HAL_SPI_TransmitReceive(p_spi, &addr, &values[index], 1, HAL_MAX_DELAY);           

    HAL_GPIO_WritePin(p_cs->gpio, p_cs->pin, GPIO_PIN_SET);      // Release slave again
} // End PCD_ReadRegister()

/**
 * Chip hardware reset
 */
void MFRC522DriverSPI::PCD_HardwareReset()
{
    // Hardware reset
    HAL_GPIO_WritePin(p_rst->gpio, p_rst->pin, GPIO_PIN_RESET);
    HAL_Delay(50);
    HAL_GPIO_WritePin(p_rst->gpio, p_rst->pin, GPIO_PIN_SET);
    HAL_Delay(50);
}