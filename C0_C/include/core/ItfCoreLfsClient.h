//**************************************************************************************************
/*!
@file          ItfCoreLfsClient.h
@brief         Contains type definitions and declarations to use Little FileSystem(LFS) functionality in app
@warning       Prototype, interface might change in future version
@date          25.03.2025
@author        HSW

@note
To activate LFS functionality, set LFS_FEATURE_ACTIVE=YES in project.mk. This will include the necessary libraries and sets the define CORE_LFS_FEATURE_ACTIVE.
The define CORE_LFS_FEATURE_ACTIVE can be used in code to determine if LFS functions are available.

It is necessary to implement your own state machine to handle LFS requests.
Make make sure the LFS server is started  in SysCode.c:InitTaskHookCore3 (e.g. keep default template code)

To create an LFS client instance you need to create global Variables for JobData + LFS client instance:

~~~
#ifdef CORE_LFS_FEATURE_ACTIVE
// include necessary types/function declarations
#include <ItfCoreLfsClient.h>

// Create global JobDataType-variable with given buffer size 1024 using macro \ref CORE_LFS_JOB_DATA_STRUCT
CORE_LFS_JOB_DATA_STRUCT( g_tMyJobData, 1024 );
// Create global \ref TLfsClient variable
TLfsClient g_tLfsClient;

// declare type for app specific LFS handling state machine
typedef enum
{
    LFSCLIENT_PHASE_INIT,
    LFSCLIENT_PHASE_START_READ,
    LFSCLIENT_PHASE_WAIT_FOR_READ,
    LFSCLIENT_PHASE_START_WRITE,
    LFSCLIENT_PHASE_WAIT_FOR_WRITE,
    LFSCLIENT_PHASE_IDLE,
    LFSCLIENT_PHASE_ERR
} EMyLfsClientState;

// variable for app lfs handling state
static EMyLfsClientState m_eMyLfsState = LFSCLIENT_PHASE_INIT;

// boot counter example, incremented after starting app
static TUint32  m_u32BootCounter = U32_UNDEF;

// file to store boot counter, path must be absolute and include partition/file system "A:"
const TChar g_cachBootCounterFilePath[] = "A:/BootCounter.dat";

#endif // CORE_LFS_FEATURE_ACTIVE
~~~


Initialize the LFS client with eCoreLfsClientInit before vAppRun e.g. in eAppInit:

~~~
ERetVal eAppInit( TVoid )
{
    // ...
#ifdef CORE_LFS_FEATURE_ACTIVE
    m_eMyLfsState = LFSCLIENT_PHASE_INIT;
    ERetVal eRet = eCoreLfsClientInit( &g_tLfsClient, (TLfsClientJobDataType*) &g_tMyJobData );
    if( R_OKAY != eRet )
    {
        // err handling...
        vPrintErr(ERR_DFLT, "LFC client init failed: %d", eRet);
        m_eMyLfsState = LFSCLIENT_PHASE_ERR;
    }
    //...
#endif // CORE_LFS_FEATURE_ACTIVE
    //...
}

~~~

After initialization call eCoreLfsClientCycle each cycle in vAppRun to handle requests:
~~~
TVoid vAppRun( TCoreInp *ptCoreInp, TCoreOut *ptCoreOut )
{
    //...
#ifdef CORE_LFS_FEATURE_ACTIVE
    TLfsClientJobDataType* ptFileJob;

    if( R_OKAY == eCoreLfsClientCycle( &g_tLfsClient ) ) // need to call eCoreLfsClientCycle each cycle
    {
        //app specific state machine to trigger LFS requests and wait for responses
        switch( m_eMyLfsState )
        {
            case LFSCLIENT_PHASE_INIT: // prepare stuff if necessary, just move to START_READ here
                m_eMyLfsState = LFSCLIENT_PHASE_START_READ;
                break;
            case LFSCLIENT_PHASE_START_READ:
                if( TRUE == boCoreLfsClientReady( &g_tLfsClient ) )
                { // client ready, start read
                    if( R_OKAY == eCoreLfsClientStartRead( &g_tLfsClient, (TChar*)g_cachBootCounterFilePath, sizeof(m_u32BootCounter), 0 ) )
                    {
                        // Go to next state
                        m_eMyLfsState = LFSCLIENT_PHASE_WAIT_FOR_READ;
                    }
                    else
                    {
                    // just stay in state and try again, maybe add timeout or better error handling
                    }
                }
                else
                {
                    // just stay in state and try again, maybe add timeout or better error handling
                }
                break;
            case LFSCLIENT_PHASE_WAIT_FOR_READ:
                ptFileJob = ptCoreLfsClientGetJobResult( &g_tLfsClient );
                // Check if job is complete
                if( NULL != ptFileJob )
                {
                    // Check if reading file was successful
                    if(   ( sizeof(m_u32BootCounter) == ptFileJob->tJobResult.u32DataLength )
                       && ( LFS_FC_RESULT_SUCCESS == ptFileJob->tJobResult.eResultCode ) )
                    {
                        // Copy boot counter to variable
                        memcpy( (void*)&m_u32BootCounter, (const void *)ptFileJob->au8JobBuffer, sizeof( m_u32BootCounter ) );
                        // just print current counter value
                        vPrint("BootCounter: %d", m_u32BootCounter );
                        // Increment boot counter
                        m_u32BootCounter++;
                    }
                    else
                    {
                        // Reading file failed, start counting again -> restart counter
                        m_u32BootCounter = 1;
                    }
                    // go to next state
                    m_eMyLfsState = LFSCLIENT_PHASE_START_WRITE;
                    // clear file job data -> should be available for other job now
                    (TVoid)eCoreLfsClientClearJobData( &g_tLfsClient );
                }
                else
                {
                    // keep state, check again in next cycle
                }
                break;
            case LFSCLIENT_PHASE_START_WRITE:
                if( R_OKAY == eCoreLfsClientStartWrite( &g_tLfsClient, (TChar*)g_cachBootCounterFilePath, (TUint8*)&m_u32BootCounter, sizeof(m_u32BootCounter), 0 ) )
                {
                    // write request sent -> go to next state
                    m_eMyLfsState = LFSCLIENT_PHASE_WAIT_FOR_WRITE;
                }
                else
                {
                    // just stay in state and try again, maybe add timeout or better error handling
                }
                break;
            case LFSCLIENT_PHASE_WAIT_FOR_WRITE:
                ptFileJob = ptCoreLfsClientGetJobResult( &g_tLfsClient );
                // Check if job is complete
                if( NULL != ptFileJob )
                {
                    // Check if writing to file was successful
                    if(   ( LFS_FC_RESULT_SUCCESS == ptFileJob->tJobResult.eResultCode )
                       && ( sizeof( m_u32BootCounter ) == ptFileJob->tJobResult.u32DataLength ) )
                    {
                        // Writing to file was successful -> go to idle, nothing else to do
                        m_eMyLfsState = LFSCLIENT_PHASE_IDLE;
                    }
                    else
                    {
                        // write failed -> try again
                        m_eMyLfsState = LFSCLIENT_PHASE_START_WRITE;
                    }
                    // Clear file job data -> should be available for other job now
                    (TVoid) eCoreLfsClientClearJobData( &g_tLfsClient );
                }
                else
                {
                    // keep state, check again in next cycle
                }
                break;
            case LFSCLIENT_PHASE_IDLE:
                // free to do other stuff
                break;
            case LFSCLIENT_PHASE_ERR:
                // some err handling, e.g. set err bit
                break;
            default: // should never happen
                m_eMyLfsState = LFSCLIENT_PHASE_ERR;
                break;
        }
    }
    else
    {
        // some error handling, e.g. set err bit
    }

#endif // CORE_LFS_FEATURE_ACTIVE
     //...
}
~~~

Make sure to wait in Shutdown until your requests have been finished:
~~~
ERetVal eAppShutDown( TCoreInp *ptCoreInp, TCoreOut *ptCoreOut )
{
    //....
#ifdef CORE_LFS_FEATURE_ACTIVE
    if( R_OKAY == eCoreLfsClientCycle( &g_tLfsClient ) )
    {
        if( LFS_FC_STATE_JOB_IN_PROCESS == g_tLfsClient.eState )
        {
            return R_BUSY; // wait for active LFS request to finish, at least if write process was started
        }
        else
        {
            // ...
        }
    }
#endif // CORE_LFS_FEATURE_ACTIVE
}
~~~
*/
//**************************************************************************************************
#ifndef __ITF_CORE_LFS_CLIENT__
#define __ITF_CORE_LFS_CLIENT__

