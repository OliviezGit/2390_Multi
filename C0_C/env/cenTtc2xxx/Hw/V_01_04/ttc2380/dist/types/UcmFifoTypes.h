/**
 * \file UcmFifoTypes.h
 *
 * \brief Types for the Userspace Communication Mechanism (UCM), FIFO part.
 *
 * \trace{10793802, Comment}
 * The UCM FIFO subsystem uses self-referenced types for cross-referencing the producer and consumer instances.
 * This subsystem therefore includes the following forward declarations to provide typed structure declarations:
 *
 * - The structure #UcmFifoProducerTag is redeclared as \e UcmFifoProducerType.
 * - The structure #UcmFifoConsumerTag is redeclared as \e UcmFifoConsumerType.
 * \endtrace
 *
 * \e Ucm is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef UCM_FIFO_TYPES_H_FILE
#define UCM_FIFO_TYPES_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10790034, Comment}
 * \brief Minimum number of elements in a FIFO.
 *
 * To distinguish between an empty and a full FIFO, any FIFO must have at least two elements. The effectively usable
 * size of the FIFO is the number of elements minus one.
 */
#define UCM_FIFO_MIN_ELEMENT_COUNT 2U

/**
 * \tracehead{5266101, Comment}
 * \brief FIFO head and tail position type.
 *
 * The head and tail positions for the FIFO are \e element indices, not necessarily byte positions within a byte buffer.
 * E.g., if the difference between the tail and the head is _2_, then _2_ elements are stored within the FIFO. Elements
 * may have a size that is larger than one byte.
 */
typedef uint32 UcmFifoPosType;

/**
 * \tracehead{10790036, Comment}
 * \brief FIFO element size in bytes.
 *
 * The minimum size of a FIFO element is _1_ byte.
 */
typedef uint32 UcmFifoSizeType;

/** Forward declaration for the FIFO producer. */
typedef struct UcmFifoProducerTag UcmFifoProducerType;

/** Forward declaration for the FIFO consumer. */
typedef struct UcmFifoConsumerTag UcmFifoConsumerType;

/**
 * \tracehead{5231831, Comment}
 * \brief FIFO producer.
 *
 * A producer instance is considered invalid if any of the following conditions applies:
 * - No buffer \e buf is assigned to the producer instance.
 * - The \e elementCount is smaller than the minimum number of elements #UCM_FIFO_MIN_ELEMENT_COUNT.
 * - The \e elementSize is zero.
 * - No \e consumer is linked to this producer instance.
 */
struct UcmFifoProducerTag
{
    uint8 *buf;                  /**< FIFO buffer. */
    UcmFifoPosType elementCount; /**< Total number of elements plus _1_ of size \e elementSize in \e buf. */
    UcmFifoSizeType elementSize; /**< Size of an individual element in \e buf. */

    UcmFifoConsumerType const *consumer; /**< Reference to the FIFO consumer. */
    volatile UcmFifoPosType head;        /**< Current head position. */
};

/**
 * \tracehead{5231833, Comment}
 * \brief FIFO consumer.
 *
 * A producer instance is considered invalid if any of the following conditions applies:
 * - No \e producer is linked to this consumer instance.
 * - An invalid \e producer is linked to this consumer instance (see #UcmFifoProducerTag).
 */
struct UcmFifoConsumerTag
{
    UcmFifoProducerType const *producer; /**< Reference to the FIFO producer. */
    volatile UcmFifoPosType tail;        /**< Current tail position. */
};

/**
 * \tracehead{5232344, Comment}
 * \brief Helper macro for creating a single FIFO producer and the required buffer.
 *
 * This macro declares and initializes all required fields for a producer instance. If this macro is not used the
 * user has to ensure that the producer links the correct byte buffer for the provided element type and size.
 */
// TODO: TTC2000-11325 remove
#define UCM_FIFO_PRODUCER_INSTANCE(fifo_producer_name, element_count, element_type, fifo_consumer_ref) \
    TT_STATIC_ASSERT((element_count) > 1U, "UCM_FIFO_INSTANCE element_count < 2 not allowed");         \
    static element_type fifo_producer_name##Buffer[((element_count) + 1U)];                            \
    UcmFifoProducerType fifo_producer_name = {                                                         \
        .buf          = (uint8 *) fifo_producer_name##Buffer,                                          \
        .elementCount = (element_count) + 1U,                                                          \
        .elementSize  = sizeof(element_type),                                                          \
        .consumer     = (fifo_consumer_ref),                                                           \
        .head         = 0U}

/**
 * \tracehead{5232346, Comment}
 * \brief Helper macro for creating a single FIFO consumer.
 */
// TODO: TTC2000-11325 remove
#define UCM_FIFO_CONSUMER_INSTANCE(fifo_consumer_name, fifo_producer_ref) \
    UcmFifoConsumerType fifo_consumer_name = {.producer = (fifo_producer_ref), .tail = 0U}

#ifdef __cplusplus
}
#endif

#endif /* UCM_FIFO_TYPES_H_FILE */
