/**
 * \file TtTrap.h
 *
 * \brief Trap handling, types.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_TRAP_H_FILE
#define TT_TRAP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtBsp.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Decoded trap type.
 *
 * The trap type is defined by its class and Trap Identification Number (TIN). This type combines the class and TIN
 * into a single value to identify the trap.
 *
 * Please refer to the "Trap descriptions" chapter in \ref doc_ref "[TRIC-162P-CORE]" for additional details.
 */
typedef enum
{
    E_TT_TRAP_UNKNOWN = 0,
    /* Class 0 - MMU */
    E_TT_TRAP_C0_T0_VAF, /**< Synch. HW Virtual Address Fill. */
    E_TT_TRAP_C0_T1_VAP, /**< Synch. HW Virtual Address Protection. */
    /* Class 1 - Internal Protection Traps */
    E_TT_TRAP_C1_T1_PRIV, /**< Synch. HW Privileged Instruction. */
    E_TT_TRAP_C1_T2_MPR,  /**< Synch. HW Memory Protection Read. */
    E_TT_TRAP_C1_T3_MPW,  /**< Synch. HW Memory Protection Write. */
    E_TT_TRAP_C1_T4_MPX,  /**< Synch. HW Memory Protection Execution. */
    E_TT_TRAP_C1_T5_MPP,  /**< Synch. HW Memory Protection Peripheral Access. */
    E_TT_TRAP_C1_T6_MPN,  /**< Synch. HW Memory Protection Null Address. */
    E_TT_TRAP_C1_T7_GRWP, /**< Synch. HW Global Register Write Protection. */
    /* Class 2 - Instruction Errors */
    E_TT_TRAP_C2_T1_IOPC, /**< Synch. HW Illegal Opcode. */
    E_TT_TRAP_C2_T2_UOPC, /**< Synch. HW Unimplemented Opcode. */
    E_TT_TRAP_C2_T3_OPD,  /**< Synch. HW Invalid Operand specification. */
    E_TT_TRAP_C2_T4_ALN,  /**< Synch. HW Data Address Alignment. */
    E_TT_TRAP_C2_T5_MEM,  /**< Synch. HW Invalid Local Memory Address. */
    /* Class 3 - Context Management */
    E_TT_TRAP_C3_T1_FCD,  /**< Synch. HW Free Context List Depletion (FCX = LCX). */
    E_TT_TRAP_C3_T2_CDO,  /**< Synch. HW Call Depth Overflow. */
    E_TT_TRAP_C3_T3_CDU,  /**< Synch. HW Call Depth Underflow. */
    E_TT_TRAP_C3_T4_FCU,  /**< Synch. HW Free Context List Underflow (FCX = 0). */
    E_TT_TRAP_C3_T5_CSU,  /**< Synch. HW Call Stack Underflow (PCX = 0). */
    E_TT_TRAP_C3_T6_CTYP, /**< Synch. HW Context Type (PCXI.UL wrong). */
    E_TT_TRAP_C3_T7_NEST, /**< Synch. HW Nesting Error: RFE with non-zero call depth. */
    /* Class 4 - System Bus and Peripheral Errors */
    E_TT_TRAP_C4_T1_PSE, /**< Synch. HW Program Fetch Synchronous Error. */
    E_TT_TRAP_C4_T2_DSE, /**< Synch. HW Data Access Synchronous Error. */
    E_TT_TRAP_C4_T3_DAE, /**< Asynch. HW Data Access Asynchronous Error. */
    E_TT_TRAP_C4_T4_CAE, /**< Asynch HW Coprocessor Trap Asynchronous Error. */
    E_TT_TRAP_C4_T5_PIE, /**< Synch HW Program Memory Integrity Error. */
    E_TT_TRAP_C4_T6_DIE, /**< Asynch HW Data Memory Integrity Error. */
    E_TT_TRAP_C4_T7_TAE, /**< Asynch HW Temporal Asynchronous Error */
    /* Class 5 - Assertion Traps */
    E_TT_TRAP_C5_T1_OVF,  /**< Synch. SW Arithmetic Overflow. */
    E_TT_TRAP_C5_T2_SOVF, /**< Synch. SW Sticky Arithmetic Overflow. */
    /* Class 6 - System Call */
    E_TT_TRAP_C6_SYS, /**< Synch. SW System Call. */
    /* Class 7 - Non-Maskable Interrupt */
    E_TT_TRAP_C7_T0_NMI, /**< Asynch. HW Non-Maskable Interrupt. */
} TtTrapType;