// INCLUDES =======================================================================================

#include <ItfCoreTask.h>

#ifdef COMPILER_SWITCH_LFS_FEATURE

// GLOBAL DEFINES =================================================================================

#define LFS_MAX_FILE_NAME_LEN 256U  //!< maximum length of file names/path supported by underlying system(including 0)
                                    //!< For current implementation FS_MAX_FILE_NAME_LEN must be <= "LFS_NAME_MAX" defined in "lfs.h"

#define LFS_DIRECTORY_SEPERATOR_CHAR    '/' //!< directory separator
#define LFS_CURRENT_DIRECTORY_CHAR      '.' //!< character signifying current directory - internal usage
#define LFS_PARTITION_SEPERATOR_CHAR    ':' //!< char after partition/driver letter

// GLOBAL TYPE DEFINITON ==========================================================================

//! Enum to identify different job types supported by LFS file client
typedef enum
{

    LFS_FC_JOB_FILE_READ = 0,       //!< Read from file

    LFS_FC_JOB_FILE_WRITE,          //!< Write to file

    LFS_FC_JOB_FILE_DELETE,         //!< Delete file/directory

    LFS_FC_JOB_FILE_GET_SIZE,       //!< Get size of a file [bytes]

    LFS_FC_JOB_FS_GET_INFO,         //!< Get file system info( total file system size, occupied memory )

    LFS_FC_JOB_GET_FS_STATE,        //!< Get LFS server state - for init purposes

    LFS_FC_JOB_FORMAT_PARTITION,    //!< Format partition(determined based on given path)

    LFS_FC_JOB_FS_MKDIR,            //!< Create directory(determined based on given path)

    LFS_FC_MAX_JOB_TYPES            //!< Number of supported job types

} ELfsClientJobType;

