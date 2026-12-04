// clang-format off
/**
 * \file TtEcuSmuCfg.h
 *
 * \brief Variant specific definitions for alarms of the Safety Management Unit (SMU).
 *
 * \section tt_ecu_smu_alarms Safety Management Unit (SMU) alarm configuration
 *
 * \trace{11091143, Specification}
 * The Ttc2390 uses the following SMU alarm configuration.
 * - An _x_ indicates alarms for which the SMU activates its fault state and therefore the ECU enters the safe state.
 * - _x/RST_ indicates that the SMU enters the FAULT state and triggers a reset for the specified alarm.
 *
 * |  Bit  |  ALM0  |  ALM1  |  ALM2  |  ALM3  |  ALM4  |  ALM5  |  ALM6   |   ALM7   |   ALM8   | ALM9  | ALM10  | ALM11 | ALM20 | ALM21 |
 * | :---: | :----: | :----: | :----: | :----: | :----: | :----: | :-----: | :------: | :------: | :---: | :----: | :---: | :---: | :---: |
 * |   0   |   x    |   x    |   x    |   x    |   x    |   x    |    x    |          |    x     |   x   |   x    |   x   |       |       |
 * |   1   |   x    |   x    |   x    |   x    |   x    |   x    |         |    x     |    x     |   x   |   x    |   x   |       |       |
 * |   2   |   x    |   x    |   x    |   x    |   x    |   x    |    x    |    x     |    x     |       |   x    |   x   |       |       |
 * |   3   |        |        |        |        |        |        |         |          |    x     |   x   |   x    |   x   |       |       |
 * |   4   |   x    |   x    |   x    |   x    |   x    |   x    |    x    |          |    x     |       |   x    |   x   |   x   |       |
 * |   5   |   x    |   x    |   x    |   x    |   x    |   x    |    x    |          |    x     |   x   |   x    |   x   |   x   |       |
 * |   6   |        |        |        |        |        |        |    x    |          |          |       |   x    |   x   |   x   |       |
 * |   7   |   x    |   x    |   x    |   x    |   x    |   x    |    x    |          |          |       |   x    |   x   |   x   |   x   |
 * |   8   |   x    |   x    |   x    |   x    |   x    |   x    |    x    |          |          |       |   x    |   x   |   x   |   x   |
 * |   9   |        |        |        |        |        |        |         |          |          |       |   x    |   x   |   x   |   x   |
 * |  10   |   x    |   x    |   x    |   x    |   x    |   x    |         |          |    x     |       |   x    |       |   x   |   x   |
 * |  11   |   x    |   x    |   x    |   x    |   x    |   x    |    x    |          |    x     |       |   x    |       |   x   |       |
 * |  12   |        |        |        |        |        |        |    x    |    x     |    x     |       |   x    |   x   |   x   |       |
 * |  13   |   x    |   x    |   x    |   x    |   x    |   x    |         |    x     |    x     |       |   x    |   x   |   x   |       |
 * |  14   |   x    |   x    |   x    |   x    |   x    |   x    |         |    x     |    x     |       |   x    |       |   x   |       |
 * |  15   |        |        |        |        |        |        |         |    x     |    x     |   x   |   x    |       |   x   |   x   |
 * |  16   |        |        |        |        |        |        |         |    x     |  x/RST   |       |   x    |       |       |   x   |
 * |  17   |        |        |        |        |        |        |         |          |          |       |   x    |       |       |       |
 * |  18   |        |        |        |        |        |        |         |    x     |    x     |       |        |       |       |       |
 * |  19   |        |        |        |        |        |        |         |    x     |          |       |        |       |       |       |
 * |  20   |        |        |        |        |        |        |    x    |    x     |    x     |       |        |       |       |       |
 * |  21   |        |        |        |        |        |        |    x    |          |    x     |       |   x    |       |       |       |
 * |  22   |   x    |   x    |   x    |   x    |   x    |   x    |         |    x     |    x     |       |   x    |       |       |       |
 * |  23   |   x    |   x    |   x    |   x    |   x    |   x    |    x    |    x     |    x     |       |        |       |       |       |
 * |  24   |        |        |        |        |        |        |    x    |    x     |          |       |        |       |       |       |
 * |  25   |        |        |        |        |        |        |    x    |    x     |          |       |        |       |       |       |
 * |  26   |        |        |        |        |        |        |         |    x     |          |       |        |       |       |       |
 * |  27   |        |        |        |        |        |        |         |    x     |          |       |        |       |       |       |
 * |  28   |        |        |        |        |        |        |         |    x     |          |       |        |       |       |       |
 * |  29   |        |        |        |        |        |        |         |    x     |          |       |        |       |       |       |
 * |  30   |        |        |        |        |        |        |         |    x     |    x     |       |        |       |       |       |
 * |  31   |        |        |        |        |        |        |         |    x     |    x     |       |        |       |       |       |
 * |       |        |        |        |        |        |        |         |          |          |       |        |       |       |       |
 * |  HEX  | C06DB7 | C06DB7 | C06DB7 | C06DB7 | C06DB7 | C06DB7 | 3B019F5 | FFDDF006 | C0F5FC3F | 802B  | 63FFFF | 33FF  | FFF0  | 18780 |
 *
 * \note The last row _HEX_ is used internally to verify that the alarm configuration indeed matches the documentation.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */
// clang-format on

#ifndef TT_ECU_SMU_CFG_H_FILE
#define TT_ECU_SMU_CFG_H_FILE

// Empty.

#endif /* TT_ECU_SMU_CFG_H_FILE */