/**
 * \brief CPUx Data Synchronous Error Trap Register (DSTR).
 *
 * The contents of this register provide additional information for \b synchronous traps.
 *
 * - Scratch range error.
 *      A scratch Range Error occurs whenever an access to the data scratch is outside the range of the SRAM.
 * - Global Address Error.
 *      Load or store to local code scratch address outside of the lower 1 MByte.
 * - Load Bus Error.
 *      A Load Bus Error will be set whenever the SRI flags an error due a load from external memory.
 * - Local DLMU Range Error.
 *      This error occurs whenever an access to the local DLMU region is outside the physically implemented memory.
 * - Cache Refill Error.
 *      A Cache Refill Error will be set whenever the SRI flags an error due a cache refill from external memory.
 * - DTAG MSIST Error.
 *      Access to memory mapped DTAG range outside of physically implemented memory.
 * - Load Overlay Error.
 *      Load to invalid overlay address.
 * - Segment Difference Error.
 *      Load or store access where base address is in different segment to access address.
 * - Segment Crossing Error.
 *      Load or store access across segment boundary.
 * - CSFR Access Error.
 *      Load or store to local CSFR space.
 * - Memory Protection Error.
 *      Data access violating memory protection.
 * - Context Location Error.
 *      Context operation to invalid location.
 * - Alignment Error.
 *      Data access causing alignment error.
 */
typedef union
{
    /** Bit-wise access. */
    struct
    {
        uint32 sre  : 1; /**< [0] Scratch range error. */
        uint32 gae  : 1; /**< [1] Global Address Error. */
        uint32 lbe  : 1; /**< [2] Load Bus Error. */
        uint32 dre  : 1; /**< [3] Local DLMU Range Error. */
        uint32      : 2; /**< [5:4] Reserved. */
        uint32 cre  : 1; /**< [6] Cache Refill Error. */
        uint32      : 7; /**< [13:7] Reserved. */
        uint32 dtme : 1; /**< [14] DTAG MSIST Error. */
        uint32 loe  : 1; /**< [15] Load Overlay Error. */
        uint32 sde  : 1; /**< [16] Segment Difference Error. */
        uint32 sce  : 1; /**< [17] Segment Crossing Error. */
        uint32 cac  : 1; /**< [18] CSFR Access Error. */
        uint32 mpe  : 1; /**< [19] Memory Protection Error. */
        uint32 cle  : 1; /**< [20] Context Location Error. */
        uint32      : 3; /**< [23:21] Reserved. */
        uint32 aln  : 1; /**< [24] Alignment Error. */
        uint32      : 7; /**< [31:25] Reserved. */
    } b;
    uint32 u; /**< Unsigned access. */
} TtTrapDstrType;

/**
 * \brief CPUx Data Asynchronous Error Trap Register (DATR).
 *
 * The contents of this register provide additional information for \b asynchronous traps. The bits in the \e DATR
 * register are updated for the following conditions:
 *
 * - Store Bus Error.
 *      An error on the bus for an external accesses due to a store .
 * - Cache Writeback Error.
 *      An error on the bus due to a cache writeback.
 * - Cache Flush Error.
 *      An error from the bus due to a cache flush.
 * - Store Overlay Error.
 *      An error generated by the overlay system during a load.
 */
typedef union
{
    /** Bit-wise access. */
    struct
    {
        uint32     : 3;  /**< [2:0] Reserved. */
        uint32 sbe : 1;  /**< [3] Store Bus Error. */
        uint32     : 5;  /**< [8:4] Reserved. */
        uint32 cwe : 1;  /**< [9] Cache Writeback Error. */
        uint32 cfe : 1;  /**< [10] Cache Flush Error. */
        uint32     : 3;  /**< [13:11] Reserved. */
        uint32 soe : 1;  /**< [14] Store Overlay Error. */
        uint32     : 17; /**< [31:15] Reserved. */
    } b;
    uint32 u; /**< Unsigned access. */
} TtTrapDatrType;

