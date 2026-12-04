//**************************************************************************************************
/*!
@file       ItfTaskConfig.h
@brief      Task configuration types/declaration
@date       07.03.2022
*/
//**************************************************************************************************

#ifndef ITFTASCONFIG_H_FILE
#define ITFTASCONFIG_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/


#include <ItfTypes.h>
#include <ItfCoreApp.h>

#ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX


#define TASK_CFGLIST_STAMP          0x0ABCDEF   //!< stamp to mark tasklist

#define CORE_COUNT          _MAKE_CORE_COUNT_   //!< core count given during compilation

#define MAX_TASKS_PER_CORE                  4U  //!< max number of match app tasks per core

#define MAX_TASKS_TOTAL (MAX_TASKS_PER_CORE*CORE_COUNT) //!< max number of match app tasks in total

typedef TVoid (*TFpvAppFixInitFunc) ( TVoid );
typedef TVoid (*TFpvAppRuntimeFunc) ( TVoid );

// type to define code frame(fix init + cyclic function)
typedef struct
{
    TFpvAppFixInitFunc pfvFixInitFunc;   //!< ptr to function executed once at task start
    TFpvAppRuntimeFunc pfvRuntimeFunc;   //!< ptr to function executed periodically
} TAppCodeFrame;


// type to define function pointer for task function(internal usage)
typedef void (*TFpvTaskFunc)(void);


#define APPCFG_NUM_EXTMEM_REGIONS  6U  //!< max number of extended memory protection regions, one reserved for 0

extern unsigned int LIB_CODE_DATA_START[]; //!< start address for shared memory
extern unsigned int LIB_CODE_DATA_END[];   //!< end address for shared memory

// type to define access rights for extended memory protection regions
typedef enum
{
    MEM_REGION_NO_ACCESS        = 0U,   //! disable the access
    MEM_REGION_READ_ACCESS      = 1U,   //! only readable
    MEM_REGION_WRITE_ACCESS     = 2U,   //! only writable
    MEM_REGION_READWRITE_ACCESS = 3U    //! readable and writable
} EMemRegionAccessRights;

// type to define accessible memory ranges for specific ram types/areas(->MPU configuration)
typedef struct
{
    TUint32 u32LowerBound;      //!< lower address
    TUint32 u32UpperBound;      //!< upper address
    TUint32 u32AccessRights;    //!< access rights
} TExtMemProtRegion;


// defines to simplify taskconfig codegeneration (by HyRebuilder)

// function
#define APPCFG_EXTERNAL_TASK_FUNCTIONS(appName) \
    extern TVoid vCoreMainPrepareLoopInternal_##appName( TVoid ); \
    extern TVoid vCoreMainTriggerOneCycle_##appName( TVoid ); \
    extern void MatchTask_##appName(void);

// external symbols
#define APPCFG_EXTERNAL_DECL_DLMU(appName) \
    extern unsigned int APPTASK_##appName##_DLMU_START[]; \
    extern unsigned int APPTASK_##appName##_DLMU_END[];
#define APPCFG_EXTERNAL_DECL_DAM(appName) \
    extern unsigned int APPTASK_##appName##_DAM_START[]; \
    extern unsigned int APPTASK_##appName##_DAM_END[];
#define APPCFG_EXTERNAL_DECL_LMU(appName) \
    extern unsigned int APPTASK_##appName##_LMU_START[]; \
    extern unsigned int APPTASK_##appName##_LMU_END[];
#define APPCFG_EXTERNAL_DECL_EMEM(appName) \
    extern unsigned int APPTASK_##appName##_EMEM_START[]; \
    extern unsigned int APPTASK_##appName##_EMEM_END[];

#define APPCFG_EXTERNAL_DECL_BASEMEM(appName) \
    extern unsigned int APPTASK_##appName##_STACK_BOTTOM[]; \
    extern unsigned int APPTASK_##appName##_STACK_SIZE_WORDS[]; \
    extern unsigned int APPTASK_##appName##_DATA_START[]; \
    extern unsigned int APPTASK_##appName##_DATA_END[];

#define APPCFG_EXTERNAL_DECL_ALL_MEM(appName) \
    APPCFG_EXTERNAL_DECL_BASEMEM(appName) \
    APPCFG_EXTERNAL_DECL_DLMU(appName) \
    APPCFG_EXTERNAL_DECL_DAM(appName) \
    APPCFG_EXTERNAL_DECL_LMU(appName) \
    APPCFG_EXTERNAL_DECL_EMEM(appName)

#define APPCFG_TEMPLATE_EXTERNAL_DECLARATION(appName) \
    APPCFG_EXTERNAL_TASK_FUNCTIONS(appName) \
    APPCFG_EXTERNAL_DECL_ALL_MEM(appName)

// memory region definitions
#define APPCFG_EXTMEM_DLMU_REGION(appName) {(TUint32) &APPTASK_##appName##_DLMU_START, (TUint32) &APPTASK_##appName##_DLMU_END, MEM_REGION_READWRITE_ACCESS }
#define APPCFG_EXTMEM_DAM_REGION(appName) {(TUint32) &APPTASK_##appName##_DAM_START, (TUint32) &APPTASK_##appName##_DAM_END, MEM_REGION_READWRITE_ACCESS }
#define APPCFG_EXTMEM_LMU_REGION(appName) {(TUint32) &APPTASK_##appName##_LMU_START, (TUint32) &APPTASK_##appName##_LMU_END, MEM_REGION_READWRITE_ACCESS }
#define APPCFG_EXTMEM_EMEM_REGION(appName) {(TUint32) &APPTASK_##appName##_EMEM_START, (TUint32) &APPTASK_##appName##_EMEM_END, MEM_REGION_READWRITE_ACCESS }

