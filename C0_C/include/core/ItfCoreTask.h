//**************************************************************************************************
/*!
@file       ItfCoreTask.h
@brief      Task communication/event functions
@date       25.08.2022
@example    IPC
  \code{.c}
//--------------------------------------------------------------------------------------------------
// Sender-App: an application, that runs on a lockstep or non-lockstep core
//--------------------------------------------------------------------------------------------------
TVoid vAppRun( TCoreInp *ptCoreInp, TCoreOut *ptCoreOut )
{
    static TBoolean s_boSendMessage = TRUE;
    static TUint16 s_u16MyData = 0xD00D;
    static TMessageHandle s_tMyMsgHandle;
    TUint64 u64MyMetadata = 0x00DEADDA7A00BA55;
    TUint16 *pu16Response;
    TUint32 u32ResponseLen;
    TUint64 u64ResponseMetaData;

    ERetVal eResult;

    // ...

    // send message to application "Alpha"
    if( TRUE == s_boSendMessage)
    {
        eResult = eCoreMsgCreate( &s_tMyMsgHandle, &s_u16MyData, sizeof(s_u16MyData), 0ULL);
        if( R_OKAY == eResult )
        {
            // Please note, that the upper byte of metadata is occupied by the API and will be overridden.
            (void)eCoreMsgSetMetaData(s_tMyMsgHandle, u64MyMetadata );

            // Send the message to application "Alpha". The third parameter sets this message to an awaitable state,
            // which means, that the receiver of the message (i.e. application "Alpha") won't dispose it.
            eResult = eCoreMsgSend( s_tMyMsgHandle, tCoreTaskHandleFromName("Alpha"), TRUE );
            if( R_OKAY == eResult )
            {
                s_boSendMessage = FALSE;
            }
            else
            {
                // handle error ...
            }
        }
    }
    // wait for response from application "Alpha"
    else
    {
        // try to get the response without blocking
        eResult = eCoreMsgGetResponse(s_tMyMsgHandle, FALSE);
        if( R_OKAY == eResult )
        {
            // Application "Alpha" may have manipulated message data and metadata.
            pu16Response = (TUint16*)pvCoreMsgGetData(s_tMyMsgHandle, &u32ResponseLen, &tResult);
            if( R_OKAY == eResult )
            {
                // handle response data ...
                vPrint("response: data %u\r\n", *pu16Response);
            }

            eResult = eCoreMsgGetMetadata(s_tMyMsgHandle, &u64ResponseMetaData);
            if( R_OKAY == eResult )
            {
                // handle response metadata ...
            }

            eResult = eCoreMsgRelease(s_tMyMsgHandle);
            if( R_OKAY == eResult )
            {
                s_boSendMessage = TRUE;
            }
        }
    }
}

//--------------------------------------------------------------------------------------------------
// Receiver-App: application that needs to run on a lockstep core
//--------------------------------------------------------------------------------------------------

// Register the message callback handler in e.g. vAppSafetyInit
TVoid vAppSafetyInit( TVoid )
{
    ERetVal eResult;

    // The second parameter instructs the API to automatically release message after vAppMessage is invoked.
    eResult = eCoreMsgRegisterRcvCallback( vAppMessage, TRUE );
    if(R_OKAY != eResult)
    {
        // handle error ...
    }
}

// On reception of a message, this handler is called
TVoid vAppMessage( TMessageHandle tMsgHandle )
{
    ERetVal eResult;
    TUint16 *pu16Data;
    TUint32 u32Length;
    TTaskHandle tTaskHandle;
    TUint64 u64MetaData;

    // extract message data
    pu16Data = (TUint16*)pvCoreMsgGetData( tMsgHandle, &u32Length, &eResult );
    if( R_OKAY == eResult && u32Length == sizeof(TUint16) && NULL != pu16Data )
    {
        // process message data ...

        // get the message origin
        eResult = eCoreMsgGetSender( tMsgHandle, &tTaskHandle );
        if(R_OKAY == eResult)
        {
            // process tTaskHandle ...

            (TVoid)eCoreMsgGetMetadata( tMsgHandle, &u64MetaData );

            // process metadata ...

            // manipulate the message data
            *pu16Data = 0xC001;
        }
    }
}

\endcode
*/
//**************************************************************************************************

