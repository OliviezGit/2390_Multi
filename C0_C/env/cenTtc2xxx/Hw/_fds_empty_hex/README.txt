If an application tries to access flash addresses that have not been written to(including erase without following write) TTC2xxx controller might run into trap.
The *emptyfds.hex files can be flashed to write '0' to the flash memory addresses that can be used for factory default settings to avoid the trap if no proper FDS are yet flashed


