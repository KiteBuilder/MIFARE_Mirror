This project uses MFRC522 library that was adopted for the STM32 projects.
The main idea was to edit MIFARE cards: block's data, UIDs, duplicate cards and do it
with set of commands available through the UART CLI. USB Communication Device Class 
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