/**
 * \brief CPUx Previous Context Information Register (PXCI).
 *
 * Also known as "Link Word".
 *
 * \note The \e pcxo and \e pxcs fields form the pointer \e PCX, which points to the CSA of the previous context.
 *
 * \note The flag \e pie indicates the state of the interrupt enable bit \e ICR.IE for the interrupted task.
 *       The field \e pcpn Contains the priority level number of the interrupted task.
 */
typedef union
{
    /** Bit-wise access. */
    struct
    {
        uint32 pxco : 16; /**< [15:0] Previous Context Pointer Offset Field. */
        uint32 pxcs : 4;  /**< [19:16] Previous Context Pointer Segment Address. */
        uint32 ul   : 1;  /**< [20] Upper or Lower Context Tag; 0 = lower, 1 = upper. */
        uint32 pie  : 1;  /**< [21] Previous Interrupt Enable. */
        uint32 pcpn : 8;  /**< [29:22] Previous CPU Priority Number. */
        uint32      : 2;  /**< [31:30] Reserved. */
    } b;
    uint32 u; /**< Unsigned access. */
} TtTrapPcxiType;

/**
 * \brief CPUx Program Status Word (PSW).
 *
 * User Status Bits (USB)
 * ----------------------
 *
 * - The \e c carry bit is set to 1 if the result has generated a \e carry_out.
 * - The \e v overflow bit is set to 1 if the result exceeds the maximum or minimum signed or unsigned value.
 * - The \e sv \e sticky overflow bit is always set to 1 if the \e v overflow bit is set, otherwise it reflects the
 *   previous value of the \e v overflow bit.
 * - The \e sav \e sticky advanced overflow bit is always set to 1 if the \e av advanced overflow bit is set, otherwise
 *   it reflects the previous value of the \e av advanced overflow bit.
 *
* \note Programming note for the \e v (Overflow) and \e av (Advanced Overflow) Status Bits:
 *      Because the TriCore Instruction Set contains many compound instructions, e.g., \e MULR, \e MAC, \e ABSDIF, it is
 *      necessary to understand \e when the overflow flags are computed. The \e av and \e v flags are computed on the
 *      final operation, except in the case of instructions with saturation, then it is always before saturation.
 *      Saturation is not part of the operation as such, but is the resulting effect (chosen by the user) of an overflow
 *      situation.


 * Call Depth Counter
 * ------------------
 *
 * The call depth counter \e cdc consists of two variable width subfields. The first subfield consists of a string of
 * zero or more initial 1 bits, terminated by the first 0 bit. The remaining bits form the second subfield \e CDC.COUNT
 * which constitutes the Call Depth Count value. The count value is incremented on each Call and is decremented on a
 * Return.

 * - \e 0ccccccB : 6-bit counter; trap on overflow.
 * - \e 10cccccB : 5-bit counter; trap on overflow.
 * - \e 110ccccB : 4-bit counter; trap on overflow.
 * - \e 1110cccB : 3-bit counter; trap on overflow.
 * - \e 11110ccB : 2-bit counter; trap on overflow.
 * - \e 111110cB : 1-bit counter; trap on overflow.
 * - \e 1111110B : Trap every call (Call Trace mode).
 * - \e 1111111B : Disables Call Depth Counting.
 *
 * When the call depth count \e CDC.COUNT overflows a trap #E_TT_TRAP_C3_T2_CDO is generated. The call depth count
 * can be temporarily disabled via the \e cde bit, it is automatically reenabled after the execution of the next Call
 * instruction.
 *
 *
 * Global Address Register Write Permission
 * ----------------------------------------
 *
 * The Global Address Register Write Permission \e gw determines whether the current execution thread has permission to
 * modify the global address registers. Most tasks and ISRs use the global address registers as "read only" registers,
 * pointing to the global literal pool and key data structures. However a task or ISR can be designated as the "owner"
 * of a particular global address register, and is allowed to modify it.
 *
 * The system designer must determine which global address variables are used with sufficient frequency and/or in
 * sufficiently time critical code to justify allocation to a global address register. By compiler convention, the
 * global address register \e A[0] is reserved as the base register for short form loads and stores. Register \e A[1] is
 * also reserved for compiler use. Registers \e A[8] and \e A[9] are not used by the compiler, and are available for
 * holding critical system address variables.
 *
 * The bit \e gw defines the access permission to the global addresses:
 * - The value 0 indicates that the write permission to the global registers _A[0], A[1], A[8], A[9]_ is \b disabled.
 * - The value 1 indicates that the write permission to the global registers _A[0], A[1], A[8], A[9]_ is \b enabled.
 *
 * See also, #E_TT_TRAP_C1_T7_GRWP.
 *
 *
 * Interrupt Stack Control
 * -----------------------
 *
 * The Interrupt Stack Control \e is determines if the current execution thread is using the shared global (interrupt)
 * stack or a user stack.
 *
 * - Value \b 0 indicates that the executing task is using the \b user stack.
 *   If an interrupt is taken, then the stack pointer register is loaded from the \e ISP register before execution
 *   starts at the first instruction of the Interrupt Service Routine (ISR).
 *
 * - Value \b 1 indicates that the executing task is using the \b interrupt stack.
 *   If an interrupt is taken, then the current value of the stack pointer is used by the ISR.
 *
 *
 * Access Privilege Level Control (I/O Privilege)
 * ----------------------------------------------
 *
 * The I/O Privilege \e io determines the access level to special function registers and peripheral devices.
 * Value 3 is reserved, the other values indicate the corresponding privilege level of the executing task:
 *
 * - User-0 Mode (value 0)
 *   No peripheral access. Access to memory regions with the peripheral space attribute are prohibited and results in a
 *   \e PSE or \e MPP trap. This access level is given to tasks that need not directly access peripheral devices, i.e.,
 *   all user tasks use this mode. Tasks at this level do not have permission to enable or disable interrupts.
 *
 * - User-1 Mode (value 1)
 *   Regular peripheral access. Enables access to common peripheral devices that are not specially protected, including
 *   read/write access to serial I/O ports, read access to timers, and access to most I/O status registers. Only I/O
 *   Driver tasks should use this privilege level. Tasks at this level may disable interrupts.
 *
 * - Supervisor Mode (value 2)
 *   Enables access to all peripheral devices. It enables read/write access to core registers and protected peripheral
 *   devices. Tasks at this level may disable interrupts. I/O Driver tasks temporarily execute specific actions in
 *   supervisor mode, no task must use this mode as default mode.
 *
 *
 * Protection Register Set
 * -----------------------
 *
 * The \e prs and \e prs2 form the Protection Register Set (PRS), which selects the active Data and Code Memory PRS
 * specified in the system configuration. The memory protection register values control load, store and instruction
 * fetches within the current process. The \e prs values 111b and 110b are reserved.
 *
 *
 * Safe Task Identifier
 * --------------------
 *
 * This identifier is not used by PXROS and not implemented by the I/O Driver. It is a feature that allows the CPU to
 * identify itself with a different master tag ID.
 */
