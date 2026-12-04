/**
 * \file IoDrvDocsCfg.h
 *
 * \brief General I/O Driver subsystem, ECU specific documentation.
 *
 * \section io_drv_cycle_times I/O Driver cycle times and update rates.
 *
 * \trace{11097864, Specification}
 * - The diagnosis for all inputs and outputs is executed with a period of **10 ms**.
 * - The diagnostic cycle time for the diagnostic state machine is **1 ms**. Periodic tests are run with a cycle
 *   time of **10 ms** (with a different set of tests being executed every **1 ms**).
 * - The sampling time of all analog inputs is fixed to **2 ms**.
 * - The status of the SENT interfaces is updated every **10 ms**.
 * - Outputs are subject to the timings as specified in the following table.
 *
 * | Driver   | Update Rate [ms] | CM Period [ms] |
 * | :------- | :--------------: | :------------: |
 * | DOP [HS] |        10        |       10       |
 * | DOP [LS] |        10        |        1       |
 * | LPO      |         x (1)    |        -       |
 * | PWM      |         1        |        1       |
 * | SSP      |        20        |        -       |
 * | SSW      |        10        |        -       |
 *
 * (1) The update rate of the \e LPOs can be configured using the function #IoDrvInit in the range
 * [#IO_DRV_LPO_CYCLE_TIME_MIN, #IO_DRV_LPO_CYCLE_TIME_MAX].
 *
 * \note The drivers will accept new output values with the specified *Update Rate* (except for _SSP_, see the following
 *       note). The *CM Period* specifies the period of the current measurement performed for the corresponding output,
 *       if supported.
 *
 * \note The update rate for the _SSP_ reflects the maximum time that it might take for the output voltage of the
 *       sensor supply to settle.
 * \endtrace
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_DOCS_CFG_H_FILE
#define IO_DRV_DOCS_CFG_H_FILE

/* Empty. */

#endif /* IO_DRV_DOCS_CFG_H_FILE */
