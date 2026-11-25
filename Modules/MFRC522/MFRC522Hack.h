/* SPDX-License-Identifier: LGPL-2.1 */
#pragma once

#include <MFRC522v2.h>

class MFRC522Hack {
private:
    using StatusCode = MFRC522Constants::StatusCode;
    using PICC_Command = MFRC522Constants::PICC_Command;
    MFRC522 &_device;
    bool _logErrors;

public:
    MFRC522Hack(MFRC522 &device, const bool logErrors) : _device(device) 
    {
        _logErrors = logErrors;
    };
    
    bool MIFARE_OpenUidBackdoor(void) const;
    
    bool MIFARE_SetUid(const uint8_t *const newUid, const uint8_t uidSize, MFRC522::MIFARE_Key &key, bool withBackdoor) const;
    
    bool MIFARE_UnbrickUidSector(void) const;
};
