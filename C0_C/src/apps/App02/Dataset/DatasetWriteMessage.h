//**************************************************************************************************
//! @file DatasetWriteMessage.h
//! @brief Versioned, bounded native MATCH IPC for typed Dataset writes.
//**************************************************************************************************

#ifndef DATASET_WRITE_MESSAGE_H
#define DATASET_WRITE_MESSAGE_H

//! Lower 56 bits: DID[15:0], length[23:16], authenticated access[31:24], tag[55:32].
//! Dedicated 256-byte read-only payload: Motorola UDS value, max 253 bytes
//! (256-byte configured UDS request minus SID and DID).
enum
{
    DATASET_WRITE_BYTE_MASK = 0xFF,
    DATASET_WRITE_LENGTH_SHIFT = 16,
    DATASET_WRITE_ACCESS_SHIFT = 24,
    DATASET_WRITE_TAG_SHIFT = 32,
    DATASET_WRITE_REQUEST = 0x445432, //!< V2, incompatible with scalar format.
    DATASET_WRITE_REPLY = 0x445232,
    DATASET_WRITE_PAYLOAD_BYTES = 256,
    DATASET_WRITE_MAX_VALUE_BYTES = 253
};

//! Native database shape limits, shared by both owners.
enum
{
    DATASET_WRITE_MAX_ELEMENTS = 255,
    DATASET_WRITE_ELEMENT_BYTES = 4
};

#endif /* DATASET_WRITE_MESSAGE_H */