#define APPCFG_EXTMEM_LIB_REGION    {(TUint32) &LIB_CODE_DATA_START, (TUint32) &LIB_CODE_DATA_END, MEM_REGION_READWRITE_ACCESS } //!< TExtMemProtRegion for shared/lib area
#define APPCFG_EXTMEM_END_REGION    { 0U, 0U, MEM_REGION_NO_ACCESS }  //!< TExtMemProtRegion that marks end of list

#define APPCFG_TASKCONTEXT_MEM(appName) \
    {(TUint32)                              8U, (TUint32)                   0xFFFFFFFFU, MEM_REGION_READ_ACCESS }, \
    {(TUint32) &APPTASK_##appName##_DATA_START, (TUint32) &APPTASK_##appName##_DATA_END, MEM_REGION_READWRITE_ACCESS }

#ifdef COMPILER_SWITCH_TAR_HW
#define APPCFG_TEMPLATE_SECTIONSTART_1(sec) \
_Pragma(#sec)
#define APPCFG_TEMPLATE_SECTIONSTART_2(sectionString) \
    APPCFG_TEMPLATE_SECTIONSTART_1(section #sectionString a 4)
#define APPCFG_TEMPLATE_SECTIONSTART(coreNumber) \
    APPCFG_TEMPLATE_SECTIONSTART_2(.CPU##coreNumber.app.taskconfiguration)

#define APPCFG_TEMPLATE_SECTIONEND(coreNumber) \
 _Pragma("section") // .CPU##coreNumber.app.taskconfiguration

#else
// on pc no specific sections/pragma
#define APPCFG_TEMPLATE_SECTIONSTART(coreNumber)
#define APPCFG_TEMPLATE_SECTIONEND(coreNumber)

#endif

// app task configuration header
#define APPCFG_TEMPLATE_LIST_HEADER(coreNumber, appNumber) \
APPCFG_TEMPLATE_SECTIONSTART(coreNumber) \
const TAppTaskList g_ctTaskListCore##coreNumber = \
{ \
    .u32Crc = 0, \
    .u32Stamp = TASK_CFGLIST_STAMP, \
    .u8Num = appNumber, \
    .atTaskCfg = \
    {

#define APPCFG_TEMPLATE_LIST_FOOTER(coreNumber) \
    } \
}; \
APPCFG_TEMPLATE_SECTIONEND(coreNumber) // end g_ctTaskListCore##coreNumber


#define APPCFG_TEMPLATE_TASKCONFIG(appName, coreNumber, taskPriority) \
        { \
            .u8Core = coreNumber,   \
            .u8Prio = taskPriority, \
            .achTaskName = #appName, \
            .atTaskContext = \
            {\
                APPCFG_TASKCONTEXT_MEM(appName) \
            },\
            .u32StackAddr = (unsigned int) &APPTASK_##appName##_STACK_BOTTOM, \
            .u32StackSize = (unsigned int) &APPTASK_##appName##_STACK_SIZE_WORDS, \
            .atExtMemRegions = \
            { \
                APPCFG_EXTMEM_DLMU_REGION(appName), \
                APPCFG_EXTMEM_DAM_REGION(appName), \
                APPCFG_EXTMEM_LMU_REGION(appName), \
                APPCFG_EXTMEM_EMEM_REGION(appName), \
                APPCFG_EXTMEM_LIB_REGION, \
                APPCFG_EXTMEM_END_REGION \
            }, \
            .pfvTaskFun = MatchTask_##appName, \
            .tCodeFrame = { .pfvFixInitFunc = vCoreMainPrepareLoopInternal_##appName, .pfvRuntimeFunc = vCoreMainTriggerOneCycle_##appName } \
       }

// type do define task configuration
typedef struct
{
    TUint8  u8Core;                         //! cpu core for task to run on 0,1,..
    TUint8  u8Prio;                         //! priority, higher value -> lower prio, match adds an offset to make sure internal tasks have higher priority
    TChar   achTaskName[APP_NAME_STR_LEN];  //! task name
    TExtMemProtRegion atTaskContext[2];     //! configuration of readable and primary writeable memory, must be 8 byte aligned
    TUint32 u32StackAddr;                   //! stack bottom addr, must be 4byte aligned
    TUint32 u32StackSize;                   //! stack size in multiples of 32bit word
    TExtMemProtRegion atExtMemRegions[APPCFG_NUM_EXTMEM_REGIONS]; //! extended memory ranges for DLMU/DAM/LMU/EMEM/SharedMem(HW dependent)

    TFpvTaskFunc pfvTaskFun;     //! task function called by OS(internal)

    TAppCodeFrame tCodeFrame;

} TAppTaskCfg;


// type to define task list
typedef struct
{
    TUint32 u32Crc;                             //! crc of task list
    TUint32 u32Stamp;                           //! marker for task list
    TUint8  u8Num;                              //! number of tasks
    TAppTaskCfg atTaskCfg[MAX_TASKS_PER_CORE];  //! list with app task configurations
} TAppTaskList;



extern const TAppTaskList* const g_capctAppTasks[CORE_COUNT];


#endif

#endif /* ITFTASCONFIG_H_FILE */