#ifndef ITFCORETASK_H_FILE
#define ITFCORETASK_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/


#include <ItfTypes.h>
#include <ItfCoreApp.h>

#ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX

//! error bits for init tasks - system errors
typedef enum
{
    DM_INIT_APP_START_TASK0     = 0x1,      //!< reserved
    DM_INIT_APP_START_TASK1     = 0x2,      //!< reserved
    DM_INIT_APP_START_TASK2     = 0x4,      //!< reserved
    DM_INIT_APP_START_TASK3     = 0x8,      //!< reserved
    DM_INIT_TASKLIST_INVALID    = 0x10,     //!< task configuration list missing/corrupted - cannot start app tasks
    DM_INIT_TASKLIST_OVERFLOW   = 0x20,     //!< tried starting to many app task [on a core]
    DM_INIT_DRV_TIMEBASE        = 0x40,     //!< failure initializing pxros tick timebase(IoDrvOsTimebaseInit)
    DM_INIT_DRV_DRVTASKS        = 0x80,     //!< failure initializing io driver task(IoDrvTasksInit)
    DM_INIT_DRV_LINTASK         = 0x100,    //!< failure initializing lin driver task(IoLinTasksInit)
    DM_INIT_DRV_CANTASK         = 0x200,    //!< failure initializing can driver task(IoCanTasksInit)
    DM_INIT_DRV_COMPLETE        = 0x400,    //!< failure completing io driver task initialization( IoDrvTasksInitComplete)
    DM_INIT_APP_HOOKERR         = 0x800,    //!< InitTask hook function error
    DM_INIT_SYS_NVMTASK         = 0x1000,   //!< failed starting match nvmem task
    DM_INIT_SYS_IOTASK          = 0x2000,   //!< failed starting match io task
    DM_INIT_SYS_SYSTASK         = 0x4000,   //!< failed starting match system task
    DM_INIT_SYS_CANTASK         = 0x8000,   //!< failed starting match can task
    DM_INIT_SYS_LFSTASK         = 0x10000   //!< failed starting match lfs task
} EInitTaskError;


//! access settings for message data area
typedef enum
{
    MSG_NO_ACCESS       = 0x0, //!< not access to data area
    MSG_ACC_READ        = 0x1, //!< readonly access to data area
    MSG_ACC_WRITE       = 0x2, //!< writeonly access to data area
    MSG_ACC_READ_WRITE  = 0x3  //!< read/write access to data area
} EMsgDataAreaAccess;


#define IPC_TASK_INVALID_HANDLE     0xFFFF  //<! invalid task handle
typedef TUint16 TTaskHandle;

typedef TUint32 TMessageHandle;

//--------------------------------------------------------------------------------------------------
//! @brief      Prototype for function used to handle incoming messages
//! @param[in]  tMessageHandle           - message handle
//--------------------------------------------------------------------------------------------------
typedef TVoid (*TFpvMessageHandler)( TMessageHandle tMessageHandle );


//--------------------------------------------------------------------------------------------------
//! @brief      Prototype for function used to handle configured incoming events
//! @param[in]  u32Events - events that triggered handle
//--------------------------------------------------------------------------------------------------
typedef TVoid (*TFpvEventHandler)( TUint32 u32Events );


// event handler config
typedef struct
{
    TFpvEventHandler pfvAppEvent;    //!< app event function
    TUint32 u32UserEventMask;       //!< mask containing event bits to be handled by fpvAppEvent
} TAppEventCfg;


#ifdef COMPILER_SWITCH_TAR_HW
//--------------------------------------------------------------------------------------------------
//! @brief      Get init task error register for given core, see \ref EInitTaskError
//! @param[in]  u8CoreIdx   - core number(0-5)
//! @return     init task error register, U32_MAX if invalid u8CoreIdx or data
//--------------------------------------------------------------------------------------------------
extern TUint32 u32CoreInitTaskGetError( TUint8 u8CoreIdx );
#endif

//--------------------------------------------------------------------------------------------------
//! @brief      Get task handle by task name
//! @details    see generated App_Cfg.c of the target application task autocode or
//!             in task configuration lists(src/system/AUTO_TASKS/AppTaskCfg.c)
//! @param[in]  achTaskName           - task name
//! @retval     IPC_TASK_INVALID_HANDLE - invalid handle/task not found
//! @retval      others - valid task handle
//--------------------------------------------------------------------------------------------------
extern TTaskHandle tCoreTaskHandleFromName( const TChar* const achTaskName );