typedef union
{
    /** Bit-wise access. */
    struct
    {
        uint32 cdc  : 7; /**< [6:0] Call Depth Counter. */
        uint32 cde  : 1; /**< [7] Call Depth Count Enable. */
        uint32 gw   : 1; /**< [8] Global Address Register Write Permission. */
        uint32 is   : 1; /**< [9] Interrupt Stack Control. */
        uint32 io   : 2; /**< [11:10] Access Privilege Level Control (I/O Privilege). */
        uint32 prs  : 2; /**< [13:12] Protection Register Set. */
        uint32 s    : 1; /**< [14] Safe Task Identifier. */
        uint32 prs2 : 1; /**< [15] Protection Register Set MSB (most significant bit of \e prs). */
        uint32      : 8; /**< [23:16] Reserved. */

        /** User Mode Bits. */
        struct
        {
            uint32     : 3; /**< [26:24] Reserved. */
            uint32 sav : 1; /**< [27] Sticky advanced overflow (see note).*/
            uint32 av  : 1; /**< [28] Advanced overflow (see note).*/
            uint32 sv  : 1; /**< [29] Sticky overflow.*/
            uint32 v   : 1; /**< [30] Overflow.*/
            uint32 c   : 1; /**< [31] Carry. */
        } usb;
    } b;
    uint32 u; /**< Unsigned access. */
} TtTrapPswType;

