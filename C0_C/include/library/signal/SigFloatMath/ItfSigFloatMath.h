//**************************************************************************************************
/*!
@version 0.11.0.0
*/
//! @file       ItfSigFloatMath.h
//! @brief      Function library "Float arithmetics"
//! @details    
//! This is a function library for floating point operations,
//! The library can divided by fields of application:
//! - Casting functions
//! - Basic math float type functions
//! - Extended math float type functions
//! - Trigonometric float type functions
//! - Matrix operations
//! - Simple PID algorithms
//! - Numeric differentiation/integration algorithms
//! - Filter functions
//!
//! @created    08.08.2018
//! @changelog
//! -   0.4.1.0 01.03.2021
//!     - Initial release version
//! -   0.4.2.0 20.04.2021
//!     - Added support for TTC 5xx family
//!     - `boInRangeF64()` now returns `TRUE` when input is in range.
//!     - `f64Limit()` now checks input for NaN and limits plausibility.
//!     - Renamed `boAbsDiffInToleranceF32()` and `boAbsDiffInToleranceF64()`.
//!     - `f32LogB()` and `f64LogB()` now return 0.0 for a logarithm of 1 for any base.
//! -  0.5.0.0  06.05.2021
//!     - The MATCH signal interface version is updated to 1.9
//! -  0.5.1.0  01.09.2021
//!     - Added `u64CastF64()`
//!     - Extended available functions for TTC5xx
//! -  0.5.2.0  14.09.2021
//!     - ref u8CastF32 "Casting functions" now return 0 when input is NaN.
//!     - `boInRangeF32()` now checks range plausibility.
//!     - `f32SignF32()` now returns NaN when input is NaN.
//!     - Renamed `boIsNegativeF32()`, `boIsPositiveF32()`,`boIsZeroF32()`,`boIsEqualF32()`,
//!         `boInRangeF32()`,`eCreateMatrixFromArrayF32()`,`boIsNegativeF64()`, 
//!         `boIsPositiveF64()`,`boIsZeroF64()`,`boIsEqualF64()`,`boInRangeF64()`
//!     - `eCalcEulerDerivationF32()` / `eCalcEulerDerivationF64()`:  `pcf32DerState` is renamed to `pcf32ValOld`
//!         and now represents the value from the previous cycle instead of the derivative.
//!     - `f32CalcLine2DotsLimited()` / `f64CalcLine2DotsLimited() return value is now limited as intended.
//!     - `f32LogB()` now returns NaN when base is 0.
//!     - `f32LogB()` now returns 0.0f for any logarithm base when `cf32X = 1` .
//!     - `f32Cosh()` now returns +inf for `cf32In = -inf`.
//!     - \ref i64CastF64 "Casting functions" now handle integer limits as intended.
//!     - `eCalcLutF32()` now returns R_INCONSISTENT when input is NaN.
//! -  0.5.3.0  30.09.2021
//!     - Unrestricted function access for TTC5XX
//!     - `boInRangeF64()` now checks range plausibility.
//!     - `f64ModF64()` now returns `cf64In` when `cf64Divisor` is infinite in PC simulation.
//!     - `eCalcLutF64()` now returns R_INCONSISTENT when input is NaN.
//!     - `eCalcConstAccTrajectoryF32()` / `eCalcConstAccTrajectoryF64()`: 
//!         Position value `ActX` during slow down is now calculated as intended
//!     - `f64Atan2()` now returns intended values when passing any combination +/-inf.
//!     - `f64Atan2()` now returns NaN when any input is NaN.
//! - 0.6.0.0   29.10.2021
//!     - Revised function paramters for passing arrays: 
//!         - `eCalcLutF32()`, `eCheckLutPointsF32()`, `eCalcLutF64()`, `eCheckLutPointsF64()`,
//!           `eCalcPolynomialF32()`, `eCalcPolynomialF64()`, `eCreateMatrixFromArrayF32()`
//!     - `eScaleMatrixF32()` now returns `R_NULL_POINTER`when `ptMatrixF32B` is NULL.
//!     - Revised function `eCalcConstAccTrajectoryF64()`
//!         - Correction on "if" flow cases to treat nan inputs 
//!     - Revised `f64LogB()` header, typo on function explaining
//! - 0.6.1.0   04.04.2022
//!     - Add defines (F32_DECI and F64_DECI) to .h file (#64205)
//! - 0.6.2.0   14.04.2022
//!     - Changed: edited defines (F64_DECI) added in v0.6.1.0 (#64205)
//!-   0.7.0.0  01.08.2022
//!    - The MATCH signal interface version is updated to 1.11
//!-   0.8.1.0  07.09.2023
//!    - The MATCH signal interface version is updated to 1.12
//!-   0.8.2.0  18.03.2024
//!    - Revised doxygen \ref EFloatLutMode
//!-   0.9.1.0  21.10.2024
//!    - The MATCH signal interface version is updated to 1.13
//!-   0.9.2.0  28.08.2025
//!    - Bugfix: \ref eCalcLutF32() "eCalcLutF32()" now interpolates as intended when large number of nodes is configured (#120154)
//!-   0.10.0.0  06.10.2025
//!    - The MATCH signal interface version is updated to 1.14
//!-   0.11.0.0  05.03.2026
//!    - The MATCH signal interface version is updated to 1.15
//**************************************************************************************************

