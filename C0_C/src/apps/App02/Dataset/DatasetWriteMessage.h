//**************************************************************************************************
//! @file DatasetWriteMessage.h
//! @brief Format of scalar Dataset write requests and replies over MATCH IPC.
//**************************************************************************************************

#ifndef DATASET_WRITE_MESSAGE_H
#define DATASET_WRITE_MESSAGE_H

/* MODULE ENUMS ==================================================================================== */

//! Lower 56 bits of the native IPC metadata. Requests carry DID, value and authenticated access level.
enum
{
    DATASET_WRITE_BYTE_MASK = 0xFF,
    DATASET_WRITE_VALUE_SHIFT = 16,
    DATASET_WRITE_ACCESS_SHIFT = 24,
    DATASET_WRITE_TAG_SHIFT = 32,
    DATASET_WRITE_REQUEST = 0x445354,  //!< Upper 24 user bits identify the request.
    DATASET_WRITE_REPLY = 0x445352    //!< Lower byte of a reply contains the UDS result.
};

#endif /* DATASET_WRITE_MESSAGE_H */
