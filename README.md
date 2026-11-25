This project used MFRC522 library that adopted for the STM32 projects.
The idea was to edit MIFARE cards: block's data, UIDs, duplicate cards and do it
with set of commands available through UART CLI. To connect to PC UART
was used USB Communication Device Class (Virtual COM Port).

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
| set_uid  | Set new UID: get from the memory (get_uid) or set explicitly (get_uid AA BB CC DD)                |
________________________________________________________________________________________________________________
| set_key  | Set new key: set_key FF FF FF FF FF FF                                                            |
________________________________________________________________________________________________________________
| rd_sec   | Read sector: (rd_sec 0)                                                                           |
________________________________________________________________________________________________________________
| rd_blk   | Read block: (rd_blk 0) and save in the memory buffer                                              |
________________________________________________________________________________________________________________
| wr_blk   | Write block: (wr_blk 0)                                                                           |
________________________________________________________________________________________________________________
| help     | Command's description                                                                             |
________________________________________________________________________________________________________________