/**
 * \brief CPUx Interrupt Control Register.
 */
typedef union
{
    /** Bit-wise access. */
    struct
    {
        uint32 ccpn : 8; /**< [7:0] Current CPU Priority Number - CCPN (rwh). */
        uint32      : 7; /**< [14:8] Reserved. */
        uint32 ie   : 1; /**< [15:15] Global Interrupt Enable Bit - IE (rwh). */
        uint32 pipn : 8; /**< [23:16] Pending Interrupt Priority Number - PIPN (rh). */
        uint32      : 8; /**< [31:24] Reserved. */
    } b;
    uint32 u; /**< Unsigned access. */
} TtTrapIcrType;

/**
 * \brief CPUx Context Safe Area.
 *
 * The CPU uses a uniform context-switching method for function calls, interrupts and traps. In all cases the upper
 * context of the task is automatically saved and restored by hardware.
 *
 * Saving and restoring of the \b lower context may be \b optionally performed by software. Therefore, a \e lower
 * context may only exist if it has been explicitly stored in SW.
 *
 * \note One context safe area can hold exactly on upper \b or lower context. The type of context that is stored is
 *       indicated by the "link word" \e pcxi.b.ul of the \b NEXT CSA, i.e., if \e pcxi.b.ul of the \b NEXT CSA is 0,
 *       then \e this CSA contains the lower context (see also, #TtTrapPcxiType).
 *
 * CSAs are linked together through the link word stored in \e pcxi (refer to #TtTrapPcxiType).
 *
 * \note \e A[0] and \e A[1] are reserved for compiler use, registers \e A[8] and \e A[9] are not used by the compiler
 *       and are available for holding critical system address variables. These registers are not part of the context
 *       partition and therefore note saved/stored across calls.
 *
 * \note The TriCore uses eight registers \e D[4] through \e D[7], and \e A[4] through \e A[7] to pass up to four
 *       non-pointer arguments and up to four pointer arguments from the caller to the called routine. Arguments beyond
 *       those that can be passed in registers are passed on the stack, at the bottom (low address end) of the caller's
 *       stack frame.
 *
 * \attention The field \e pcxi contains the CSA information of the \b PREVIOUS context, i.e., the context that is
 *            obtained when calculating the effective address using \e pcxi.pxco and \e pcxi.pxcs. Whether the
 *            \e current CSA is a lower or an upper context must be known.
 *
 * \note The return address register \e A[11] can contains different location information:
 *       - For a function  call, \e A[11] contains the function return address.
 *       - For a synchronous trap, \e A[11] contains the PC of the instruction which raised the trap.
 *       - For a SYSCALL and an asynchronous trap or an interrupt, \e A[11] contains the PC of the next instruction to
 *         be executed.
 */
typedef union
{
    /** Interpretation as upper context. */
    struct
    {
        TtTrapPcxiType pcxi; /**< \b Previous Context Information Register. */
        TtTrapPswType psw;   /**< Program Status Word. */

        uint32 a10; /**< Stack pointer (SP). */
        uint32 a11; /**< Return address (RA) for \e CALL, \e JL, \e JLA, and \e JLI. */
        uint32 d8;
        uint32 d9;
        uint32 d10;
        uint32 d11;
        uint32 a12;
        uint32 a13;
        uint32 a14;
        uint32 a15; /**< Implicit base address register for many 16-bit load/store instructions. */
        uint32 d12;
        uint32 d13;
        uint32 d14;
        uint32 d15; /**< Implicit data register for many 16-bit instructions, TIN for traps. */
    } upper;

    /** Interpretation as lower context. */
    struct
    {
        TtTrapPcxiType pcxi; /**< Previous Context Information Register. */

        uint32 a11; /**< Return address (RA). */
        uint32 a2;  /**< 64-bit pointer return value or up to 32-bit pointer return value. */
        uint32 a3;  /**< 64-bit pointer return value. */
        uint32 d0;
        uint32 d1;
        uint32 d2; /**< 64-bit scalar/structure return value E[2] or up to 32-bit scalar/structure return value. */
        uint32 d3; /**< 64-bit scalar/structure return value E[2]. */
        uint32 a4; /**< Pointer argument. */
        uint32 a5; /**< Pointer argument. */
        uint32 a6; /**< Pointer argument. */
        uint32 a7; /**< Pointer argument. */
        uint32 d4; /**< 32-bit non-pointer argument 1 or 64-bit non-pointer argument E[4] 1. */
        uint32 d5; /**< 32-bit non-pointer argument 2 or 64-bit non-pointer argument E[4] 1. */
        uint32 d6; /**< 32-bit non-pointer argument 3 or 64-bit non-pointer argument E[6] 2. */
        uint32 d7; /**< 32-bit non-pointer argument 4 or 64-bit non-pointer argument E[6] 2. */
    } lower;
} TtTrapCsaType;