#ifndef __ITFSIGFLOATMATH__
    #define __ITFSIGFLOATMATH__

    // INCLUDES ===================================================================================
    #include <ItfCoreLib.h>
    #include <ItfBasConv.h>
    #include <ItfBasMath.h>

    // DEFINES ====================================================================================

    #ifdef COMPILER_SWITCH_FAM_TTC5XX // ECUs with floating point unit (FPU) have unrestricted function access
        #define COMPILER_SWITCH_FLOAT_FULL_ACCESS
    #endif
    
    #ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX // ECUs with floating point unit (FPU) have unrestricted function access
        #define COMPILER_SWITCH_FLOAT_FULL_ACCESS
    #endif

    #define F32_ZERO 0.0f   //!< Zero as single precision floating point number
    #define F64_ZERO 0.0    //!< Zero as double precision floating point number
    #define F32_ONE  1.0f   //!< One as single precision floating point number
    #define F64_ONE  1.0    //!< One  as double precision floating point number

    #define PID_PRO_GAIN 0  //!< PID controller proportional gain array index
    #define PID_INT_GAIN 1  //!< PID controller integration time constant array index
    #define PID_DER_GAIN 2  //!< PID controller differentiation time constant array index
    #define PID_GAIN_CNT 3  //!< Number of gain array elements of a PID controller

    #define PID_INT_STATE 0 //!< PID controller integrator state array index
    #define PID_DER_STATE 1 //!< PID controller differential state array index
    #define PID_STATE_CNT 2 //!< Number of state elements of a PID controller

    #define HIGH_PASS_STATE_IN  0   //!< High pass state of the previous execution
    #define HIGH_PASS_STATE_OUT 1   //!< High pass state of the current execution
    #define HIGH_PASS_STATE_CNT 2   //!< Number of evaluated high pass states

    #define F32_PI 3.14159265358979323846f  //!< Mathematical constant "pi" (single precision)
    #define F64_PI 3.14159265358979323846   //!< Mathematical constant "pi" (double precision)

    #define F32_DECIP1         10.0f  //!< Resolution 10e1 
    #define F32_DECIP2        100.0f  //!< Resolution 10e2
    #define F32_DECIP3       1000.0f  //!< Resolution 10e3
    #define F32_DECIP4      10000.0f  //!< Resolution 10e4
    #define F32_DECIP5     100000.0f  //!< Resolution 10e5
    #define F32_DECIP6    1000000.0f  //!< Resolution 10e6
    #define F32_DECIP7   10000000.0f  //!< Resolution 10e7
    #define F32_DECIP8  100000000.0f  //!< Resolution 10e8
    #define F32_DECIP9 1000000000.0f  //!< Resolution 10e9

    #define F32_DECIN1         0.1f   //!< Resolution 10e-1
    #define F32_DECIN2        0.01f   //!< Resolution 10e-2
    #define F32_DECIN3       0.001f   //!< Resolution 10e-3
    #define F32_DECIN4      0.0001f   //!< Resolution 10e-4
    #define F32_DECIN5     0.00001f   //!< Resolution 10e-5
    #define F32_DECIN6    0.000001f   //!< Resolution 10e-6
    #define F32_DECIN7   0.0000001f   //!< Resolution 10e-7
    #define F32_DECIN8  0.00000001f   //!< Resolution 10e-8
    #define F32_DECIN9 0.000000001f   //!< Resolution 10e-9

    #define F64_DECIP1         10.0  //!< Resolution 10e1 
    #define F64_DECIP2        100.0  //!< Resolution 10e2
    #define F64_DECIP3       1000.0  //!< Resolution 10e3
    #define F64_DECIP4      10000.0  //!< Resolution 10e4
    #define F64_DECIP5     100000.0  //!< Resolution 10e5
    #define F64_DECIP6    1000000.0  //!< Resolution 10e6
    #define F64_DECIP7   10000000.0  //!< Resolution 10e7
    #define F64_DECIP8  100000000.0  //!< Resolution 10e8
    #define F64_DECIP9 1000000000.0  //!< Resolution 10e9

    #define F64_DECIN1         0.1   //!< Resolution 10e-1
    #define F64_DECIN2        0.01   //!< Resolution 10e-2
    #define F64_DECIN3       0.001   //!< Resolution 10e-3
    #define F64_DECIN4      0.0001   //!< Resolution 10e-4
    #define F64_DECIN5     0.00001   //!< Resolution 10e-5
    #define F64_DECIN6    0.000001   //!< Resolution 10e-6
    #define F64_DECIN7   0.0000001   //!< Resolution 10e-7
    #define F64_DECIN8  0.00000001   //!< Resolution 10e-8
    #define F64_DECIN9 0.000000001   //!< Resolution 10e-9

    //! @brief Maximum polynominal order (single precision)
    //!
    //! @sa `eCalcPolynomialF32()`
    #define U8_F32_POLY_MAX 10

    //! @brief Maximum polynominal order (double precision)
    //!
    //! @sa `eCalcPolynomialF64()`
    #define U8_F64_POLY_MAX 20

    // ENUMERATIONS ===============================================================================

    //! Lookup table behavior before "First Node" and greater than "Last Node"
    typedef enum
    {
        LUTMODE_LIMITATION,   //!< 0 - (default) Get 1st node value before first node and/or last after last node
        LUTMODE_EXTRAPOLATE,  //!< 1 - Extrapolation before 1st node and/or after last node
        LUTMODE_DEAD_RANGE    //!< 2 - Zero output before 1st node and/or after last node
    }EFloatLutMode;

    //! PID - controller types
    typedef enum
    {
        PID_TYPE_IDEAL,    //!< <a href="#ePidGsMode">Ideal form of PID controller</a>
        PID_TYPE_PARALLEL  //!< <a href="#ePidGsMode">Parallel form of PID controller</a>
    }EFloatSigPidTyp;

    //! Trajectory types
    typedef enum
    {
        TRAJ_TYPE_POLY,   //! trajectory type as polynomial function
        TRAJ_TYPE_CONST_ACC   //! trajectory type as function with constant acceleration
    }EFloatSigTrajTyp;

    //! Matrix dimension definition
    typedef enum
    {
        F_DIMENSION_1 = 1,
        F_DIMENSION_2 = 2,
        F_DIMENSION_3 = 3,
        F_DIMENSION_4 = 4,
        F_DIMENSION_5 = 5
    }EMatxDim;


    // STRUCTURES =================================================================================

    //! Points for LUTs
    typedef struct
    {
        TFloat32 f32X;                   //!< [--]  X point
        TFloat32 f32Y;                   //!< [--]  Y point
    } TPntF32;

    typedef struct
    {
        TFloat64 f64X;                   //!< [--]  X point
        TFloat64 f64Y;                   //!< [--]  Y point
    } TPntF64;

    //! Basic Matrix Definition Float32
    typedef struct
    {
        TFloat32* af32Items;
        EMatxDim  eCntRows;
        EMatxDim  eCntColumns;
        TBoolean  boCreated;
    }TMatrixF32;

    //! Basic Matrix Definition Float64
    typedef struct
    {
        TFloat64* af64Items;
        EMatxDim  eCntRows;
        EMatxDim  eCntColumns;
        TBoolean  boCreated;
    }TMatrixF64;

    // MODULE PROTOTYPES ==========================================================================

    //a) Versions Information

    //---------------------------------------------------------------------------------------------
    //! @brief      Signal Input double Version information
    //! @retval     *cptVer - Pointer of Versions information
    //---------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptSigFloatMathVersionsInfo( TVoid );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check a version compatibility of a Signal object.
    //! @retval     TRUE  - A version of a object is compatible with a used MATCH version.
    //! @retval     FALSE - A version of an object is incompatible with a used MATCH version.
    //---------------------------------------------------------------------------------------------
    extern TBoolean boSigFloatMathVersionCheck (TVoid);

    //b) Creation
    //c) Initialization
    //d) Get/Set functions
    //e) Cyclic functions
    //f) Common functions

    //---------------------------------------------------------------------------------------------
    //! @brief      Get NaN
    //! @retval     TFloat32  [f32] NaN
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32GetNaN(TVoid);

    //---------------------------------------------------------------------------------------------
    //! @brief      get tangent of float32
    //! @brief      for multiples of pi/2 tan(X) is singular and output goes to signal overflow
    //! @param[in]  cf32In    [  X] InValue in radians
    //! @retval     TFloat32  [f32] tan(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Tan(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get atan2 of float32
    //! @param[in]  f32Y      [  Y] InValue Y
    //! @param[in]  f32X      [  X] InValue X
    //! @retval     TFloat32  [f32] atan2(Y,X)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Atan2(const TFloat32 cf32Y, const TFloat32 cf32X);

    //---------------------------------------------------------------------------------------------
    //! @brief      Square root for float32
    //!
    //! @note       Input X must be greater than or equal to 0.0
    //!
    //! @param[in]  cf32In    [  X] In
    //! @retval     [F32_ZERO,inf]  - Square root of X
    //! @retval     NaN             - X invalid ( X < 0)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32SqrtF32(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      get magnitude of float32
    //! @param[in]  cf32In    [  X] InValue A
    //! @retval     TFloat32  [f32] -X if  X <  0 else X
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32AbsF32(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Limit input to range [f32Min,f32Max]
    //!
    //! @note       When `cf32MinIn` is greater than `cf32MaxIn`,
    //!             the boundaries are treated as `[cf32MaxIn,cf32MinIn]`
    //!
    //! @note       `cf32MinIn` is ignored if value is `NaN`.
    //! @note       `cf32MaxIn` is ignored if value is `NaN`.
    //!
    //! @param[in]  cf32In    [-] Input
    //! @param[in]  cf32MinIn [-] Lower limit
    //! @param[in]  cf32MaxIn [-] Upper limit
    //! @retval     [f32MinIn,f32MaxIn] [-] Value of valid range `[f32MinIn,f32MaxIn]`
    //! @retval     NaN                 [-] Parameter f32In is NaN.
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Limit(const TFloat32 cf32In,
                             const TFloat32 cf32MinIn,
                             const TFloat32 cf32MaxIn);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if input is NaN
    //! @param[in]  cf32In  - Input
    //! @retval     TRUE    - Input is "Not a number" (NaN)
    //! @retval     FALSE   - Input is a valid number
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsNaNF32(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Return positive infinity
    //! @retval     TFloat32    +inf
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32GetPInf(TVoid);

    //---------------------------------------------------------------------------------------------
    //! @brief      Returns negative infinity
    //! @retval     TFloat32    -inf
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32GetMInf(TVoid);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if input is finite
    //!
    //! @details    Checks the input for NaN, positive infinity and negative infinity
    //!
    //! @param[in]  cf32In  - [-] Float value to be checked 
    //! @retval     TRUE    - Input is finite
    //! @retval     FALSE   - Input is not finite
    //!
    //! @sa f32GetMInf
    //! @sa f32GetPInf
    //! @sa boIsNaNF32
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsFiniteF32(const TFloat32 cf32In);

#ifndef COMPILER_SWITCH_FLOAT_FULL_ACCESS // Restricted function access

// ==============================================================================================================
// !! The use of these functions in the application immediately leads to the exclusion of the HYDAC liability. !!
// !! The use of the entire application with all the components used a call at your own risk.                  !!
// !! IF YOU USE THE FUNCTIONS OF THE SECTION  BELOW, THE HYDAC PRODUCT LIABILITY WILL BE EXTINGUISHED         !!
// ==============================================================================================================

#else                                     // Unrestricted function access
    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat32' to a 'TInt8'
    //!
    //! @param[in]  cf32Var 'TFloat32'
    //! @retval     TInt8   Result of the assignment limited to range of 'TInt8' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TInt8 i8CastF32(const TFloat32 cf32Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat32' to a 'TUint8'
    //!
    //! @param[in]  cf32Var 'TFloat32'
    //! @retval     TUint8  Result of the assignment limited to range of 'TUint8' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TUint8 u8CastF32(const TFloat32 cf32Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat32' to a 'TInt16'
    //!
    //! @param[in]  cf32Var 'TFloat32'
    //! @retval     TInt16  Result of the assignment limited to range of 'TInt16' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TInt16 i16CastF32(const TFloat32 cf32Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat32' to a 'TUint16'
    //!
    //! @param[in]  cf32Var 'TFloat32'
    //! @retval     TUint16 Result of the assignment limited to range of 'TUint16' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TUint16 u16CastF32(const TFloat32 cf32Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat32' to a 'TInt32'
    //!
    //! @param[in]  cf32Var 'TFloat32'
    //! @retval     TInt32  Result of the assignment limited to range of 'TInt32' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TInt32 i32CastF32(const TFloat32 cf32Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat32' to a 'TUint32'
    //!
    //! @param[in]  cf32Var 'TFloat32'
    //! @retval     TUint32 Result of the assignment limited to range of 'TUint32' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TUint32 u32CastF32(const TFloat32 cf32Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat32' to a 'TInt64'
    //!
    //! @param[in]  cf32Var 'TFloat32'
    //! @retval     TInt64  Result of the assignment limited to range of 'TInt64' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TInt64 i64CastF32(const TFloat32 cf32Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat32' to a 'TUint64'
    //!
    //! @param[in]  cf32Var 'TFloat32'
    //! @retval     TUint64 Result of the assignment limited to range of 'TUint64' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TUint64 u64CastF32(const TFloat32 cf32Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TInt8'
    //!
    //! @param[in]  cf64Var Float value to be casted to integer
    //! @retval     TInt8   Result of the assignment limited to range of 'TInt8' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TInt8 i8CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TUint8'
    //!
    //! @param[in]  cf64Var Float value to be casted to integer
    //! @retval     TUint8  Result of the assignment limited to range of 'TUint8' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TUint8 u8CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TInt16'
    //!
    //! @param[in]  cf64Var Float value to be casted to integer
    //! @retval     TInt16  Result of the assignment limited to range of 'TInt16' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TInt16 i16CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TUint16'
    //!
    //! @param[in]  cf64Var Float value to be casted to integer
    //! @retval     TUint16 Result of the assignment limited to range of 'TUint16' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TUint16 u16CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TInt32'
    //!
    //! @param[in]  cf64Var Float value to be casted to integer
    //! @retval     TInt32  Result of the assignment limited to range of 'TInt32' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TInt32 i32CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TUint32'
    //!
    //! @param[in]  cf64Var Float value to be casted to integer
    //! @retval     TUint32 Result of the assignment limited to range of 'TUint32' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TUint32 u32CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TInt64'
    //!
    //! @param[in]  cf64Var Float value to be casted to integer
    //! @retval     TInt64  Result of the assignment limited to range of 'TInt64' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TInt64 i64CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TUint64'
    //!
    //! @param[in]  cf64Var Float value to be casted to integer
    //! @retval     TUint64 Result of the assignment limited to range of 'TUint64' (cut decimals)
    //! @retval     0       Input is not a number (nan)
    //---------------------------------------------------------------------------------------------
    extern TUint64 u64CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Convert a 'TFloat64' to a 'TFloat32'
    //!
    //! @param[in]  cf64Var     'TFloat64'
    //! @retval     TFloat32    Result of the cast of 'TFloat64' (loss of precision or use of -inf,inf)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32CastF64(const TFloat64 cf64Var);

    //---------------------------------------------------------------------------------------------
    //! @brief      Returns inf or -inf
    //! @param[in]  cf32In     'TFloat32'
    //! @retval     inf     - cf32In >= 0.0f
    //! @retval     -inf    - cf32In < 0.0f 
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32GetInf(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get NaN
    //! @retval     TFloat64  [f64] NaN
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64GetNaN(TVoid);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if input is NaN
    //! @retval     TRUE    - Input is "Not a number" (NaN)
    //! @retval     FALSE   - Input is a valid number
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsNaNF64(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      returns inf
    //! @retval     TFloat64  [f64] inf
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64GetPInf(TVoid);
    
    //---------------------------------------------------------------------------------------------
    //! @brief      Get sign of float32
    //! @param[in]  cf32In     [  X] InValue A
    //! @retval     NaN         - Input is NaN
    //! @retval     -1.0f       - Input is smaller than 0
    //! @retval     1.0f        - Input is greater than or equal to 0
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32SignF32(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if cf32In is negative
    //! @param[in]  cf32In     [ X] InValue A
    //! @retval     TBoolean  [bo] TRUE if X <  0 else FALSE
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsNegativeF32(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if cf32In is positive
    //! @param[in]  cf32In     [ X] InValue A
    //! @retval     TBoolean  [bo] TRUE if X >= 0 else FALSE
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsPositiveF32(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if cf32In is equal to zero with tolerance cf32Range
    //! @param[in]  cf32In     [ X] InValue
    //! @param[in]  cf32Range  [ Y] Tolerance
    //! @retval     TBoolean  [bo] TRUE if both -Y <= X and X <= +Y else FALSE
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsZeroF32(const TFloat32 cf32In    ,
                                const TFloat32 cf32Range
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if float32 A is equal to float32 B with tolerance cf32Range
    //! @param[in]  cf32A      [ X] InValue A
    //! @param[in]  cf32B      [ Y] InValue B
    //! @param[in]  cf32Range  [ Z] Tolerance
    //! @retval     TBoolean  [bo] TRUE if both Y-Z <= X and X<= Y+Z else FALSE
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsEqualF32( const TFloat32 cf32A     ,
                                const TFloat32 cf32B     ,
                                const TFloat32 cf32Range
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if float32 X is in given value range [cf32MinIn,cf32MaxIn]
    //!
    //! @note       When `cf32MinIn` is greater than `cf32MaxIn`,
    //!             the boundaries are treated as `[cf32MaxIn,cf32MinIn]`
    //!
    //! @param[in]  cf32In     [ X] InValue
    //! @param[in]  cf32MinIn  [ Y] MinValue
    //! @param[in]  cf32MaxIn  [ Z] MaxValue
    //! @retval TRUE
    //!     -# Y <= X <= Z  (Z > Y)
    //!     -# Z <= X <= Y  (Z < Y)
    //---------------------------------------------------------------------------------------------
    extern TBoolean boInRangeF32(   const TFloat32 cf32In    ,
                                    const TFloat32 cf32MinIn ,
                                    const TFloat32 cf32MaxIn
                                    );

    //---------------------------------------------------------------------------------------------
    //! @brief      Get mininimum of float32 A, float32 B
    //! @param[in]  cf32A     [-] InValue A
    //! @param[in]  cf32B     [-] InValue B
    //! @retval cf32A   - `cf32A < cf32B`
    //! @retval cf32B   - `cf32A > cf32B`
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Min( const TFloat32 cf32A ,
                            const TFloat32 cf32B
                            );

    //---------------------------------------------------------------------------------------------
    //! @brief      Get max of float32 a ,float32 b
    //! @param[in]  cf32A     [-] InValue A
    //! @param[in]  cf32B     [-] InValue B
    //! @retval cf32A   - `cf32A > cf32B`
    //! @retval cf32B   - `cf32A < cf32B`
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Max( const TFloat32 cf32A ,
                            const TFloat32 cf32B
                            );
    
    //---------------------------------------------------------------------------------------------
    //! @brief      Calculate base to the power of exponent with single precision
    //! @param[in]  cf32Base     [  X] Base of Exponentiation
    //! @param[in]  cf32Exponent [  Y] Exponent of Exponentiation
    //! @retval     TFloat32    [f32] X^Y
    //! @retval     inf         `cf32Base` is -infinity AND `cf32Exponent` is non-integral
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32PowF32(  const TFloat32  cf32Base     ,
                                const TFloat32  cf32Exponent
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculate exponentiation with single precision
    //! @details    Compute: e^(cf32In)
    //!
    //! @param[in]  cf32In    [  X] InValue
    //! @retval     TFloat32  [f32] exp(X)
    //! @sa `f32PowF32()`
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Exp(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Absolute square root for float32
    //! @param[in]  cf32In    [  X] In
    //! @retval     TFloat32  [f32] sqrt(|X|)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32AbsSqrtF32( const TFloat32 cf32In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Cubic root for float32
    //! @param[in]  cf32In    [  X] In
    //! @retval     TFloat32  [f32] X^(1/3)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32CbrtF32( const TFloat32 cf32In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Round float32
    //!
    //! @details    Round to nearest integer.
    //!             Rounding is not limited to any integer value range.
    //!
    //! @param[in]  cf32In         [-] Input
    //! @retval     TFloat32       [-] Input rounded to nearest integer
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32RoundF32( const TFloat32 cf32In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates euler derivation
    //! @details
    //!     Calculates euler derivation by given value difference `cf32Val - cf32ValOld` and
    //!     time `cf32CycleTime`.
    //!     After the derivation has been calculated, `pcf32ValOld` will be set to `cf32Val`
    //!
    //! @param[in]      cf32Val         - [-] Value
    //! @param[in,out]  pcf32ValOld     - [-] Previous value
    //! @param[in]      cf32CycleTime   - [ms] CycleTime
    //! @param[out]     pcf32Result     - [1/ms] Calculated derivation
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf32CycleTime less than or equal to 0
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerDerivationF32( const TFloat32          cf32Val      ,
                                                  TFloat32* const   pcf32ValOld,
                                            const TFloat32          cf32CycleTime,
                                                  TFloat32* const   pcf32Result
                                            );

    //---------------------------------------------------------------------------------------------
    //! @brief      Get sine of float32
    //! @param[in]  cf32In    [  X] InValue in radians
    //! @retval     TFloat32  [f32] sin(X) in [-1.0f,...,1.0f]
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Sin(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get cosine of float32
    //! @param[in]  cf32In    [  X] InValue in radians
    //! @retval     TFloat32  [f32] cos(X) in [-1.0f,...,1.0f]
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Cos(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get arcsine of float32
    //! @param[in]  cf32In    [  X] InValue in [-1.0f,...,1.0f] outside -> nan
    //! @retval     TFloat32  [f32] arcsin(X) in radians in [-pi/2,...,pi/2]
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Asin(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get arccosine of float32
    //! @param[in]  cf32In    [  X] InValue in [-1.0f,...,1.0f] outside -> nan
    //! @retval     TFloat32  [f32] arccos(X) in radians in [0,...,pi]
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Acos(const TFloat32 cf32In);
    
    //---------------------------------------------------------------------------------------------
    //! @brief      Get arctangent of float32
    //! @param[in]  cf32In    [  X] InValue
    //! @retval     TFloat32  [f32] arctan(X) in radians
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Atan(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get hyperbolic sine of float32
    //! @param[in]  cf32In    [  X] InValue
    //! @retval     TFloat32  [f32] sinh(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Sinh(const TFloat32 cf32In);
    
    //---------------------------------------------------------------------------------------------
    //! @brief      Get hyperbolic cosine of float32
    //! @param[in]  cf32In    [  X] InValue
    //! @retval     TFloat32  [f32] cosh(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Cosh(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get hyperbolic tangent of float32
    //! @param[in]  cf32In    [  X] InValue
    //! @retval     TFloat32  [f32] tanh(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Tanh(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if absolute difference of A and B is less or equal to tolerance
    //! @param[in]  cf32A           [-] InValue A
    //! @param[in]  cf32B           [-] InValue B
    //! @param[in]  cf32Tolerance   [-] Tolerance
    //! @retval TRUE    - |cf32A-cf32B| <= cf32Tolerance
    //! @retval FALSE
    //!     - cf32Tolerance < 0
    //!     - |cf32A-cf32B| > cf32Tolerance
    //---------------------------------------------------------------------------------------------
    extern TBoolean boAbsDiffInToleranceF32(const TFloat32 cf32A         ,
                                            const TFloat32 cf32B         ,
                                            const TFloat32 cf32Tolerance
                                            );

    //---------------------------------------------------------------------------------------------
    //! @brief      Modulo for float32
    //! @param[in]  cf32In         [  X] InValue
    //! @param[in]  cf32Divisor     [  Y] Divisor
    //! @retval     TFloat32       [f32] Remainder of division X/Y
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32ModF32(  const TFloat32  cf32In           ,
                                const TFloat32  cf32Divisor
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Floor for float32
    //! @param[in]  cf32In      - [-] InValue
    //! @retval     TFloat32    - [f32] Largest value less than or equal to X
    //!                                 without decimals
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32FloorF32( const TFloat32 cf32In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Get natural logarithm of float32 as inverse exponentiation X = exp (log (X))
    //! @details    Compute the natural (base e) logarithm of cf32In.
    //!
    //! @param[in]  cf32In    [  X] InValue
    //! @retval     TFloat32  [f32] log(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Log(const TFloat32 cf32In);
    
    //---------------------------------------------------------------------------------------------
    //! @brief      Get logarithm of float32 based on identity X = 10^(log10(X))
    //! @details    Compute the common (base 10) logarithm of cf32In.
    //!
    //! @param[in]  cf32In    [  X] InValue
    //! @retval     TFloat32  [f32] log10(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32Log10(const TFloat32 cf32In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get logarithm of float32 based on identity X = B^(logB(X))
    //! @details    Compute the logarithm with given base of cf32B.
    //!
    //! @attention  The following definitions alter the return value with descending priority:
    //!     - Return \ref F32_ZERO when `cf32X` is \ref F32_ONE regardless of `cf32B`.
    //!     - Return \ref F32_ONE when `cf32B` is \ref F32_ONE regardless of `cf32X`.
    //!
    //! @param[in]  cf32B    [  B] InValue for Base
    //! @param[in]  cf32X    [  X] InValue
    //! @retval     TFloat32    [-] logB(X)
    //! @retval     NaN
    //!     - cf32B is \ref F32_ZERO
    //!     - cf32B is negative
    //!     - cf32B is NaN
    //!     - cf32X is negative
    //!     - cf32X is NaN
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32LogB(const TFloat32 cf32B,const TFloat32 cf32X);

    //---------------------------------------------------------------------------------------------
    //! @brief      Ceil for float32
    //! @param[in]  cf32In      - [-] InValue
    //! @retval     TFloat32    - [f32] Smallest value greater than or equal to X without decimals
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32CeilF32( const TFloat32  cf32In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates the result of a linear equation given by two dots and the x-value
    //! @details
    //! <table boarder=0 ><tr><td align= "left">
    //! \f{eqnarray*}{Result &=& \frac{cf32CustMax - cf32CustMin}{cf32ValMax - cf32ValMin} \cdot (cf32Val - cf32ValMin) + cf32CustMin \f}
    //! </td></tr></table>
    //                      ---                                             ---
    //                      | cf32CustMax - cf32CustMin                        |
    //  cf32CalcLine2Dots = | ----------------------- * (cf32Val - cf32ValMin) | + cf32CustMin
    //                      |  cf32ValMax - cf32ValMin                         |
    //                      ---                                             ---
    //! @param[in]  cf32Val      - Value (x-value)
    //! @param[in]  cf32ValMin   - Minimum value
    //! @param[in]  cf32CustMin  - Minimum customer
    //! @param[in]  cf32ValMax   - Maximum value
    //! @param[in]  cf32CustMax  - Maximum customer
    //! @retval [TFloat32]  - Result of straight line equation without boundary limitation
    //! @retval NaN         - (cf32ValMax - cf32ValMin) is 0
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32CalcLine2Dots(   const TFloat32 cf32Val       ,
                                        const TFloat32 cf32ValMin    ,
                                        const TFloat32 cf32CustMin   ,
                                        const TFloat32 cf32ValMax    ,
                                        const TFloat32 cf32CustMax
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates the result of a linear equation given by two dots and the x-value
    //! @details
    //! <table boarder=0 ><tr><td align= "left">
    //! \f{eqnarray*}{Result &=& \frac{cf32CustMax - cf32CustMin}{cf32ValMax - cf32ValMin} \cdot (cf32Val - cf32ValMin) + cf32CustMin \f}
    //! </td></tr></table>
    //                            ---                                              ---
    //                            | cf32CustMax - cf32CustMin                        |
    //  f32CalcLine2DotsLimited = | ----------------------- * (cf32Val - cf32ValMin) | + cf32CustMin
    //                            |  cf32ValMax - cf32ValMin                         |
    //                            ---                                              ---
    //! @param[in]  cf32Val      - Value
    //! @param[in]  cf32ValMin   - Minimum value
    //! @param[in]  cf32CustMin  - Minimum customer
    //! @param[in]  cf32ValMax   - Maximum value
    //! @param[in]  cf32CustMax  - Maximum customer
    //! @retval     [cf32CustMin..cf32CustMax]  - result straight line equation with boundary limitation
    //! @retval     NaN                         - (cf32ValMax - cf32ValMin) is 0
    //! @sa `f32Limit()`
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32CalcLine2DotsLimited(const TFloat32 cf32Val       ,
                                            const TFloat32 cf32ValMin    ,
                                            const TFloat32 cf32CustMin   ,
                                            const TFloat32 cf32ValMax    ,
                                            const TFloat32 cf32CustMax
                                            );

    //---------------------------------------------------------------------------------------------
    //! @brief  Calculates LUT (Look up table)
    //!
    //! @pre    ccatPointList has to be checked using `eCheckLutPointsF32()`.
    //!
    //! @details
    //!     Returns the corresponding value B for a given LUT (`ccatPointList`) and input A.
    //!     Linear interpolation is applied between two adjacent points of the LUT.
    //!     The calculation behavior for inputs which are not covered by the LUT may be defined for 
    //!     undercutting and exceeding values individually (e.g. `ceFloatLutModeFirst`).
    //!
    //! @note
    //!     ccatPointList may only contain finite values.
    //!
    //! @attention
    //!     Values of ccatPointList are not checked in this function.
    //!     Thus +/-inf or NaN may cause erroneous calculation results.
    //!
    //! @note
    //!     `cu8PointCnt` has to be greater than 1.
    //!
    //! @param[in]  cf32Val             - Input value A
    //! @param[in]  ccatPointList       - Points of LUT (X,Y) (array size/length: `cu8PointCnt`)
    //!
    //! @param[in]  cu8PointCnt         - Quantity of LUT nodes/points (greater than 1)
    //! @param[in]  ceFloatLutModeFirst - Behavior for output when input cf32Val is not
    //!                                   covered by ccatPointList (to small)
    //! @param[in]  ceFloatLutModeLast  - Behavior for output when input cf32Val is not
    //!                                   covered by ccatPointList (to large)
    //! @param[out] pcf32Result         - Result B of LUT
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_CONFIG        - cu8PointCnt is smaller than `2`
    //! @retval     R_MONOTONY      - X values not strictly monotonically rising  (only check for used points)
    //! @retval     R_INCONSISTENT  - cf32Val is NaN
    //! @sa `eCheckLutPointsF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcLutF32( const TFloat32              cf32Val            ,
                                const TPntF32      const    ccatPointList[]    ,
                                const TUint8                cu8PointCnt        ,
                                const EFloatLutMode         ceFloatLutModeFirst,
                                const EFloatLutMode         ceFloatLutModeLast ,
                                      TFloat32*     const   pcf32Result
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check LUT points (Look up table)
    //! @details    
    //!             - Check given array of LUT points for infinity/NaN
    //!             - Check given array of LUT points for monotony
    //!
    //! @param[in]  ccatPointList   - Points in Lut (Array with cu8PointCnt Points)
    //! @param[in]  cu8PointCnt     - Number of points in ccatPointList 
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_CONFIG        - u8PointCnt < 2
    //! @retval     R_MONOTONY      - X values not strictly monotonically rising 
    //! @retval     R_RANGE         - at least one X or Y value is not finite (-inf,inf,NaN)
    //! @sa `boIsFiniteF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCheckLutPointsF32(  const TPntF32   const   ccatPointList[],
                                        const TUint8            cu8PointCnt
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates euler integration by accumulating the input value
    //! @details    
    //! \f{eqnarray*}{pcf32AccInt_{k+1} &=& pcf32AccInt_{k} + cf32Val \cdot cf32CycleTime  \f}
    //! @param[in]      cf32Val         - [-] Integrator growth
    //! @param[in,out]  pcf32AccInt     - [s] Accumulated integration value
    //! @param[in]      cf32CycleTime   - [s] Cycle time
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf32CycleTime less than or equal to zero
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerIntegrationF32(    const TFloat32          cf32Val ,
                                                      TFloat32* const   pcf32AccInt  ,
                                                const TFloat32          cf32CycleTime
                                                );
    


    // b) Basic Float Math
        //  Cast
        //  Round
        //  Abs
        //  Sign check
        //  Range check
        //  Equality check
        //  ...



    //---------------------------------------------------------------------------------------------
    //! @brief      returns -inf
    //! @retval     TFloat64  [f64] -inf
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64GetMInf(TVoid);

    //---------------------------------------------------------------------------------------------
    //! @brief      returns inf or -inf
    //! @param[in]  cf64In     'TFloat64'
    //! @retval     TFloat64  [f64] inf if cf64In>=0.0f else -inf
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64GetInf(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if input is finite
    //!
    //! @details    Checks the input for NaN, positive infinity and negative infinity
    //!
    //! @param[in]  cf64In  - [-] Float value to be checked 
    //! @retval     TRUE    - Input is finite
    //! @retval     FALSE   - Input is not finite
    //!
    //! @sa f64GetMInf
    //! @sa f64GetPInf
    //! @sa boIsNaNF64
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsFiniteF64(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get magnitude of float64
    //! @param[in]  cf64In     [  X] InValue A
    //! @retval     TFloat64  [f64] -X if  X <  0 else X
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64AbsF64(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get sign of float64
    //! @param[in]  cf64In     [  X] InValue A
    //! @retval     NaN     - Input is NaN
    //! @retval     -1.0    - Input is smaller than 0
    //! @retval     1.0     - Input is greater than or equal to 0
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64SignF64(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if float64 is negative
    //! @param[in]  cf64In     [ X] InValue A
    //! @retval     TBoolean  [bo] TRUE if X <  0 else FALSE
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsNegativeF64(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if float64 is positive
    //! @param[in]  cf64In     [ X] InValue A
    //! @retval     TBoolean  [bo] TRUE if X >= 0 else FALSE
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsPositiveF64(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if float64 is equal to zero with tolerance
    //! @param[in]  cf64In     [ X] InValue
    //! @param[in]  cf64Range  [ Y] Tolerance
    //! @retval     TBoolean  [bo] TRUE if both -Y <= X and X <= +Y else FALSE
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsZeroF64(const TFloat64 cf64In    ,
                                const TFloat64 cf64Range
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if float64 A is equal to float64 B with tolerance
    //! @param[in]  cf64a      [ X] InValue A
    //! @param[in]  cf64b      [ Y] InValue B
    //! @param[in]  cf64range  [ Z] Tolerance
    //! @retval     TBoolean  [bo] TRUE if both Y-Z <= X and X<= Y+Z else FALSE
    //---------------------------------------------------------------------------------------------
    extern TBoolean boIsEqualF64( const TFloat64 cf64A     ,
                                const TFloat64 cf64B     ,
                                const TFloat64 cf64Range
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if float64 X is in given value range [cf64MinIn,cf64MaxIn]
    //!
    //! @note       When `cf64MinIn` is greater than `cf64MaxIn`,
    //!             the boundaries are treated as `[cf64MaxIn,cf64MinIn]`
    //!
    //! @param[in]  cf64In     [ X] InValue
    //! @param[in]  cf64MinIn  [ Y] MinValue
    //! @param[in]  cf64MaxIn  [ Z] MaxValue
    //! @retval TRUE
    //!     -# Y <= X <= Z  (Z > Y)
    //!     -# Z <= X <= Y  (Z < Y)
    //---------------------------------------------------------------------------------------------
    extern TBoolean boInRangeF64(   const TFloat64 cf64In    ,
                                    const TFloat64 cf64MinIn ,
                                    const TFloat64 cf64MaxIn
                                    );

    //---------------------------------------------------------------------------------------------
    //! @brief      Get min of float64 A, float64 B
    //! @param[in]  cf64A   [-] InValue A
    //! @param[in]  cf64B   [-] InValue B
    //! @retval cf64A   - `cf64A < cf64B`
    //! @retval cf64B   - `cf64A > cf64B`
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Min( const TFloat64 cf64A ,
                            const TFloat64 cf64B
                            );

    //---------------------------------------------------------------------------------------------
    //! @brief      Get max of float64 A, float64 B
    //! @param[in]  cf64A   [-] InValue A
    //! @param[in]  cf64B   [-] InValue B
    //! @retval cf64A   - `cf64A > cf64B`
    //! @retval cf64B   - `cf64A < cf64B`
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Max( const TFloat64 cf64A ,
                            const TFloat64 cf64B
                            );


    //---------------------------------------------------------------------------------------------
    //! @brief      Limit float64 to range [cf64Min,cf64Max]
    //!
    //! @note       When `cf64MinIn` is greater than `cf64MaxIn`,
    //!             the boundaries are treated as `[cf64MaxIn,cf64MinIn]`
    //!
    //! @note       `cf64MinIn` is ignored if value is `NaN`.
    //! @note       `cf64MaxIn` is ignored if value is `NaN`.
    //!
    //! @param[in]  cf64In     [-] Input
    //! @param[in]  cf64MinIn  [-] Lower limit
    //! @param[in]  cf64MaxIn  [-] Upper limit
    //! @retval     [cf64MinIn,cf64MaxIn]   [-] Value of valid range `[cf64MinIn,cf64MaxIn]`
    //! @retval     NaN                     [-] Parameter cf64In is NaN.
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Limit(   const TFloat64 cf64In    ,
                                const TFloat64 cf64MinIn ,
                                const TFloat64 cf64MaxIn
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if absolute difference is less than or equal to tolerance for float32
    //! @param[in]  cf32A           [-] InValue A
    //! @param[in]  cf32B           [-] InValue B
    //! @param[in]  cf32Tolerance   [-] Tolerance
    //! @retval TRUE    - `|cf32A-cf32B| <= cf32Tolerance`
    //! @retval FALSE
    //!     -# cf32Tolerance < 0
    //!     -# |cf32A-cf32B| > cf32Tolerance
    //---------------------------------------------------------------------------------------------
    extern TBoolean boAbsDiffInToleranceF32(const TFloat32 cf32A         ,
                                            const TFloat32 cf32B         ,
                                            const TFloat32 cf32Tolerance
                                            );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check if absolute difference is less than or equal to tolerance for float64
    //! @param[in]  cf64A      [-] InValue A
    //! @param[in]  cf64B      [-] InValue B
    //! @param[in]  Tolerance  [-] Tolerance
    //! @retval TRUE    - `|cf64A-cf64B| <= cf64Tolerance`
    //! @retval FALSE
    //!     -# cf64Tolerance < 0
    //!     -# |cf64A-cf64B| > cf64Tolerance
    //---------------------------------------------------------------------------------------------
    extern TBoolean boAbsDiffInToleranceF64(const TFloat64 cf64A         ,
                                            const TFloat64 cf64B         ,
                                            const TFloat64 cf64Tolerance
                                            );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculate base to the power of exponent with double precision
    //! @param[in]  cf64Base     [  X] Base of exponentiation
    //! @param[in]  cf64Exponent [  Y] Exponent of exponentiation
    //! @retval     TFloat64    [f64] X^Y
    //! @retval     inf         `cf64Base` is -infinity AND `cf64Exponent` is non-integral
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64PowF64(  const TFloat64  cf64Base     ,
                                const TFloat64  cf64Exponent
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Square root for float64
    //! @param[in]  cf64In    [  X] In
    //! @retval     TFloat64  [f64] sqrt(X) with X>0 else nan
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64SqrtF64( const TFloat64 cf64In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Absolute square root for float64
    //! @param[in]  cf64In    [  X] In
    //! @retval     TFloat64  [f64] sqrt(|X|)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64AbsSqrtF64( const TFloat64 cf64In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Cubic root for float32
    //! @param[in]  cf32In    [  X] In
    //! @retval     TFloat32  [f32] X^(1/3)
    //---------------------------------------------------------------------------------------------
    extern TFloat32 f32CbrtF32( const TFloat32 cf32In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Cubic root for float64
    //! @param[in]  cf64In    [  X] In
    //! @retval     TFloat64  [f64] X^(1/3)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64CbrtF64( const TFloat64 cf64In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Modulo for float64
    //! @param[in]  cf64In      [  X] InValue
    //! @param[in]  cf64Divisor [  Y] Divisor
    //! @retval     TFloat64    [f64] Remainder of division `X/Y`
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64ModF64(  const TFloat64  cf64In           ,
                                const TFloat64  cf64Divisor
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Floor for float64
    //! @param[in]  cf64In      - [-] InValue
    //! @retval     TFloat64    - [f64] Largest value less than or equal to X without decimals
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64FloorF64( const TFloat64 cf64In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Ceil for float64
    //! @param[in]  cf64In      - [-] InValue
    //! @retval     TFloat64    - [f64] Smallest value greater than or equal to X without decimals
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64CeilF64( const TFloat64  cf64In );

    //---------------------------------------------------------------------------------------------
    //! @brief      Split float into integer and decimal (single precision)
    //! @param[in]  cf32In          - [-] InValue
    //! @param[out] pcf32Integer    - [-] Integer part
    //! @param[out] pcf32Decimal    - [-] Decimal part
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //---------------------------------------------------------------------------------------------
    extern ERetVal  eSplitF32(  const TFloat32        cf32In     ,
                                      TFloat32* const pcf32Integer,
                                      TFloat32* const pcf32Decimal
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Split float into integer and decimal (double precision)
    //! @param[in]  cf64In          - [-] InValue
    //! @param[out] pcf64Integer    - [-] Integer part
    //! @param[out] pcf64Decimals   - [-] Decimal part
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //---------------------------------------------------------------------------------------------
    extern ERetVal  eSplitF64(  const TFloat64        cf64In     ,
                                      TFloat64* const pcf64Integer,
                                      TFloat64* const pcf64Decimal
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Round float64
    //!
    //! @details    Round to nearest integer.
    //!             Rounding is not limited to any integer value range.
    //!
    //! @param[in]  cf64In         [-] Input
    //! @retval     TFloat64       [-] Input rounded to nearest integer
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64RoundF64( const TFloat64 cf64In );

// c) Extended Float Math

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates the result of a linear equation given by two dots and the x-value
    //! @details
    //! <table boarder=0 ><tr><td align= "left">
    //! \f{eqnarray*}{Result &=& \frac{cf64CustMax - cf64CustMin}{cf64ValMax - cf64ValMin} \cdot (cf64Val - cf64ValMin) + cf64CustMin \f}
    //! </td></tr></table>
    //                     ---                                              ---
    //                     | cf64CustMax - cf64CustMin                        |
    //  f64CalcLine2Dots = | ----------------------- * (cf64Val - cf64ValMin) | + cf64CustMin
    //                     |  cf64ValMax - cf64ValMin                         |
    //                     ---                                              ---
    //! @param[in]  cf64Val      - Value
    //! @param[in]  cf64ValMin   - Minimum value
    //! @param[in]  cf64CustMin  - Minimum customer
    //! @param[in]  cf64ValMax   - Maximum value
    //! @param[in]  cf64CustMax  - Maximum customer
    //! @retval     [TFloat64]  - result straight line equation without limitation
    //! @retval     NaN                         - (cf64ValMax - cf64ValMin) is 0
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64CalcLine2Dots(   const TFloat64 cf64Val       ,
                                        const TFloat64 cf64ValMin    ,
                                        const TFloat64 cf64CustMin   ,
                                        const TFloat64 cf64ValMax    ,
                                        const TFloat64 cf64CustMax
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates the result of a linear equation given by two dots and the x-value
    //! @details
    //! <table boarder=0 ><tr><td align= "left">
    //! \f{eqnarray*}{Result &=& \frac{cf64CustMax - cf64CustMin}{cf64ValMax - cf64ValMin} \cdot (cf64Val - cf64ValMin) + cf64CustMin \f}
    //! </td></tr></table>
    //                            ---                                              ---
    //                            | cf64CustMax - cf64CustMin                        |
    //  f64CalcLine2DotsLimited = | ----------------------- * (cf64Val - cf64ValMin) | + cf64CustMin
    //                            |  cf64ValMax - cf64ValMin                         |
    //                            ---                                              ---
    //! @param[in]  cf64Val      - Value
    //! @param[in]  cf64ValMin   - Minimum value
    //! @param[in]  cf64CustMin  - Minimum customer
    //! @param[in]  cf64ValMax   - Maximum value
    //! @param[in]  cf64CustMax  - Maximum customer
    //! @retval     [cf64CustMin..cf64CustMax]  - result straight line equation with boundary limitation
    //! @retval     NaN                         - (cf64ValMax - cf64ValMin) is 0
    //! @sa `f64Limit()`
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64CalcLine2DotsLimited(const TFloat64 cf64Val       ,
                                            const TFloat64 cf64ValMin    ,
                                            const TFloat64 cf64CustMin   ,
                                            const TFloat64 cf64ValMax    ,
                                            const TFloat64 cf64CustMax
                                            );

    //---------------------------------------------------------------------------------------------
    //! @brief      Check LUT points (Look up table)
    //! @details    
    //!             - Check given array of LUT points for infinity/NaN
    //!             - Check given array of LUT points for monotony
    //!
    //! @param[in]  ccatPointList   - Points in Lut (Array with cu8PointCnt Points)
    //! @param[in]  cu8PointCnt     - Number of points in ccatPointList
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_CONFIG        - u8PointCnt < 2
    //! @retval     R_MONOTONY      - X values not strictly monotonically rising 
    //! @retval     R_RANGE         - at least one X or Y value is not finite (-inf,inf,NaN)
    //! @sa `boIsFiniteF64()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCheckLutPointsF64(  const TPntF64   const   ccatPointList[],
                                        const TUint8            cu8PointCnt
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief  Calculates LUT (Look up table)
    //!
    //! @pre    ccatPointList has to be checked using `eCheckLutPointsF64()`.
    //!
    //! @details
    //!     Returns the corresponding value B for a given LUT (`ccatPointList`) and input A.
    //!     Linear interpolation is applied between two adjacent points of the LUT.
    //!     The calculation behavior for inputs which are not covered by the LUT may be defined for
    //!     undercutting and exceeding values individually (e.g. `ceFloatLutModeFirst`).
    //!
    //! @note
    //!     ccatPointList may only contain finite values.
    //!
    //! @attention
    //!     Values of ccatPointList are not checked in this function.
    //!     Thus +/-inf or NaN may cause erroneous calculation results.
    //!
    //! @note
    //!     `cu8PointCnt` has to be greater than 1.
    //!
    //! @param[in]  cf64Val             - Input value A
    //! @param[in]  ccatPointList       - Points of LUT (X,Y) (array size/length: `cu8PointCnt`)
    //!
    //! @param[in]  cu8PointCnt         - Quantity of LUT nodes/points (greater than 1)
    //! @param[in]  ceFloatLutModeFirst - Behavior for output when input cf64Val is not
    //!                                   covered by ccatPointList (to small)
    //! @param[in]  ceFloatLutModeLast  - Behavior for output when input cf64Val is not
    //!                                   covered by ccatPointList (to large)
    //! @param[out] pcf64Result         - Result B of LUT
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_CONFIG        - cu8PointCnt is smaller than `2`
    //! @retval     R_MONOTONY      - X values not strictly monotonically rising  (only check for used points)
    //! @retval     R_INCONSISTENT  - cf64Val is NaN
    //! @sa `eCheckLutPointsF64()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcLutF64( const TFloat64              cf64Val            ,
                                const TPntF64       const   ccatPointList[]    ,
                                const TUint8                cu8PointCnt        ,
                                const EFloatLutMode         ceFloatLutModeFirst,
                                const EFloatLutMode         ceFloatLutModeLast ,
                                      TFloat64*     const   pcf64Result
                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates euler integration by accumulating the input value
    //! @details
    //! \f{eqnarray*}{pcf64AccInt_{k+1} &=& pcf64AccInt_{k} + cf64Val \cdot cf64CycleTime  \f}
    //! @param[in]      cf64Val         - [-] Integrator growth
    //! @param[in,out]  pcf64AccInt     - [s] Accumulated integration value
    //! @param[in]      cf64CycleTime   - [s] Cycle time
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf64CycleTime less than or equal to zero
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerIntegrationF64(    const TFloat64          cf64Val          ,
                                                      TFloat64* const   pcf64AccInt  ,
                                                const TFloat64          cf64CycleTime
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates euler derivation
    //! @details
    //!     Calculates euler derivation by given value difference `cf64Val - cf64ValOld` and
    //!     time `cf64CycleTime`.
    //!     After the derivation has been calculated `pcf64ValOld` will set to `cf64Val`
    //!
    //! @param[in]      cf64Val         - [-] Value
    //! @param[in,out]  pcf64ValOld     - [-] Previous value
    //! @param[in]      cf64CycleTime   - [ms] CycleTime
    //! @param[out]     pcf64Result     - [1/ms] Calculated derivation
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf64CycleTime less than or equal to 0
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerDerivationF64( const TFloat64          cf64Val      ,
                                                  TFloat64* const   pcf64ValOld,
                                            const TFloat64          cf64CycleTime,
                                                  TFloat64* const   pcf64Result
                                            );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates low pass first order (euler) natural frequency input
    //
    //           w      |           diff(y(t),t)
    //  G(s)= -------   |  y(t)  + -------------- +  = u(t)
    //         w + s    |                w
    //
    //! @details
    //!
    //! \f{eqnarray*}{y(t) + \frac{\partial(y(t),t)}{\omega} &=& u(t) \mapsto G(s) = \frac{\omega}{\omega + s} \f}
    //!
    //!  cf32FOmega examples:
    //! - CycleTime Unit is [ 1ms] -> Unit Frequency is [ 1kHz]
    //! - CycleTime Unit is [10ms] -> Unit Frequency is [100Hz]
    //! - CycleTime Unit is [  1s] -> Unit Frequency is [  1Hz]
    //!
    //! After execution `pcf32Result` replaces the value of `pcf32LowState`
    //!
    //! @param[in]      cf32Val         - [-] Filter input value u
    //! @param[in,out]  pcf32LowState   - [-] Starting output value y
    //! @param[in]      cf32CycleTime   - [s] Cycle time
    //! @param[in]      cf32FOmega      - [1/s] Filter circular frequency omega
    //! @param[out]     pcf32Result     - [-] Filter output y
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE
    //!     - cf32CycleTime is less than or equal to zero
    //!     - cf32FOmega is less than zero
    //!
    //! @sa `eCalcEulerLowPass1TimeF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerLowPass1OmegaF32(  const TFloat32          cf32Val      ,
                                                      TFloat32* const   pcf32LowState,
                                                const TFloat32          cf32CycleTime,
                                                const TFloat32          cf32FOmega   ,
                                                      TFloat32* const   pcf32Result
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates low pass first order (euler) Time constant input
    //               1       |
    //  G(s) =    -------    |  y(t)  + T diff(y(t),t) +  = u(t)
    //            1 + T s    |
    //! @details
    //! \f{eqnarray*}{y(t) + T \cdot \partial(y(t),t) &=& u(t) \mapsto G(s) = \frac{1}{1 + Ts} \f}
    //!
    //! After execution `pcf32Result` replaces the value of `pcf32LowState`
    //!
    //! @param[in]      cf32Val         - [-] Filter input value u
    //! @param[in,out]  pcf32LowState   - [-] Starting output value y
    //! @param[in]      cf32CycleTime   - [s] Cycle time
    //! @param[in]      cf32FConstant   - [s] Filter time constant T
    //! @param[out]     pcf32Result     - [-] Filter output y
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf32CycleTime is less than or equal to zero
    //! @retval     R_PARAMETER     - cf32FConstant is less than or equal to zero
    //!
    //! @sa `eCalcEulerLowPass1OmegaF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerLowPass1TimeF32(   const TFloat32          cf32Val      ,
                                                      TFloat32* const   pcf32LowState,
                                                const TFloat32          cf32CycleTime,
                                                const TFloat32          cf32FConstant,
                                                      TFloat32* const   pcf32Result
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates low pass first order (euler) natural frequency input
    //
    //           w      |           diff(y(t),t)
    //  G(s)= -------   |  y(t)  + -------------- +  = u(t)
    //         w + s    |                w
    //
    //! @details
    //!
    //! \f{eqnarray*}{y(t) + \frac{\partial(y(t),t)}{\omega} &=& u(t) \mapsto G(s) = \frac{\omega}{\omega + s} \f}
    //!
    //!  cf64FOmega examples:
    //! - CycleTime Unit is [ 1ms] -> Unit Frequency is [ 1kHz]
    //! - CycleTime Unit is [10ms] -> Unit Frequency is [100Hz]
    //! - CycleTime Unit is [  1s] -> Unit Frequency is [  1Hz]
    //!
    //! After execution `pcf64Result` replaces the value of `pcf64LowState`
    //!
    //! @param[in]      cf64Val         - [-] Filter input value u
    //! @param[in,out]  pcf64LowState   - [-] Starting output value y
    //! @param[in]      cf64CycleTime   - [s] Cycle time
    //! @param[in]      cf64FOmega      - [1/s] Filter circular frequency omega
    //! @param[out]     pcf64Result     - [-] Filter output y
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE
    //!     - cf64CycleTime is less than or equal to zero
    //!     - cf64FOmega is less than zero
    //!
    //! @sa `eCalcEulerLowPass1TimeF64()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerLowPass1OmegaF64(  const TFloat64          cf64Val      ,
                                                      TFloat64* const   pcf64LowState,
                                                const TFloat64          cf64CycleTime,
                                                const TFloat64          cf64FOmega   ,
                                                      TFloat64* const   pcf64Result
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates low pass first order (euler) Time constant input
    //               1       |
    //  G(s) =    -------    |  y(t)  + T diff(y(t),t) +  = u(t)
    //            1 + T s    |
    //! @details
    //! \f{eqnarray*}{y(t) + T \cdot \partial(y(t),t) &=& u(t) \mapsto G(s) = \frac{1}{1 + Ts} \f}
    //!
    //! After execution `pcf64Result` replaces the value of `pcf64LowState`
    //!
    //! @param[in]      cf64Val         - [-] Filter input value u
    //! @param[in,out]  pcf64LowState   - [-] Starting output value y
    //! @param[in]      cf64CycleTime   - [s] Cycle time
    //! @param[in]      cf64FConstant   - [s] Filter time constant T
    //! @param[out]     pcf64Result     - [-] Filter output y
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf64CycleTime is less than or equal to zero
    //! @retval     R_PARAMETER     - cf64FConstant is less than or equal to zero
    //!
    //! @sa `eCalcEulerLowPass1OmegaF64()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerLowPass1TimeF64(   const TFloat64          cf64Val      ,
                                                      TFloat64* const   pcf64LowState,
                                                const TFloat64          cf64CycleTime,
                                                const TFloat64          cf64FConstant,
                                                      TFloat64* const   pcf64Result
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates high pass first order (euler) natural frequency input
    //          s      |
    // G(s)= -------   |   w y(t) + diff(y(t),t) = diff(u(t),t)
    //        s + w    |
    //! @details
    //! \f{eqnarray*}{\omega \cdot y(t) + \partial(y(t),t) &=& \partial (u(t),t) \mapsto G(s) = \frac{s}{s + \omega} \f}
    //!
    //!  cf32FOmega examples:
    //! - CycleTime Unit is [ 1ms] -> Unit Frequency is [ 1kHz]
    //! - CycleTime Unit is [10ms] -> Unit Frequency is [100Hz]
    //! - CycleTime Unit is [  1s] -> Unit Frequency is [  1Hz]
    //!
    //! After execution
    //! - `cf32Val` replaces the value of `af32HighState[HIGH_PASS_STATE_IN]`
    //! - `pcf32Result` replaces the value of `af32HighState[HIGH_PASS_STATE_OUT]`
    //!
    //! @param[in]      cf32Val         - [-] Filter input value u
    //! @param[in,out]  af32HighState   - [-] Starting values (u/y)
    //! @param[in]      cf32CycleTime   - [s] Cycle time
    //! @param[in]      cf32FOmega      - [1/s] Filter circular frequency
    //! @param[out]     pcf32Result     - [-] Filter output y
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf32CycleTime is less than or equal to zero
    //! @retval     R_PARAMETER     - cf32FOmega is less than zero
    //!
    //! @sa `eCalcEulerHighPass1TimeF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerHighPass1OmegaF32( const TFloat32          cf32Val                              ,
                                                      TFloat32          af32HighState[HIGH_PASS_STATE_CNT]  ,
                                                const TFloat32          cf32CycleTime                        ,
                                                const TFloat32          cf32FOmega                           ,
                                                      TFloat32* const   pcf32Result
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates high pass first order (euler) time constant input
    //         T s     | 
    // G(s)= --------  |  y(t) + T * diff(y(t),t) = T * diff(u(t),t)
    //       1 + T s   | 
    //! @details
    //! \f{eqnarray*}{{y(t) + T \cdot \partial(y(t),t) &=& T \cdot \partial (u(t),t) \mapsto G(s) = \frac{Ts}{1 + Ts} \f}
    //!
    //! After execution
    //! - `cf32Val` replaces the value of `af32HighState[HIGH_PASS_STATE_IN]`
    //! - `pcf32Result` replaces the value of `af32HighState[HIGH_PASS_STATE_OUT]`
    //!
    //! @param[in]      cf32Val         - [-] Filter input value u
    //! @param[in,out]  af32HighState   - [-] Starting values (u/y)
    //! @param[in]      cf32CycleTime   - [s] Cycle time
    //! @param[in]      cf32FConstant   - [s] Filter time constant
    //! @param[out]     pcf32Result     - [-] Filter output y
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf32CycleTime is less than or equal to zero
    //! @retval     R_PARAMETER     - cf32FConstant is less than or equal to zero
    //!
    //! @sa `eCalcEulerHighPass1OmegaF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerHighPass1TimeF32(  const TFloat32          cf32Val                              ,
                                                      TFloat32          af32HighState[HIGH_PASS_STATE_CNT]  ,
                                                const TFloat32          cf32CycleTime                        ,
                                                const TFloat32          cf32FConstant                        ,
                                                      TFloat32* const   pcf32Result
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates high pass first order (euler) natural frequency input
    //          s      |
    // G(s)= -------   |   w y(t) + diff(y(t),t) = diff(u(t),t)
    //        s + w    |
    //! @details
    //! \f{eqnarray*}{\omega \cdot y(t) + \partial(y(t),t) &=& \partial (u(t),t) \mapsto G(s) = \frac{s}{s + \omega} \f}
    //!
    //!  cf64FOmega examples:
    //! - CycleTime Unit is [ 1ms] -> Unit Frequency is [ 1kHz]
    //! - CycleTime Unit is [10ms] -> Unit Frequency is [100Hz]
    //! - CycleTime Unit is [  1s] -> Unit Frequency is [  1Hz]
    //!
    //! After execution
    //! - `cf64Val` replaces the value of `af64HighState[HIGH_PASS_STATE_IN]`
    //! - `pcf64Result` replaces the value of `af64HighState[HIGH_PASS_STATE_OUT]`
    //!
    //! @param[in]      cf64Val         - [-] Filter input value u
    //! @param[in,out]  af64HighState   - [-] Starting values (u/y)
    //! @param[in]      cf64CycleTime   - [s] Cycle time
    //! @param[in]      cf64FOmega      - [1/s] Filter circular frequency
    //! @param[out]     pcf64Result     - [-] Filter output y
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf64CycleTime is less than or equal to zero
    //! @retval     R_PARAMETER     - cf64FOmega is less than zero
    //!
    //! @sa `eCalcEulerHighPass1TimeF64()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerHighPass1OmegaF64( const TFloat64          cf64Val                              ,
                                                      TFloat64          af64HighState[HIGH_PASS_STATE_CNT]  ,
                                                const TFloat64          cf64CycleTime                        ,
                                                const TFloat64          cf64FOmega                           ,
                                                      TFloat64* const   pcf64Result
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates high pass first order (euler) time constant input
    //         T s     | 
    // G(s)= --------  |  y(t) + T * diff(y(t),t) = T * diff(u(t),t)
    //       1 + T s   | 
    //! @details
    //! \f{eqnarray*}{{y(t) + T \cdot \partial(y(t),t) &=& T \cdot \partial (u(t),t) \mapsto G(s) = \frac{Ts}{1 + Ts} \f}
    //!
    //! After execution
    //! - `cf64Val` replaces the value of `af64HighState[HIGH_PASS_STATE_IN]`
    //! - `pcf64Result` replaces the value of `af64HighState[HIGH_PASS_STATE_OUT]`
    //!
    //! @param[in]      cf64Val         - [-] Filter input value u
    //! @param[in,out]  af64HighState   - [-] Starting values (u/y)
    //! @param[in]      cf64CycleTime   - [s] Cycle time
    //! @param[in]      cf64FConstant   - [s] Filter time constant
    //! @param[out]     pcf64Result     - [-] Filter output y
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - cf64CycleTime is less than or equal to zero
    //! @retval     R_PARAMETER     - cf64FConstant is less than or equal to zero
    //!
    //! @sa `eCalcEulerHighPass1OmegaF64()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcEulerHighPass1TimeF64(  const TFloat64          cf64Val                              ,
                                                      TFloat64          af64HighState[HIGH_PASS_STATE_CNT]  ,
                                                const TFloat64          cf64CycleTime                        ,
                                                const TFloat64          cf64FConstant                        ,
                                                      TFloat64* const   pcf64Result
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculate of polynomials
    //! @details
    //!\f{eqnarray*}{
    //!Result &=& \[ \sum_{i=0}^{Order - 1} Coefficients[i] \cdot f32Val^i  \] \cr
    //!&=& Coefficients[0] \cdot f32Val^0 \cr
    //!&+& Coefficients[1] \cdot f32Val^1 \cr
    //!&+& ... \cr
    //!&+& Coefficients[Order] \cdot f32Val^{Order} \cr
    //!\f}
    //          *pf32Result =  caf32Coefficients[0]
    //                        +caf32Coefficients[1]*f32Val
    //                        +caf32Coefficients[2]*f32Val^2
    //                        + ...
    //! @param[in]  cf32Val             - [-] Value
    //! @param[in]  caf32Coefficients   - [arr] Polynomial coefficients
    //! @param[in]  cu8Order            - [-] Polynomial order / number of coefficients
    //! @param[out] pcf32Result         - [-] Actual output
    //! @retval     R_OKAY           - Faultless execution
    //! @retval     R_NULL_POINTER   - NULL pointer
    //! @retval     R_RANGE          - cu8Order out of bounds [ 1 , \ref U8_F32_POLY_MAX ] 
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcPolynomialF32(  const TFloat32          cf32Val            ,
                                        const TFloat32          caf32Coefficients[],
                                        const TUint8            cu8Order           ,
                                              TFloat32* const   pcf32Result
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculate of polynomials
    //! @details
    //!\f{eqnarray*}{
    //!Result &=& \[ \sum_{i=0}^{Order - 1} Coefficients[i] \cdot f64Val^i  \] \cr
    //!&=& Coefficients[0] \cdot f64Val^0 \cr
    //!&+& Coefficients[1] \cdot f64Val^1 \cr
    //!&+& ... \cr
    //!&+& Coefficients[Order] \cdot f64Val^{Order}
    //!\f}
    //          *pf64Result =   caf64Coefficients[0]
    //                        + caf64Coefficients[1]*f64Val
    //                        + caf64Coefficients[2]*f64Val^2
    //                        + ...
    //! @param[in]  cf64Val             - [-] Value
    //! @param[in]  caf64Coefficients   - [arr] Polynomial coefficients
    //! @param[in]  cu8Order            - [-] Polynomial order / number of coefficients
    //! @param[out] pcf64Result         - [-] Actual output
    //! @retval     R_OKAY           - Faultless execution
    //! @retval     R_NULL_POINTER   - NULL pointer
    //! @retval     R_RANGE          - cu8Order out of bounds [ 1 , \ref U8_F64_POLY_MAX ]
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcPolynomialF64(  const TFloat64          cf64Val            ,
                                        const TFloat64          caf64Coefficients[],
                                        const TUint8            cu8Order           ,
                                              TFloat64* const   pcf64Result
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates simple PID
    //!
    //! @note
    //!     The physical unit should be the same for all time values:
    //!     - `cf32CycleTime`
    //!     - `caf32Gains[PID_INT_GAIN]`
    //!     - `caf32Gains[PID_DER_GAIN]`
    //! @param[in]      cf32ActVal      - [-] Actual Value
    //! @param[in]      cf32CmdVal      - [-] Command Value
    //! @param[in]      caf32Gains[0]   - [-] Proportional gain \ref PID_PRO_GAIN
    //! @param[in]      caf32Gains[1]   - [s] Integration time constant \ref PID_INT_GAIN
    //! @param[in]      caf32Gains[2]   - [s] Differentiation time constant \ref PID_DER_GAIN
    //! @param[in,out]  af32State[0]    - [-] Accumulated integrator value \ref PID_INT_STATE
    //! @param[in,out]  af32State[1]    - [1/s] Current control error divided by cycle time \ref PID_DER_STATE
    //! @param[in]      cf32CycleTime   - [s] Cycle time
    //! @param[out]     pcf32Result     - [-] Pointer to store result
    //! @param[in]      cePidType       - Used \ref EFloatSigPidTyp "pid type"
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_PARAMETER     - At least one gain in `caf32Gains` is less than zero
    //! @retval     R_CONFIG        - cf32CycleTime is less than or equal to zero
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcPidSimpleF32(   const TFloat32          cf32ActVal                   ,
                                        const TFloat32          cf32CmdVal                   ,
                                        const TFloat32          caf32Gains[PID_GAIN_CNT]    ,
                                              TFloat32          af32State[PID_STATE_CNT]    ,
                                        const TFloat32          cf32CycleTime                ,
                                              TFloat32* const   pcf32Result                  ,
                                        const EFloatSigPidTyp   cePidType
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculates simple PID
    //!
    //! @note
    //!     The physical unit should be the same for all time values:
    //!     - `cf64CycleTime`
    //!     - `caf64Gains[PID_INT_GAIN]`
    //!     - `caf64Gains[PID_DER_GAIN]`
    //! @param[in]      cf64ActVal      - [-] Actual Value
    //! @param[in]      cf64CmdVal      - [-] Command Value
    //! @param[in]      caf64Gains[0]   - [-] Proportional gain \ref PID_PRO_GAIN
    //! @param[in]      caf64Gains[1]   - [s] Integration time constant \ref PID_INT_GAIN
    //! @param[in]      caf64Gains[2]   - [s] Differentiation time constant \ref PID_DER_GAIN
    //! @param[in,out]  af64State[0]    - [-] Accumulated integrator value \ref PID_INT_STATE
    //! @param[in,out]  af64State[1]    - [1/s] Current control error divided by cycle time \ref PID_DER_STATE
    //! @param[in]      cf64CycleTime   - [s] Cycle time
    //! @param[out]     pcf64Result     - [-] Pointer to store result
    //! @param[in]      cePidType       - Used \ref EFloatSigPidTyp "pid type"
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_PARAMETER     - At least one gain in `caf64Gains` is less than zero
    //! @retval     R_CONFIG        - cf64CycleTime is less than or equal to zero
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcPidSimpleF64(   const TFloat64          cf64ActVal                   ,
                                        const TFloat64          cf64CmdVal                   ,
                                        const TFloat64          caf64Gains[PID_GAIN_CNT]    ,
                                              TFloat64          af64State[PID_STATE_CNT]    ,
                                        const TFloat64          cf64CycleTime                ,
                                              TFloat64* const   pcf64Result                  ,
                                        const EFloatSigPidTyp   cePidType
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief  Trajectory with continuous and differentiable position and velocity output
    //! @details
    //! Calculate a continuous, differentiable trajectory for transition
    //! between two points.
    //! 
    //! Time and output position are normalized in the range `[ 0.0f , 1.0f ]`.
    //! 
    //! The trajectory starts and finishes with zero velocity and acceleration.
    //! 
    //! The position as well as the velocity output is continuous and differentiable.
    //! 
    //! \htmlonly<img width="60%" src="SigFloatMath_CalcNormPolyTrajectory.png" alt="SigFloatMath_CalcNormPolyTrajectory.png">\endhtmlonly
    //! \htmlonly <br clear="all"> \endhtmlonly
    //! 
    //! @note
    //!     - For cf32ActTime [-inf,0] the output is pf32ActX,pf32ActdX,pf32ActddX = [0.0f,0.0f,0.0f]
    //!     - For cf32ActTime [1,inf]  the output is pf32ActX,pf32ActdX,pf32ActddX = [1.0f,0.0f,0.0f]
    //!     - The maximum absolute velocity is present when `cf32ActTime` is 0.5f.
    //!
    //! @param[in]  cf32ActTime     - [-] Actual normalized time
    //! @param[out] pf32ActX        - [-] Position at `cf32ActTime`
    //! @param[out] pf32ActdX       - [1/s] Velocity at `cf32ActTime`
    //! @param[out] pf32ActddX      - [1/s^2] Acceleration at `cf32ActTime`
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcNormPolyTrajectoryF32(   const   TFloat32    cf32ActTime  ,
                                                         TFloat32* pf32ActX,
                                                         TFloat32* pf32ActdX,
                                                         TFloat32* pf32ActddX
                                                 );

    //---------------------------------------------------------------------------------------------
    //! @brief  Trajectory with continuous and differentiable position and velocity output
    //! @details
    //! Calculate a continuous, differentiable trajectory for transition
    //! between two points.
    //!
    //! Time and output position are normalized in the range `[ 0.0 , 1.0 ]`.
    //!
    //! The trajectory starts and finishes with zero velocity and acceleration.
    //!
    //! The position as well as the velocity output is continuous and differentiable.
    //!
    //! \htmlonly<img width="60%" src="SigFloatMath_CalcNormPolyTrajectory.png" alt="SigFloatMath_CalcNormPolyTrajectory.png">\endhtmlonly
    //! \htmlonly <br clear="all"> \endhtmlonly
    //!
    //! @note
    //!     - For cf64ActTime [-inf,0] the output is pf64ActX,pf64ActdX,pf64ActddX = [0.0 ,0.0 ,0.0 ]
    //!     - For cf64ActTime [1,inf]  the output is pf64ActX,pf64ActdX,pf64ActddX = [1.0 ,0.0 ,0.0 ]
    //!     - The maximum absolute velocity is present when `cf64ActTime` is 0.5.
    //!
    //! @param[in]  cf64ActTime     - [-] Actual normalized time
    //! @param[out] pf64ActX        - [-] Position at `cf64ActTime`
    //! @param[out] pf64ActdX       - [1/s] Velocity at `cf64ActTime`
    //! @param[out] pf64ActddX      - [1/s^2] Acceleration at `cf64ActTime`
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcNormPolyTrajectoryF64(  const  TFloat64    cf64ActTime  ,
                                                       TFloat64*   pf64ActX    ,
                                                       TFloat64*   pf64ActdX   ,
                                                       TFloat64*   pf64ActddX
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief  Trajectory with continuous and differentiable position output (constant acceleration)
    //! @details
    //! Calculate a continuous, differentiable trajectory for transition
    //! between two points.
    //!
    //! Time and output position are normalized in the range `[ 0.0f , 1.0f ]`.
    //!
    //! The trajectory starts and finishes with zero velocity and acceleration.
    //!
    //! The position output is continuous and differentiable.
    //!
    //! \htmlonly<img width="60%" src="SigFloatMath_CalcConstAccTrajectory.png" alt="SigFloatMath_CalcConstAccTrajectory.png">\endhtmlonly
    //! \htmlonly <br clear="all"> \endhtmlonly
    //! @note
    //! - For cf32ActTime [-inf,0] the output is pf32ActX,pf32ActdX,pf32ActddX = [0.0f,0.0f,0.0f]
    //! - For cf32ActTime [1,inf]  the output is pf32ActX,pf32ActdX,pf32ActddX = [1.0f,0.0f,0.0f]
    //! - The maximum absolute velocity is present when `cf32ActTime` is 0.5f.
    //!
    //! Maximum absolute velocity at cf32ActTime = 0.5f.
    //! Internal computation of time slots based on used acceleration.
    //! Minimal needed cf32UsedAcc is 4.0f.
    //  
    //  Acceleration: | |__________
    //                             |_|
    //                0.0f           1.0f
    //! @param[in]  cf32UsedAcc     - Used Acceleration
    //! @param[in]  cf32ActTime     - ActTime
    //! @param[out] pf32ActX        - ActX actual X at ActTime
    //! @param[out] pf32ActdX       - ActdX actual velocity from X at ActTime
    //! @param[out] pf32ActddX      - ActddX actual acceleration from X at ActTime
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_CONFIG        - cf32UsedAcc is to low must be at least 4.0f
    //! @retval     R_NULL_POINTER  - NULL pointer
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcConstAccTrajectoryF32(  const   TFloat32    cf32UsedAcc  ,
                                                const   TFloat32    cf32ActTime  ,
                                                        TFloat32*   pf32ActX    ,
                                                        TFloat32*   pf32ActdX   ,
                                                        TFloat32*   pf32ActddX
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief  Trajectory with continuous and differentiable position output (constant acceleration)
    //! @details
    //! Calculate a continuous, differentiable trajectory for transition
    //! between two points.
    //!
    //! Time and output position are normalized in the range `[ 0.0 , 1.0 ]`.
    //!
    //! The trajectory starts and finishes with zero velocity and acceleration.
    //!
    //! The position output is continuous and differentiable.
    //!
    //! \htmlonly<img width="60%" src="SigFloatMath_CalcConstAccTrajectory.png" alt="SigFloatMath_CalcConstAccTrajectory.png">\endhtmlonly
    //! \htmlonly <br clear="all"> \endhtmlonly
    //!
    //! @note
    //! - For cf64ActTime [-inf,0] the output is pf64ActX,pf64ActdX,pf64ActddX = [0.0,0.0,0.0]
    //! - For cf64ActTime [1,inf]  the output is pf64ActX,pf64ActdX,pf64ActddX = [1.0,0.0,0.0]
    //! - The maximum absolute velocity is present when `cf64ActTime` is 0.5.
    //!
    //! Maximum absolute velocity at cf64ActTime = 0.5.
    //! Internal computation of time slots based on used acceleration.
    //! Minimal needed cf64UsedAcc is 4.0.
    //!
    //  Acceleration: | |__________
    //                             |_|
    //                0.0            1.0
    //! @param[in]  cf64UsedAcc     - Used Acceleration
    //! @param[in]  cf64ActTime     - ActTime
    //! @param[out] pf64ActX        - ActX actual X at ActTime
    //! @param[out] pf64ActdX       - ActdX actual velocity from X at ActTime
    //! @param[out] pf64ActddX      - ActddX actual acceleration from X at ActTime
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_CONFIG        - cf64UsedAcc is lower than 4.0
    //! @retval     R_NULL_POINTER  - NULL pointer
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCalcConstAccTrajectoryF64(  const  TFloat64    cf64UsedAcc  ,
                                                const  TFloat64    cf64ActTime  ,
                                                       TFloat64*   pf64ActX    ,
                                                       TFloat64*   pf64ActdX   ,
                                                       TFloat64*   pf64ActddX
                                                );

// d) Trigonometric Float Math

    // sin cos tan
    // arcsin arccos arctan
    // sinh cosh tanh
    // exp log

    //---------------------------------------------------------------------------------------------
    //! @brief      Get sine of float64
    //! @param[in]  cf64In    [  X] InValue in radians
    //! @retval     TFloat64  [f64] sin(X) in [-1.0,...,1.0]
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Sin(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get cosine of float64
    //! @param[in]  cf64In    [  X] InValue in radians
    //! @retval     TFloat64  [f64] cos(X) in [-1.0,...,1.0]
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Cos(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get tangent of float64
    //! @brief      for multiples of pi/2 tan(X) is singular and output goes to signal overflow
    //! @param[in]  cf64In    [  X] InValue in radians
    //! @retval     TFloat64  [f64] tan(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Tan(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get arcsine of float64
    //! @param[in]  cf64In    [  X] InValue in [-1.0,...,1.0] outside -> nan
    //! @retval     TFloat32  [f64] arcsin(X) in radians in [-pi/2,...,pi/2]
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Asin(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get arccosine of float64
    //! @param[in]  cf64In    [  X] InValue in [-1.0,...,1.0] outside -> nan
    //! @retval     TFloat64  [f64] arccos(X) in radians in [0,...,pi]
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Acos(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get atan2 of float64
    //! @param[in]  cf64Y      [  Y] InValue Y
    //! @param[in]  cf64X      [  X] InValue X
    //! @retval     TFloat64  [f32] atan2(Y,X)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Atan2(const TFloat64 cf64Y,const TFloat64 cf64X);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get hyperbolic sine of float64
    //! @param[in]  cf64In    [  X] InValue
    //! @retval     TFloat64  [f64] sinh(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Sinh(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get arctangent of float64
    //! @param[in]  cf64In    [  X] InValue
    //! @retval     TFloat64  [f64] arctan(X) in radians
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Atan(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get hyperbolic cosine of float64
    //! @param[in]  cf64In    [  X] InValue
    //! @retval     TFloat64  [f64] cosh(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Cosh(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get hyperbolic tangent of float64
    //! @param[in]  cf64In    [  X] InValue
    //! @retval     TFloat64  [f64] tanh(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Tanh(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Calculate exponentiation with double precision
    //! @details    Compute: e^(cf64In)
    //!
    //! @param[in]  cf64In    [  X] InValue
    //! @retval     TFloat64  [f64] exp(X)
    //! @sa `f64PowF64()`
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Exp(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get logarithm of float64 as inverse exponentiation X= exp (log (X))
    //! @details    Compute the natural (base e) logarithm of cf64In.
    //!
    //! @param[in]  cf64In    [  X] InValue
    //! @retval     TFloat64  [f64] log(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Log(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get logarithm of float64 based on identity X = 10^(log10(X))
    //! @details    Compute the common (base 10) logarithm of cf64In.
    //!
    //! @param[in]  cf64In    [  X] InValue
    //! @retval     TFloat64  [f64] log10(X)
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64Log10(const TFloat64 cf64In);

    //---------------------------------------------------------------------------------------------
    //! @brief      Get logarithm of float64 based on identity X = B^(logB(X))
    //! @details    Compute the logarithm with given base of cf64B.
    //!
    //! @attention  The following definitions alter the return value with descending priority:
    //!     - Return \ref F64_ZERO when `cf64X` is \ref F64_ONE regardless of `cf64B`.
    //!     - Return \ref F64_ONE when `cf64B` is \ref F64_ONE regardless of `cf64X`.
    //!
    //! @param[in]  cf64B    [  B] InValue for Base
    //! @param[in]  cf64X    [  X] InValue
    //! @retval     TFloat64    [-] logB(X)
    //! @retval     NaN
    //!     - cf64B is \ref F64_ZERO
    //!     - cf64B is negative
    //!     - cf64B is NaN
    //!     - cf64X is negative
    //!     - cf64X is NaN
    //---------------------------------------------------------------------------------------------
    extern TFloat64 f64LogB(const TFloat64 cf64B,const TFloat64 cf64X);


    // e) Matrix Float Math

    //---------------------------------------------------------------------------------------------
    //! @brief      Create matrix structure pointing on src array
    //!
    //! @param[in,out]  pctMatrixF32    - [-] Pointer to created matrix structure
    //! @param[in]  ceCntRow        - [-] Number of rows for matrix
    //! @param[in]  ceCntCol        - [-] Number of columns for matrix
    //! @param[in]  af32SrcArray    - [arr] Source array of matrix elements
    //!                               (all matrix elements point to specific array entry)
    //! @param[in]  cu8ArrayLength  - [-] Total number of matrix elements (ceCntCol * ceCntRow)
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - Incompatible matrix dimensions and array length
    //---------------------------------------------------------------------------------------------
    extern ERetVal eCreateMatrixFromArrayF32(           TMatrixF32* const   pctMatrixF32  ,
                                                const   EMatxDim            ceCntRow      ,
                                                const   EMatxDim            ceCntCol      ,
                                                        TFloat32            af32SrcArray[],
                                                const   TUint8              cu8ArrayLength
                                                );

    //---------------------------------------------------------------------------------------------
    //! @brief      Scale Matrix A with Scalar f32Scale
    //! @param[in]  pctMatrixF32A   - [stu] Pointer for created matrix structure
    //! @param[in]  cf32Scale       - [-] Scalar multiplier
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_CONFIG        - Matrix is not created
    //! @sa `eCreateMatrixFromArrayF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eMatrixScaleF32(         TMatrixF32* const   pctMatrixF32A,
                                    const   TFloat32            cf32Scale
                                    );

    //---------------------------------------------------------------------------------------------
    //! @brief      Scale Matrix A with Scalar f32Scale to Matrix B
    //! @param[in]  cpctMatrixF32A  - [stu] Pointer to created matrix structure
    //! @param[in]  cf32Scale       - [-] Scalar multiplier
    //! @param[out] pctMatrixF32B   - [stu] Pointer to scaled matrix structure
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_CONFIG        - Matrix `cpctMatrixF32A` is not created
    //! @sa `eCreateMatrixFromArrayF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eScaleMatrixF32( const   TMatrixF32* const   cpctMatrixF32A,
                                            TMatrixF32* const   pctMatrixF32B,
                                    const   TFloat32            cf32Scale
                                    );

    //---------------------------------------------------------------------------------------------
    //! @brief      Transpose Matrix A
    //! @param[in]  pctMatrixF32A    - Pointer to created matrix structure
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_CONFIG        - Matrix is not created
    //! @sa `eCreateMatrixFromArrayF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eMatrixTransposeF32( TMatrixF32* const   pctMatrixF32A);

    //---------------------------------------------------------------------------------------------
    //! @brief      writes result of Transpose Matrix A to matrix B
    //! @pre        
    //!     All matrices must have the transposed dimensions.
    //!     E.g.: Matrix A is created with dimensions m x n. 
    //!     Thus matrix B requires creation with dimensions n x m.
    //!
    //! @param[in]      cpctMatrixF32A  - Pointer to created matrix structure
    //! @param[in,out]  pctMatrixF32B   - Pointer to created matrix structure
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - Incompatible matrix dimensions
    //! @retval     R_CONFIG        - At least one Matrix is not created
    //! @sa `eCreateMatrixFromArrayF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eTransposeMatrixF32( const   TMatrixF32* const   cpctMatrixF32A,
                                                TMatrixF32* const   pctMatrixF32B
                                        );

    //---------------------------------------------------------------------------------------------
    //! @brief      Add Matrix B to Matrix A
    //! @pre        All matrices must have the same dimensions
    //! @param[in,out]  pctMatrixF32A   - Pointer to created matrix structure
    //! @param[in]      cpctMatrixF32B  - Pointer to created matrix structure
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - Incompatible matrix dimensions
    //! @retval     R_CONFIG        - At least one Matrix is not created
    //! @sa `eCreateMatrixFromArrayF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eAddMatrixF32(           TMatrixF32* const   pctMatrixF32A,
                                    const   TMatrixF32* const   cpctMatrixF32B
                                    );

    //---------------------------------------------------------------------------------------------
    //! @brief      Sum of Matrix B and Matrix A to Matrix C
    //! @pre        All matrices must have the same dimensions
    //! @param[in]  cpctMatrixF32A    - Pointer to created matrix structure
    //! @param[in]  cpctMatrixF32B    - Pointer to created matrix structure
    //! @param[in]  pctMatrixF32C    - Pointer to created matrix structure
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - Incompatible matrix dimensions
    //! @retval     R_CONFIG        - At least one Matrix is not created
    //! @sa `eCreateMatrixFromArrayF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eSumMatrixF32(   const   TMatrixF32* const   cpctMatrixF32A,
                                    const   TMatrixF32* const   cpctMatrixF32B,
                                            TMatrixF32* const   pctMatrixF32C
                                    );

    //---------------------------------------------------------------------------------------------
    //! @brief      Multiplication of Matrix A and Matrix B to Matrix C (C=A*B)
    //! @pre        All matrices must have the same dimensions
    //! @param[in]  cpctMatrixF32A  - Pointer to created matrix structure
    //! @param[in]  cpctMatrixF32B  - Pointer to created matrix structure
    //! @param[out] pctMatrixF32C   - Pointer to matrix multiply result structure 
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_RANGE         - Incompatible matrix dimensions
    //! @retval     R_CONFIG        - At least one Matrix is not created
    //! @sa `eCreateMatrixFromArrayF32()`
    //---------------------------------------------------------------------------------------------
    extern ERetVal eMulMatrixF32(   const   TMatrixF32* const   cpctMatrixF32A,
                                    const   TMatrixF32* const   cpctMatrixF32B,
                                            TMatrixF32* const   pctMatrixF32C
                                    );
    #endif
#endif
   
