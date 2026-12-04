# Branding Block (BRBL)

The Branding Block is a customizable configuration data block for the Bootloader. The BRBL stores information and overrides default settings. 

- build information
- BRBL versioning information
- custom UDS connection information
- custom settings for security access
- custom memory partition table
- custom DID table
- custom CAN configuration parameter
- custom Ethernet configuration (only for ECUs with Ethernet support)
- node ID
- encrypted for confidentiality and authenticity

## Files

```
Brbl
├── README.md
│
├── Template
│   └── Brbl.json
│
└───Tools
    ├── *.dll
    ├── targets.xml
    ├── public.key
    └── GenBRBL.exe
```

The folder `Template` contains an example JSON input file (`Brbl.json`). The folder `Tools` contains the necessary tools to generate a HEX file from a JSON input file. The DLLs in the folder are included by the tool `GenBRBL.exe`. The hardware types and memory regions of the ECUs are specified in the `targets.xml` file. It is recommended to keep the folder `Tools` as it is.

## Tooling

The content of the Branding Block is specified by a JSON file which needs to be *compiled* into a HEX file in order to flash it to an ECU.
The tool `GenBRBL.exe` takes such a JSON file as input and generates a HEX file.

Execute the following command to generate the BRBL HEX file:
``` batch
Tools/GenBRBL.exe -h $(_HW_TYPE_) -v $(_V_MAJOR_).$(_V_MINOR_).$(_V_PATCH_) -t Tools/targets.xml -k Tools/public.key -o $(_hex_file) -i $(_json_file)
```
- `_HW_TYPE_`: the ECU's hardware type (e.g. 0x0020080D for TTC 2310) which can be found in Tools/targets.xml
- `_V_MAJOR_`.`_V_MINOR_`.`_V_PATCH_`: version of the Bootloader which is running on the ECU (e.g. 4.0.0)
- `_hex_file`: name of output HEX file
- `_json_file`: name of input JSON file (e.g. `Template/Brbl.json`)

After the successful completion of the command, the resulting HEX file can be flashed on the ECU using the UdsDownloader.

## BRBL Entries

The input JSON file supports the following elements:

- `brbl_version`: version of BRBL (custom)
- `uds_connect_msg`: definition of UDS connect message
    - `timeout`: period in milliseconds for how long the Bootloader waits for a UDS connect message
    - `rid`: routine ID for the UDS connect message
- `secure_acc_settings`: custom settings for UDS service *SecurityAccess*
    - `req_seed_sub_func`: custom sub-function for *UDS SecurityAccess* "request seed" for security level 1 (application programming)
    - `send_key_sub_func`: custom sub-function for *UDS SecurityAccess* "send key" for security level 1 (application programming)
    - `seed_key_len`: length of *UDS SecurityAccess* seed and key in bytes (values 4 or 8 allowed)
- `sec_key_table`: Custom secret key table (stored encrypted on the ECU). If no key table is set, the default key is used.
    - `sec_key`: custom secret key entry (32-bit)
- `mem_part_table`: custom memory partition table
    - `addr`: memory partition start address
    - `size`: memory partition size in bytes
    - `id`: memory identifier of memory component (e.g. Flash, EEPROM) where the memory partition is defined in
    - `acc_form`: memory partition access form
    - `auth_lvl`: memory partition required authentication level (0 = no authentication required)
- `did_table`: custom DID table
    - `did`: data identifier of DID table entry
    - `data`: data of DID table entry. The data must be stored MSB first (Array index 0 -> MSB, index X -> LSB) and base64 encoded.
              Note: If the data shall contain a reference to a different DID (see 'is_data_ref') then the DID as a raw value has to
                    be base64 encoded and not as a string (e.g. base64(0xFF0A) -> correct, base64("0xFF0A") or base64("FF0A") -> incorrect).
    - `acc_op`: permitted access operation to data of DID:
        - 0 ... DID data can only be read
        - 1 ... DID data can only be written
        - 2 ... DID data can be read and written
    - `is_data_ref`: Indicates if the data is a reference to a different DID entry in the DID table.
                     If true, then a read or write operation accesses the data of the referenced DID entry (if present in the DID table).
                     This allows to access the same data with different DIDs and permitted data access operations
                     (e.g. 0xFD00 can only read and 0xFD01 can only write the same data).
- `can_config`: configuration parameter for CAN communication
    - `baudrate`: CAN baudrate configuration
        - `brp`: clock prescaler used on CAN frequency
        - `sjw`: synchronization jump width in Tq
		- `tseg1`: number of Tq to use for `Prop_Seg + Phase_Seg1
		- `tseg2`: number of Tq to use for `Phase_Seg2
    - `can_fd_enable`: flag specifying if CAN FD is enabled
	- `data_baudrate` : CAN FD data baudrate configuration (only relevant if CAN FD is enabled)
        - `brp`: clock prescaler used on CAN frequency
        - `sjw`: synchronization jump width in Tq
		- `tseg1`: number of Tq to use for `Prop_Seg + Phase_Seg1
		- `tseg2`: number of Tq to use for `Phase_Seg2
    - `channel`: the channel used for CAN communication (e.g. set to 0 for CAN0)
    - `uds_on_can_rx_id`: the CAN identifier used for download direction (diagnostic tester -> target)
        - `extended`: Type of CAN identifier to be used. Valid values are:
            - 0 ... standard CAN identifier is used
            - 1 ... extended CAN identifier is used
        - `id`: CAN identifier (LSB must start at bit 0):
            - bit 0-10 ... if standard CAN identifier is used
            - bit 0-28 ... if extended CAN identifier is used
    - `uds_on_can_tx_id`: CAN identifier used for upload direction (target -> diagnostic tester)
        - `extended` / `id`: see description for `uds_on_can_rx_id`
    - `uds_on_can_func_rx_id`: CAN identifier used for download direction (diagnostic tester -> target)
        - `extended` / `id`: see description for `uds_on_can_rx_id`
    - `abrd_cfg`: Automatic baudrate detection (ABRD) configuration. If the element is not present, ABRD is disabled.
        - `abrd_timeout`: listening window timeout in milliseconds
	- `node_id`: The unique Node-ID used to identify nodes of a CODESYS application. Only values from 0 to 191 are allowed.
				 NOTE: If \e dynamic_addr_enable is enabled, this field acts as the Node-ID base.
					   Bootloader versions earlier than 5.6.X support node IDs only in the range 0–127.
					   Starting with bootloader version 5.6.X, the range has been extended to 0–191.
	- `dynamic_addr_enable`: If enabled, the Node-ID is determined based on ECU specific Node-ID modifier pins 
							 and added to the value of node_id.
                             NOTE: This element is supported starting from bootloader version 5.6.X onward.

As a starting point, the template JSON file (`Template/Brbl.json`) can be used.

## Upcoming Features

The following features are planned for upcoming BRBL releases:
- configuration parameters for Ethernet
- configuration parameters for Node-ID/Dynamic Addressing Support