/**
 * \brief CPUx core dump.
 *
 * \note This coredump only contains selected registers.
 */
typedef struct
{
    /** Core Special Function Registers. */
    struct
    {
        uint32 pc;           /**< Program Counter. */
        TtTrapPswType psw;   /**< Program Status Word. */
        TtTrapPcxiType pcxi; /**< Previous Context Information Register. */
        TtTrapIcrType icr;   /**< Interrupt Control Register. */

        uint32 syscon; /**< System Configuration Register. */
        uint32 cpuId;  /**< Identification Register TC1.6.2P. */
        uint32 coreId; /**< Core Identification Register. */
        uint32 biv;    /**< Base Interrupt Vector Table Pointer. */
        uint32 btv;    /**< Base Trap Vector Table Pointer. */
        uint32 isp;    /**< Interrupt Stack Pointer. */
        uint32 fcx;    /**< Free CSA List Head Pointer. */
        uint32 lcx;    /**< Free CSA List Limit Pointer. */
        uint32 cusId;  /**< Customer ID register. */
        uint32 compat; /**< Compatibility Control Register. */
        uint32 smacon; /**< SIST Mode Access Control Register. */

        uint32 dcon0; /**< Data Memory Control Register. */
        uint32 dcon2; /**< Data Memory Control Register 2. */

        uint32 pcon0; /**< CPUx Program Control 0. */
        uint32 pcon1; /**< CPUx Program Control 1. */
        uint32 pcon2; /**< CPUx Program Control 2. */
    } cfsr;

    /** General Purpose Registers. */
    struct
    {
        uint32 d0;  /**< Data General Purpose Register 0. */
        uint32 d1;  /**< Data General Purpose Register 1. */
        uint32 d2;  /**< Data General Purpose Register 2. */
        uint32 d3;  /**< Data General Purpose Register 3. */
        uint32 d4;  /**< Data General Purpose Register 4. */
        uint32 d5;  /**< Data General Purpose Register 5. */
        uint32 d6;  /**< Data General Purpose Register 6. */
        uint32 d7;  /**< Data General Purpose Register 7. */
        uint32 d8;  /**< Data General Purpose Register 8. */
        uint32 d9;  /**< Data General Purpose Register 9. */
        uint32 d10; /**< Data General Purpose Register 10. */
        uint32 d11; /**< Data General Purpose Register 11. */
        uint32 d12; /**< Data General Purpose Register 12. */
        uint32 d13; /**< Data General Purpose Register 13. */
        uint32 d14; /**< Data General Purpose Register 14. */
        uint32 d15; /**< Data General Purpose Register 15. */
        uint32 a0;  /**< Address General Purpose Register 0. */
        uint32 a1;  /**< Address General Purpose Register 1. */
        uint32 a2;  /**< Address General Purpose Register 2. */
        uint32 a3;  /**< Address General Purpose Register 3. */
        uint32 a4;  /**< Address General Purpose Register 4. */
        uint32 a5;  /**< Address General Purpose Register 5. */
        uint32 a6;  /**< Address General Purpose Register 6. */
        uint32 a7;  /**< Address General Purpose Register 7. */
        uint32 a8;  /**< Address General Purpose Register 8. */
        uint32 a9;  /**< Address General Purpose Register 9. */
        uint32 a10; /**< Address General Purpose Register 10. */
        uint32 a11; /**< Address General Purpose Register 11. */
        uint32 a12; /**< Address General Purpose Register 12. */
        uint32 a13; /**< Address General Purpose Register 13. */
        uint32 a14; /**< Address General Purpose Register 14. */
        uint32 a15; /**< Address General Purpose Register 15. */
    } gpr;
} TtTrapCpuCoreDumpType;