//! Enum to define possible result codes of a file access job
typedef enum
{
    LFS_FC_RESULT_FILE_SERVER_NOT_READY = 0,  //!< LFS server is not ready(0=unmodified result code)

    LFS_FC_RESULT_INVALID_FILE_PATH,          //!< Invalid/unexpected file path

    LFS_FC_RESULT_INVALID_DRIVE,              //!< Invalid/unknown partition letter

    LFS_FC_RESULT_PARTITION_NOT_READY,        //!< Partition is not ready

    LFS_FC_RESULT_GET_SIZE_FAILED,            //!< Getting file size failed( file does not exist? )

    LFS_FC_RESULT_FILE_EMPTY,                 //!< File can be opened but is empty

    LFS_FC_RESULT_INCOMPLETE_WRITE,           //!< Not all bytes are written to file system

    LFS_FC_RESULT_READ_FAILED,                //!< No bytes read from file

    LFS_FC_RESULT_REMOVE_FAILED,              //!< Removing file

    LFS_FC_RESULT_FORMAT_FAILED,              //!< Formatting partition failed

    LFS_FC_RESULT_MKDIR_FAILED,               //!< Creating directory failed

    LFS_FC_RESULT_SUCCESS                     //!< File access was successful, see further result parameters for details!

} ELfsClientResult;