// EVENT functions


//--------------------------------------------------------------------------------------------------
//! @brief      Register callback function for given events(persists softreset)
//! @details    calling the function again will overwrite settings
//! @param[in]  u16EventMask    - event bits to be handled by callback(bitmask)
//! @param[in]  fpvAppEvent     - callback function to handle events, NULL = deactivate event handler, reset mask
//! @retval     R_OKAY          - ok, if fpvAppEvent==NULL -> handler deactivated ELSE handler activated
//! @retval     R_EMPTY         - u16EventMask == 0(no event bits set) && fpvAppEvent != NULL
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreTaskRegisterEvents( TUint16 u16EventMask, TFpvEventHandler pfvAppEvent );

//--------------------------------------------------------------------------------------------------
//! @brief      Clear given events for current task
//! @param[in]  u16EventMask    - bit mask for events to be cleared
//! @retval     R_OKAY          - events reset
//! @retval     R_INCONSISTENT  - at least one of the events has not been reset
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreTaskResetEvent( TUint16 u16EventMask );

//--------------------------------------------------------------------------------------------------
//! @brief      Get all active events for current task
//! @return     active event bit mask
//--------------------------------------------------------------------------------------------------
extern TUint32 u32CoreTaskGetActiveEvents( TVoid );

//--------------------------------------------------------------------------------------------------
//! @brief      Set event[s] for given task
//! @param[in]  tHandle         - task handle(use tCoreTaskHandleFromName() to get handle by task name)
//! @param[in]  u16EventMask    - event bit mask
//! @retval     R_OKAY          - events set
//! @retval     R_ADDRESS       - invalid task
//! @retval     R_ACCESSLEVEL   - task does not have right to set events[of other task]
//! @retval     R_UNKNOWN       - system problem
//! @retval     R_BUSY          - currently out of resources
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreTaskSetEvents( TTaskHandle tTaskHandle, TUint16 u16EventMask );

//--------------------------------------------------------------------------------------------------
//! @brief      Return pointer to app event config
//! @retval     NULL    -   no config -> error
//! @retval     !NULL   -   pointer to app event config
//--------------------------------------------------------------------------------------------------
extern const TAppEventCfg* cptCoreTaskGetAppEventCfg( TVoid );

//--------------------------------------------------------------------------------------------------
//! @brief      Return number of all created application tasks
//! @return     #AppTasks created
//--------------------------------------------------------------------------------------------------
extern TUint8 u8TaskUtilGetAppTasksCreatedCount( TVoid );


// MESSAGE functions


//--------------------------------------------------------------------------------------------------
//! @brief      Register application message handler
//! @param[in]  fpvAppMessage - function to be called for incoming app messages, NULL: remove existing handler
//! @param[in]  boAutoRelease - if true, messages are automatically released after the @p fpvAppMessage handler is called
//! @retval     R_OKAY - handler set
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgRegisterRcvCallback( TFpvMessageHandler pfvAppMessage, TBoolean boAutoRelease  );


//--------------------------------------------------------------------------------------------------
//! @brief      Create a new message
//!
//! Create a new message with the given parameters and automatically align the message buffer.
//! From the 8 bytes meta data, only the lower 7 bytes are writable by user application.
//! The upper byte is used internally for storing the amount of padded bytes and message type.
//!
//! @param[in]  ptMessageHandle - pointer to message handle
//! @param[in]  pvDataArea      - pointer to data area
//! @param[in]  u32DataSize     - size of data area in bytes
//! @param[in]  u64MetaData     - metadata(only 56 bits are usable, the upper 8 bits will be overridden with sys data)
//! @retval     R_OKAY          - on success
//! @retval     R_PARAMETER     - if provided buffer and buffer length are in conflict(e.g. @p pvDataArea != NULL but @p u32DataSize == 0 )
//! @retval     R_UNKNOWN       - if the underlying OS layer encountered an error
//! @retval     R_ADDRESS       - if the provided message buffer does not fit in the message
//! @retval     R_NULL_POINTER  - if ptMsgHandle==NULL
//! @retval     R_RD_WR         - if memory area given by pvBuffer/u32Length is invalid or inaccessible for task(MPU)
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgCreate( TMessageHandle *ptMessageHandle, TVoid *pvDataArea, TUint32 u32DataSize, TUint64 u64MetaData );