/**
 * \brief Extended Context Save Area (CSA) information type.
 *
 * This type is used to wrap #TtTrapCsaType with information extracted from the Previous Context Information
 * Registers (PCXIs, see #TtTrapPcxiType): The type of the \b current CSA is always identified by the PCXI of the
 * \b previous CSA, requiring traversing the entire CSA list starting with the CPUs PCXI register. This type stores
 * the CSA information of the current type.
 */
typedef struct
{
    TtTrapCsaType csa; /**< Context data. */
    boolean isUpper;   /**< Type of \e csa, #TT_FALSE indicates a lower context, #TT_TRUE an upper context. */
} TtTrapExtCsaType;

/**
 * \brief Trap information.
 *
 * \note The field \e addrOfAccess stores the content of the \e DEADD register and thus contains the trap address
 *       information for the data memory system.
 *
 * \note The registers \e DEADD amd thus \e addrOfAccess, \e DATR, and \e DSTR are updated in case of specific traps:
 *       - The \e DATR register is updated in case of #E_TT_TRAP_C4_T3_DAE traps.
 *       - The \e DSTR register is updated for the following traps:
 *          - #E_TT_TRAP_C4_T2_DSE
 *          - #E_TT_TRAP_C2_T4_ALN
 *          - #E_TT_TRAP_C2_T5_MEM
 *          - Data memory protection traps
 *               - #E_TT_TRAP_C1_T2_MPR
 *               - #E_TT_TRAP_C1_T3_MPW
 *               - #E_TT_TRAP_C1_T5_MPP
 *               - #E_TT_TRAP_C1_T6_MPN
 *       - The \e DEADD amd thus \e addrOfAccess is updated for all of the above mentioned traps.
 *       Refer to the \ref doc_ref "[TC3XX-UM]" chapter "Trap System" in the "CPU Subsystem" for details on the content
 *       of the registers in case of a trap.
 */
typedef struct
{
    uint32 addrOfAccess; /**< Trap address information (see note). */
    TtTrapDstrType dstr; /**< Content of the Data Synchronous Error Trap Register (DSTR). */
    TtTrapDatrType datr; /**< Content of the Data Asynchronous Error Trap Register (DATR). */

    uint8 tcn;       /**< Hardware defined trap class number. */
    uint8 tin;       /**< Hardware defined Trap Identification Number (TIN). */
    TtTrapType trap; /**< Resolved trap class and TIN and information. */
} TtTrapInfoType;

/**
 * \brief FPU trap information.
 *
 * Exceptions that triggered by the Floating Point Unit (FPU) are reported as #E_TT_TRAP_C4_T4_CAE, "Asynch HW
 * Coprocessor Trap Asynchronous Error" in the #TtTrapInfoType. If the trap was triggered by the FPU this type provides
 * additional information to identify the floating point exception that lead to the trap.
 *
 * Except for the FPU exception "Inexact" (see #TtBspFpuExcType), if any of the bits in the field \e exc is _1_ this
 * indicates that the #E_TT_TRAP_C4_T4_CAE trap has been triggered by the FPU. The exact instruction can be identified
 * using the program counter stored in \e pc.
 *
 * \note The trap generation for FPU exceptions must be explicitly enabled using the corresponding function from
 *       \ref BspCpu.h on each core.
 *
 * \note The program counter stored in the core dump #TtTrapCpuCoreDumpType or as return addresses in the Context Save
 *       Areas #TtTrapCsaType is inexact for FPU traps: Some FPU instructions are executed asynchronously, therefore a
 *       dedicated program counter for FPU traps is available which contains the exact address of the instruction that
 *       has lead to the FPU exception and thus trap.
 */
typedef struct
{
    TtBspFpuExcType exc; /**< FPU exception bitmap. */
    uint32 pc;           /**< Program counter for the FPU exception. */
} TtTrapFpuInfoType;

#ifdef __cplusplus
}
#endif

#endif /* TT_TRAP_H_FILE */