//! Enum to identify different states of an LIITLE FS file client
typedef enum
{
    LFS_FC_STATE_WAIT_4_INIT = 0,         //!< Initial state - wait for call of init-function

    LFS_FC_STATE_GET_FS_TASK,             //!< State to get/check LFS server task handle

    LFS_FC_STATE_CREATE_MSG,              //!< State to create message for communication with LFS server

    LFS_FC_STATE_REQ_FS_STATE,            //!< State to request file server state

    LFS_FC_STATE_WAIT_4_FS,               //!< State to await reply from file server

    LFS_FC_STATE_READY,                   //!< File client is ready to start LFS requests

    LFS_FC_STATE_JOB_IN_PROCESS,          //!< File job is currently in process

    LFS_FC_STATE_JOB_COMPLETE,            //!< File job is complete - check file job data to evaluate results

    LFS_FC_STATE_ERROR,                   //!< ERROR state

    LFS_FC_STATE_IDLE                     //!< IDLE state

} ELfsClientState;

//! Data type for LFS job parameters
typedef struct
{
    TChar achFilePath[LFS_MAX_FILE_NAME_LEN]; //!< file name/path - must be a null-terminated string

    ELfsClientJobType eJobType;               //!< job type

    TUint32 u32DataLength;                    //!< Number of bytes that should be read/written

    TUint32 u32DataOffset;                    //!< File position where read/write job should be started

} TLfsClientParams;

//! Data type for LFS job result values
typedef struct
{
    TUint32 u32DataLength;        //!< Number of bytes read from/written to file

    TUint32 u32FileSize;          //!< Total size of file [bytes].
                                  //!< In case of a file write job, this value is ascertained after writing to file!

    ELfsClientResult eResultCode; //!< Entry for result code - see enum definition for details!

} TLfsClientResult;

//! @brief Data type for all variables needed for LFS request.
//! Only a template, use CORE_LFS_JOB_DATA_STRUCT to create actual type/variable!
typedef struct
{
    TLfsClientParams tJobParams;                        //!< job parameters

    TLfsClientResult tJobResult;                        //!< job results

    TUint32 u32TypeSize;                                //!< size of buffer

    TUint8 au8JobBuffer[] __attribute__((aligned(8)));  //!< data buffer

} TLfsClientJobDataType;

//! helper to create data structure for LfsJob with user-defined buffer size and declare global var with given name
#define CORE_LFS_JOB_DATA_STRUCT(varName,bufferSize) \
typedef struct \
{\
    TLfsClientParams tJobParams; \
    TLfsClientResult tJobResult; \
    TUint32 u32TypeSize;          \
    TUint8 au8JobBuffer[bufferSize] __attribute__((aligned(8))); \
} TLfsClientJobDataType##varName; \
TLfsClientJobDataType##varName varName __attribute__((aligned(8)))= { .u32TypeSize = sizeof(TLfsClientJobDataType##varName) };

//! LFS client public struct
typedef struct
{
    TLfsClientJobDataType* ptJobData;   //!< Pointer to app specific JobData
    TMessageHandle tMsgHandle;          //!< MATCH IPC message handle - do NOT MODIFY manually!
    ELfsClientState eState;             //!< LFS client state   - do NOT MODIFY manually!
} TLfsClient;

// GLOBAL CONSTANT DECLARATIONS ===================================================================

// GLOBAL VARIABLES DECLARATIONS ==================================================================

// GLOBAL PROTOTYPES DECLARATIONS =================================================================