//--------------------------------------------------------------------------------------------------
//! @brief      Set access to msg data [for receiver]
//! @param[in]  tMessageHandle  - message handle
//! @param[in]  eAccess         - data area access rights(DFLT: read/write)
//! @retval     R_OKAY          - message returned
//! @retval     R_CONFIG        - error
//! @retval     R_RD_WR         - app has no rights to set given access
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgSetAccess( TMessageHandle tMessageHandle, EMsgDataAreaAccess eAccess );

//--------------------------------------------------------------------------------------------------
//! @brief      Get access rights to message data area
//! @param[in]  tMessageHandle - handle of the message
//! @retval     MSG_NO_ACCESS       - no access or invalid message handle
//! @retval     MSG_ACC_READ        - readonly access
//! @retval     MSG_ACC_WRITE -     - writeonly access
//! @retval     MSG_ACC_READ_WRITE  - read+write access
//! @created    22.11.2024      HYDAC/THU
//--------------------------------------------------------------------------------------------------
extern EMsgDataAreaAccess eCoreMsgGetDataAccess( TMessageHandle tMessageHandle );

//--------------------------------------------------------------------------------------------------
//! @brief Send a message to the destination task.
//!
//! Send the message to the given task. Additionally, one can flag this message
//! as awaitable. In this case, the calling task must wait for a response from the destination task,
//! because the destination task wouldn't dispose the message after reception.
//! If the calling task does not want to wait for a response, the destination task is responsible
//! for the deletion of the message. In this case this message has a fire-and-forget resp. unidirectional
//! character.
//! If a message was created with no payload (i.e. zero-size message), then this message is not awaitable
//! by default. Nevertheless, often you will use such a message to exchange metadata as an alternative
//! to events. Setting @p boIsAwaitable to true will make this zero-size message awaitable.
//! If a message was created with payload, then this message is awaitable by default. One cannot clear the
//! awaitable flag in this case.
//! Thus, @p boAwaitResponse does only have an impact on zero-size messages!
//!
//! @param[in]  tMessageHandle  - handle of the message
//! @param[in]  tTaskHandle     - handle of the destination task
//! @param[in]  boIsAwaitable   - mark this message as awaitable
//! @retval     R_OKAY on success
//! @retval     R_PARAMETER on invalid message handle
//! @retval     R_COMMUNICA on any other error
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgSend( TMessageHandle tMessageHandle, TTaskHandle tTaskHandle, TBoolean boAwaitResponse );

//--------------------------------------------------------------------------------------------------
//! @brief      Get the originator of the message
//! @param[in]  tMessageHandle  - message handle
//! @param[in]  ptTaskHandle    - pointer to task handle
//! @retval     R_OKAY          - on success
//! @retval     R_PARAMETER     - if message handle is invalid
//! @retval     R_NULL_POINTER  - if ptTaskHandle == 0
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgGetSender( TMessageHandle tMessageHandle, TTaskHandle *ptTaskHandle );


//--------------------------------------------------------------------------------------------------
//! @brief Release a message
//!
//! This function releases a message. Depending on the task context, this operation does
//! act differently.
//! If the current task is the receiver of a message, the message is "send back" to the
//! original sender task(creator) of the message. Creator task could reuse the message.
//! On the other hand, if the original(creator) task calls this function,
//! then the message is deleted/not usable anymore.
//!
//! @param[in]  tMessageHandle - handle of the message
//! @retval     R_OKAY on success
//! @retval     R_PARAMETER on invalid message handle
//! @retval     R_COMMUNICA on any other error
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgRelease( TMessageHandle tMsgHandle );

//--------------------------------------------------------------------------------------------------
//! @brief Extract the metadata of the message
//!
//! A message does include 64 bits of metadata, from which only the lower 56 bits are
//! usable by the caller. This function does return the 56 bits of metadata.
//!
//! @param[in]  tMessageHandle  - handle of the message
//! @param[out] pu64MetaData    - pointer to metadata with the upper byte cleared
//! @retval     R_OKAY          - ok
//! @retval     R_PARAMETER     - if tMessageHandle is invalid
//! @retval     R_NULL_POINTER  - if pu64MetaData == NULL
//! @retval     R_UNKNOWN       - other
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgGetMetadata(TMessageHandle tMessageHandle, TUint64 *pu64MetaData);

