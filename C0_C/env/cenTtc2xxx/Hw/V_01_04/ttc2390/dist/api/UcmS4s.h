/**
 * \file UcmS4s.h
 *
 * \brief Userspace Communication Mechanism (UCM) implementing Simpson's 4-Slot (S4S) algorithm.
 *
 * \trace{10793804, Comment}
 * The Simpson's 4-Slot algorithm implements a wait free, lock free, single producer and single consumer communication
 * mechanism that always provides the most up date data to the consumer. Reads from the 4-Slot are not consuming, the
 * latest data is always available for reading. No additional checks are implemented for the synchronization between the
 * producer and the consumer, neither does it provide any means to check the content itself, i.e.:
 *
 * - Calls to #UcmS4sWrite do not prevent the producer to overwrite unread data.
 * - Successive calls to #UcmS4sRead provide the same data if no new data was written by the producer.
 * - The consumer can call #UcmS4sRead before any data was written by the producer.
 *
 * Especially for the last item the integrator must ensure that:
 *
 * - The consumer does not call #UcmS4sRead before the producer writes data into the buffers using #UcmS4sWrite.
 * - Or the data is initialized such that no call to #UcmS4sWrite is required.
 *
 * E.g., the buffers are placed in memory areas that are initialized correctly and/or the content of the buffers
 * specify whether the data is valid or not (e.g., using a simple flag). The consumer must never receive uninitialized
 * data when calling #UcmS4sRead.
 *
 * \note Since elements are \e copied, all reference to elements that have been moved into the buffer are invalid.
 *       It is up to the user of this subsystem to ensure the correctness of references.
 * \endtrace
 *
 * \e Ucm is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef UCM_S4S_H_FILE
#define UCM_S4S_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "UcmS4sTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions for the Producer
 **********************************************************************************************************************/

/**
 * \tracehead{5231819, Specification} \sis
 * \brief Initializes the given S4s instance.
 *
 * This function resets the state of the producer and assigns the provided data buffer \e buffer to the individual slots
 * in the producer, based on the given \e elementSize. Since the algorithm uses four slots, the function assumes that
 * the provided \e buffer is of size _4 * elementSize_.
 *
 * \param [out] producer     Producer instance.
 * \param [in]  buffer       S4s data buffer.
 * \param [in]  elementSize  Size of a single element in the data buffer. Minimum size _1_.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes, for different _producer_ instances]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention The function \b must be called before any attempt to read from the buffer using #UcmS4sRead.
 */
TtRetType UcmS4sInit(UcmS4sProducerType *const producer, uint8 *const buffer, UcmS4sSizeType elementSize);

/**
 * \tracehead{5231821, Specification} \sis
 * \brief Links the provided \e consumer instance to the given \e producer.
 *
 * The provided \e consumer is linked to the given \e producer by assigning it to the reference \e producer.consumer.
 * The function does not check whether a consumer is already linked to the given \e producer, the consumer reference
 * is overwritten.
 *
 * The \e producer is checked against #TT_NULL, but its fields are \b not validated.
 *
 * \param [out] producer  Producer instance.
 * \param [in]  consumer  Consumer instance.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The \e consumer's reference to the producer is \b not updated. Use #UcmS4sLinkProducer.
 */
TtRetType UcmS4sLinkConsumer(UcmS4sProducerType *const producer, UcmS4sConsumerType const *const consumer);

/**
 * \tracehead{5231823, Specification} \sis
 * \brief Writes data to the S4s buffer.
 *
 * Before attempting to write any data, the function checks that the \e producer has a valid \e consumer reference.
 *
 * The function executes the following actions specified by the S4s algorithm:
 * - Determine the _pair_ that is not used by the consumer.
 * - Determine the _free slot_ of the of the _pair_ that is not used by the consumer.
 * - Copy \e producer.elementSize bytes from the given \e data to the determined _pair_ and _slot_ in \e producer.buf.
 * - Update the producer's _slot_ with the determined _free slot_.
 * - Update the producer's _pair_ with the determined _pair_.
 *
 * \param [inout] producer  Producer instance.
 * \param [in]    data      Data to be written to the S4s buffer.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes, for different _producer_ instances]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function may overwrite data that has not been read by the consumer.
 *
 * \note For performance reasons this function does \b not validate all fields of the given \e producer instance.
 *       It is assumed that the instance has been initialized using #UcmS4sInit.
 */
TtRetType UcmS4sWrite(UcmS4sProducerType *const producer, uint8 const *const data);

/***********************************************************************************************************************
 * Functions for the Consumer
 **********************************************************************************************************************/

/**
 * \tracehead{5231825, Specification} \sis
 * \brief Links the provided \e producer instance to the given \e consumer.
 *
 * The provided \e producer is linked to the given \e consumer by assigning it to the reference \e consumer.producer.
 * The function does not check whether a producer is already linked to the given \e consumer, the producer reference
 * is overwritten.
 *
 * \param [out] consumer  Consumer instance.
 * \param [in]  producer  Producer instance.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The \e producer's reference to the consumer is \b not updated. Use #UcmS4sLinkConsumer.
 */
TtRetType UcmS4sLinkProducer(UcmS4sConsumerType *const consumer, UcmS4sProducerType const *const producer);

/**
 * \tracehead{5231827, Specification} \sis
 * \brief Reads data from the S4s buffer.
 *
 * Before attempting to read any data, the function checks that the \e consumer has a valid \e producer reference.
 *
 * The function executes the following actions specified by the S4s algorithm:
 * - Determine the _pair_ last used by the linked \e producer instance.
 * - Update \e consumer.pairRead with the determined _pair_.
 * - Determine the _slot_ last used by the linked \e producer instance.
 * - Copy \e consumer.producer.elementSize bytes from the producer's buffer at the determined _pair_ and _slot_
 *   to the provided \e data buffer.
 *
 * This function provides the same values in case the no new data has been written using #UcmS4sWrite before the last
 * call to this function by the consumer.
 *
 * \param [out] consumer  Consumer instance.
 * \param [out] data      Data to be read from the S4s buffer.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes, for different _consumer_ instances]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The integrator must ensure that the buffers are either initialized correctly or that this function is not
 *       called before any data is written to the buffer using #UcmS4sWrite.
 *
 * \note For performance reasons this function does \b not validate all fields of the given \e consumer instance and
 *       its linked producer. It is assumed that the producer instance has been initialized using #UcmS4sInit and that
 *       the instances have been linked correctly.
 */
TtRetType UcmS4sRead(UcmS4sConsumerType *const consumer, uint8 *const data);

#ifdef __cplusplus
}
#endif

#endif /* UCM_S4S_H_FILE */