//--------------------------------------------------------------------------------------------------
//! @brief      Function cyclic execution of LFS client
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - stamp invalid
//! @retval     R_INCONSISTENT  - internal object not initialized
//--------------------------------------------------------------------------------------------------
ERetVal eCoreLfsClientCycle( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to initialize LFS client instance
//! @param      pctLfsClient     - pointer to LFS client interface structure
//! @param      pctJobDataType   - pointer to job data, create job data with app defined buffer size using CORE_LFS_JOB_DATA_STRUCT
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL or ptJobDataType == NULL
//! @retval     R_MEMORY        - out of memory, see \ref pvCoreGetMemory
//--------------------------------------------------------------------------------------------------
ERetVal eCoreLfsClientInit( TLfsClient* const pctLfsClient, TLfsClientJobDataType* const pctJobDataType );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to get file client job data to [manually] prepare a file access job
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @return     Pointer to job data if LFS client is ready for new job, NULL if not
//--------------------------------------------------------------------------------------------------
TLfsClientJobDataType* ptCoreLfsClientGetData4Job( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to check if LFS client is ready for new request/job
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @return     TRUE if LFS client is ready for new job, FALSE if not
//--------------------------------------------------------------------------------------------------
TBoolean boCoreLfsClientReady( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to start file job with explicitly filled job data
//! @pre        Before this function is called, job data returned by function \ref ptCoreLfsClientGetData4Job must be filled!
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @retval     R_OKAY          - jo started
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - stamp invalid
//! @retval     R_INCONSISTENT  - internal object not initialized
//! @retval     R_PARAMETER     - unknown job type
//! @retval     R_COMMUNICA     - failed sending IPC message
//--------------------------------------------------------------------------------------------------
ERetVal eCoreLfsClientStartJob( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to get result data of a file job from given LFS client
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @return     Pointer to job data if file job is complete, NULL if not
//--------------------------------------------------------------------------------------------------
TLfsClientJobDataType* ptCoreLfsClientGetJobResult( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to finish LFS client job, make it available to new one
//! @note       does not change job param/result data
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - stamp invalid
//! @retval     R_INCONSISTENT  - internal object not initialized
//! @retval     R_NOACT         - job in process or invalid state -> no changes to job
//--------------------------------------------------------------------------------------------------
ERetVal eCoreLfsClientFinishJob( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to clear LFS client job data
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - stamp invalid
//! @retval     R_INCONSISTENT  - internal object not initialized
//! @retval     R_NOACT         - job in process or invalid state -> no changes to job
//--------------------------------------------------------------------------------------------------
ERetVal eCoreLfsClientClearJobData( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to request the state of the given LFS client
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @return     State of LFS FILE CLIENT instance - see enum definition for details!
//--------------------------------------------------------------------------------------------------
ELfsClientState eCoreLfsClientGetState( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Function to RESET the local LFS FILE CLIENT instance
//! @note       Call this function before initialization of LFS client if its data is located in uninitialized memory!
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - stamp invalid
//! @retval     R_INCONSISTENT  - internal object not initialized
//--------------------------------------------------------------------------------------------------
ERetVal eCoreLfsClientReset( TLfsClient* const pctLfsClient );

//--------------------------------------------------------------------------------------------------
//! @brief      Start Writing file
//! @note       Results will be placed in pctLfsClient->ptJobData->tJobResult after completion
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @param      pchPath     - file path
//! @param      pu8Data     - src data buffer(NULL takes data from job buffer)
//! @param      u32Len      - file length(max)
//! @param      u32Offset   - offset in file
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - pctLfsClient stamp invalid
//! @retval     R_INCONSISTENT  - pctLfsClient internal object not initialized
//! @retval     R_OVERFLOW      - given u32Len exceeds configured job buffer size
//! @retval     R_COMMUNICA     - failed server request
//! @retval     R_BUSY          - client/server busy
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreLfsClientStartWrite( TLfsClient* const pctLfsClient, TChar* pchPath, TUint8* pu8Data, TUint32 u32Len, TUint32 u32Offset );

//--------------------------------------------------------------------------------------------------
//! @brief      Start Reading file
//! @note       Results will be placed in pctLfsClient->ptJobData->tJobResult after completion
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @param      pchPath     - file path
//! @param      u32Len      - file length(max)
//! @param      u32Offset   - offset in file
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - pctLfsClient stamp invalid
//! @retval     R_INCONSISTENT  - pctLfsClient internal object not initialized
//! @retval     R_OVERFLOW      - given u32Len exceeds configured job buffer size
//! @retval     R_COMMUNICA     - failed server request
//! @retval     R_BUSY          - client/server busy
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreLfsClientStartRead( TLfsClient* const pctLfsClient, TChar* pchPath, TUint32 u32Len, TUint32 u32Offset );

//--------------------------------------------------------------------------------------------------
//! @brief      Start getting file size
//! @note       Results will be placed in pctLfsClient->ptJobData->tJobResult after completion
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @param      pchPath     - file path
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - pctLfsClient stamp invalid
//! @retval     R_INCONSISTENT  - pctLfsClient internal object not initialized
//! @retval     R_COMMUNICA     - failed server request
//! @retval     R_BUSY          - client/server busy
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreLfsClientGetFileSize( TLfsClient* const pctLfsClient, TChar* pchPath );

//--------------------------------------------------------------------------------------------------
//! @brief      Create directory
//! @note       Results will be placed in pctLfsClient->ptJobData->tJobResult after completion
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @param      pchPath     - file path
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - pctLfsClient stamp invalid
//! @retval     R_INCONSISTENT  - pctLfsClient internal object not initialized
//! @retval     R_COMMUNICA     - failed server request
//! @retval     R_BUSY          - client/server busy
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreLfsClientCreateDirectory( TLfsClient* const pctLfsClient, TChar* pchPath );

//--------------------------------------------------------------------------------------------------
//! @brief      Start deleting file
//! @note       Results will be placed in pctLfsClient->ptJobData->tJobResult after completion
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @param      pchPath     - file path
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - pctLfsClient stamp invalid
//! @retval     R_INCONSISTENT  - pctLfsClient internal object not initialized
//! @retval     R_COMMUNICA     - failed server request
//! @retval     R_BUSY          - client/server busy
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreLfsClientFileDelete( TLfsClient* const pctLfsClient, TChar* pchPath );

//--------------------------------------------------------------------------------------------------
//! @brief      Start formating  partition
//! @note       Results will be placed in pctLfsClient->ptJobData->tJobResult after completion
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @param      pchPath     - file path for partition(or file on that partition)
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - pctLfsClient stamp invalid
//! @retval     R_INCONSISTENT  - pctLfsClient internal object not initialized
//! @retval     R_COMMUNICA     - failed server request
//! @retval     R_BUSY          - client/server busy
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreLfsClientFormatPartition( TLfsClient* const pctLfsClient, TChar* pchPath );

//--------------------------------------------------------------------------------------------------
//! @brief      Start getting partition information
//! @note       Results will be placed in pctLfsClient->ptJobData->tJobResult after completion
//! @note       - TLfsClientResult.u32DataLength: approximate useage[bytes], multiple of block sizes(4KiB), including overhead
//! @note       - TLfsClientResult.u32FileSize: total size/capacity[bytes]
//! @param      pctLfsClient - pointer to LFS client interface structure
//! @param      pchPath     - file path for partition(or file on that partition)
//! @retval     R_OKAY          - ok
//! @retval     R_NULL_POINTER  - pctLfsClient == NULL
//! @retval     R_ADDRESS       - pctLfsClient stamp invalid
//! @retval     R_INCONSISTENT  - pctLfsClient internal object not initialized
//! @retval     R_COMMUNICA     - failed server request
//! @retval     R_BUSY          - client/server busy
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreLfsClientGetPartitionInfo( TLfsClient* const pctLfsClient, TChar* pchPath );

//--------------------------------------------------------------------------------------------------
//! @brief      Helper function to retrieve buffer size from JobData generated via CORE_LFS_JOB_DATA_STRUCT
//! @param      pctLfsJobData     - pointer to job data
//! @return     job buffer size
//--------------------------------------------------------------------------------------------------
extern TUint32 u32CoreLfsJobBufferSize( TLfsClientJobDataType* const pctLfsJobData );

//--------------------------------------------------------------------------------------------------
//! @brief      Get number of requests in LFS server queue/mailbox
//! @return     Number of unprocessed messages/requests, U32_ERROR in case of error, U32_UNDEF if server did not run
//--------------------------------------------------------------------------------------------------
extern TUint32 u32CoreLfsGetQueueSize( TVoid );

//--------------------------------------------------------------------------------------------------
//! @brief      Start LfsTask, must be called in init task(hook)
//! @retval     R_OKAY          - task started and activated
//! @retval     R_UNKNOWN       - failed starting task
//! @retval     R_SUPPORT       - functionality not supported
//! @retval     R_INCONSISTENT  - started on wrong/unsupported core
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreLfsStartServer( TVoid );

#endif // COMPILER_SWITCH_LFS_FEATURE

#endif // __ITF_CORE_LFS_CLIENT__