//--------------------------------------------------------------------------------------------------
//! @brief Override the meta data of the message
//!
//! A message does include 64 bits of metadata, from which only the lower 56 bits are
//! usable by the caller. This function does override these 56 bits of metadata.
//!
//! @param[in]  tMessageHandle  - handle of the message
//! @param[in]  u64MetaData     - metadata
//! @retval     R_OKAY on success
//! @retval     R_PARAMETER on invalid message handle
//! @retval     R_UNKNOWN on any other error
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgSetMetaData( TMessageHandle tMessageHandle, TUint64 u64MetaData );

//--------------------------------------------------------------------------------------------------
//! @brief Get the data area of the message.
//!
//! If the message does have a data area (i.e. non-zero size message), one can retrieve the pointer to it
//! with his function. Internally this function will automatically compensate for alignment offset and padding.
//! If it's a zero-size message, @ref pu32Size is 0 and returned pointer is NULL.
//! Calling this function does always return the whole data area of the message.
//! Only 4 message data areas can be open in a task at the same time due to available MPU protection entries
//!
//! @param[in]  tMessageHandle  - handle of the message
//! @param[out] pu32Size        - length of the message data in bytes (NULL safe)
//! @param[out] peResult        - result (NULL safe)
//!                             - R_OKAY            - ok
//!                             - R_PARAMETER       - invalid message handle
//!                             - R_EMPTY           - on empty message(no data area set)
//!                             - R_INCONSISTENT    - size has unexpected value(internal error)
//!                             - R_RD_WR           - no more MPU protection entries available(release other message first)
//!                             - R_UNKNOWN         - other error, e.g. task is not user of message
//! @return     Pointer to message data on success, else NULL
//--------------------------------------------------------------------------------------------------
extern TVoid* pvCoreMsgGetData( TMessageHandle tMessageHandle, TUint32 *pu32Size, ERetVal *peResult );

//--------------------------------------------------------------------------------------------------
//! @brief release access to data area(return MPU protection entry)
//!
//! @param[in]  tMessageHandle  - handle of the message
//! @retval     - R_OKAY        - ok
//! @retval     - R_PARAMETER   - invalid message handle
//! @retval     - R_INCONSISTENT- calling task not user of given message
//! @retval     - R_EMPTY       - invalid protection handle
//! @retval     - R_UNKNOWN     - other internal error
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgRelDataAccess( TMessageHandle tMessageHandle );


//--------------------------------------------------------------------------------------------------
//! @brief Wait for the response from the destination task
//!
//! If a message was sent to a destination task and this message was set to be awaitable
//! (see @ref eCoreMsgSend), then this function waits (blocking or non-blocking)
//! for the message to be released by the destination task (see @ref eCoreMsgRelease).
//!
//! @param[in]  tMessageHandle  - handle of the message
//! @param[in]  boDoBlock       - block the current task until the destination task closes the message
//! @retval     R_OKAY          success, message usable
//! @retval     R_PARAMETER     invalid message handle
//! @retval     R_DOUBLE        message not yet sent(with awaitable flag) or response already checked(function called before with R_OKAY)
//! @retval     R_SUPPORT       message is/was no release message
//! @retval     R_BUSY          message wasn't released yet
//! @retval     R_UNKNOWN       unspecified error
//--------------------------------------------------------------------------------------------------
extern ERetVal eCoreMsgGetResponse( TMessageHandle tMessageHandle, TBoolean boDoBlock );

//--------------------------------------------------------------------------------------------------
//! @brief Get cpu index/partition number of currently executing task
//! @warning    Simulation will currently always return 0, FALSE
//!
//! @param[out] pboIsLockStep  - set to TRUE if running on a lockstep-core, FALSE otherwise
//! @return     CPU index/partition number
//--------------------------------------------------------------------------------------------------
extern TUint8 u8CoreTaskGetPartitionNumber( TBoolean* pboIsLockStep );


#endif // COMPILER_SWITCH_PLATFORM_TTC2XXX

#endif /* ITFCORETASK_H_FILE */
