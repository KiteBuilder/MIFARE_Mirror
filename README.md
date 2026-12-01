This project uses the MFRC522 library that was adopted for the STM32 platform.
The main idea was to create a device for editing MIFARE cards: R/W data blocks, change UIDs, change keys

1) UART CLI Interface
A set of CLI commands is available via the UART. USB Communication Device Class 
(Virtual COM Port) was used to connect to the PC UART interface.

Commands that currently supported:
________________________________________________________________________________________________________________
| Command  |                                        Description                                                |
________________________________________________________________________________________________________________
| get_uid  | Get UID from the card                                                                             |
________________________________________________________________________________________________________________
| save_uid | Save UID to the memory buffer                                                                     |
________________________________________________________________________________________________________________
| ld_blk   | Load block data to the memory buffer: (ld_blk FF FF FF FF FF FF FF 07 80 69 FF FF FF FF FF FF)    |
________________________________________________________________________________________________________________
| set_uid  | Set new UID: get it from the memory (get_uid) or set explicitly (get_uid AA BB CC DD)             |
________________________________________________________________________________________________________________
| set_key  | Set new key: set_key FF FF FF FF FF FF                                                            |
________________________________________________________________________________________________________________
| rd_sec   | Read sector: (rd_sec 0)                                                                           |
________________________________________________________________________________________________________________
| rd_blk   | Read block: (rd_blk 0) and save it in the memory buffer                                           |
________________________________________________________________________________________________________________
| wr_blk   | Write block: (wr_blk 0)                                                                           |
________________________________________________________________________________________________________________
| help     | Commands description                                                                              |
________________________________________________________________________________________________________________

2) Button interface 
Also was supported key button interface that was added to copy UID from one card to another: 
- Put card on the sensor and press the button. If UID readed and saved successfully the blue LED lights on.
- Puth another card on the sensor and press button again. If UID has been successfully written to the card
  the green LED lights on.
- Press button again to start copy/past UID operation again - blue and green LEDs off