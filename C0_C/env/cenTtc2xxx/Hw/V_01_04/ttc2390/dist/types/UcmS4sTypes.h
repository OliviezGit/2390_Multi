/**
 * \file UcmS4sTypes.h
 *
 * \brief Types for the Simpson's 4-Slot (S4S) algorithm Userspace Communication Mechanism (UCM).
 *
 * \trace{10793806, Comment}
 * The UCM S4S subsystem uses self-referenced types for cross-referencing the producer and consumer instances.
 * This subsystem therefore includes the following forward declarations to provide typed structure declarations:
 *
 * - The structure #UcmS4sProducerTag is redeclared as \e UcmS4sProducerType.
 * - The structure #UcmS4sConsumerTag is redeclared as \e UcmS4sConsumerType.
 * \endtrace
 *
 * \e Ucm is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef UCM_S4S_TYPES_H_FILE
#define UCM_S4S_TYPES_H_FILE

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
 * \tracehead{5231805, Comment}
 * \brief S4s element size in bytes.
 */
typedef uint32 UcmS4sSizeType;

/** Forward declaration for producer type. */
typedef struct UcmS4sProducerTag UcmS4sProducerType;

/** Forward declaration for consumer type. */
typedef struct UcmS4sConsumerTag UcmS4sConsumerType;

/**
 * \tracehead{5231809, Comment}
 * \brief S4s producer.
 *
 * Since the producer requires write permissions to the data it also owns it. Only read access to the consumer
 * state is required and linked during runtime.
 */
struct UcmS4sProducerTag
{
    uint8 *buf[2U][2U];                 /**< Slot references. */
    UcmS4sSizeType elementSize;         /**< Size of a single element. */
    UcmS4sConsumerType const *consumer; /**< Reference to the S4s consumer. */

    volatile uint8 slot[2U];   /**< Slots in which the producer or consumer are currently reading/writing. */
    volatile uint8 pairLatest; /**< Latest pair used by the producer. */
};

/**
 * \tracehead{5231811, Comment}
 * \brief S4s consumer.
 *
 * The consumer only requires read access to the data and the producer's state. Linking the producer to the consumer
 * during runtime allows placing the data into memory regions for which the consumer has read-only access. Memory
 * protection mechanisms ensure that the consumer cannot overwrite the data.
 */
struct UcmS4sConsumerTag
{
    UcmS4sProducerType const *producer; /**< Reference to the S4s producer. */
    volatile uint8 pairRead;            /**< Pair used by the consumer. */
};

/**
 * \tracehead{5232348, Comment}
 * \brief Helper macro for creating a single S4S producer and the required buffer.
 *
 * This macro declares and initializes all required fields for a producer instance. If this macro is not used the
 * user has to ensure that the producer links the correct 4-slot buffer for the provided element type and size.
 */
// TODO: TTC2000-11325 remove
#define UCM_S4S_PRODUCER_INSTANCE(s4s_producer_name, element_type, s4s_consumer_ref) \
    static element_type s4s_producer_name##Buffer[2U][2U];                           \
    UcmS4sProducerType s4s_producer_name = {                                         \
        .buf =                                                                       \
            {                                                                        \
                {                                                                    \
                    (uint8 *) &s4s_producer_name##Buffer[0U][0U],                    \
                    (uint8 *) &s4s_producer_name##Buffer[0U][1U],                    \
                },                                                                   \
                {                                                                    \
                    (uint8 *) &s4s_producer_name##Buffer[1U][0U],                    \
                    (uint8 *) &s4s_producer_name##Buffer[1U][1U],                    \
                },                                                                   \
            },                                                                       \
        .elementSize = sizeof(element_type),                                         \
        .consumer    = (s4s_consumer_ref),                                           \
        .slot        = {0U, 0U},                                                     \
        .pairLatest  = 0U,                                                           \
    }

/**
 * \tracehead{5232350, Comment}
 * \brief Helper macro for creating a single S4S consumer.
 */
// TODO: TTC2000-11325 remove
#define UCM_S4S_CONSUMER_INSTANCE(s4s_consumer_name, s4s_producer_ref) \
    UcmS4sConsumerType s4s_consumer_name = {                           \
        .producer = (s4s_producer_ref),                                \
        .pairRead = 0U,                                                \
    }

#ifdef __cplusplus
}
#endif

#endif /* UCM_S4S_TYPES_H_FILE */
