/**
 * \file UcmFifo.h
 *
 * \brief Userspace Communication Mechanism (UCM), First In First Out (FIFO) memory.
 *
 * \trace{10793800, Comment}
 * This subsystem implements a wait free, lock free, buffered, single producer and single consumer FIFO with separated
 * consumer and producer instances. All data is copied upon reading to and writing from the FIFO. The FIFO is
 * implemented using a circular buffer and head and tail positions:
 *
 * - The producer \e copies elements into the buffer at the current \e head position. After the write operation, it
 *   advances the \e head position by one. Thus, the elements between the \e tail and the \e head position,
 *   wrapping around at the element count, have not been \e consumed yet.
 * - The \e consumer only \e reads elements from the FIFO at the current \e tail position. After the read operation,
 *   it advances the \e tail position by one.
 *
 * Since only the producer needs write access to the FIFO, it is the owner of the buffer and the head position. The
 * consumer instance only needs write access to the FIFO's tail and therefore only owns the tail position. The FIFO
 * is formed by a producer and consumer pair.
 *
 * \note The head and the tail positions are \e element positions within the buffer, not byte positions.
 *       See #UcmFifoPosType.
 *
 * \note Since elements are \e copied, all reference to elements that have been moved into the FIFO are invalid.
 *       It is up to the user of this subsystem to ensure the correctness of references.
 * \endtrace
 *
 *
 * \trace{9045637, Specification} \process
 * \e Ucm is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef UCM_FIFO_H_FILE
#define UCM_FIFO_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "UcmFifoTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions for the Producer
 **********************************************************************************************************************/

/**
 * \tracehead{5231775, Specification} \sis
 * \brief Initializes the given FIFO producer.
 *
 * This function assigns a new buffer to the given FIFO producer. It assumes that the provided \e buffer is of size
 * _elementCount * elementSize_ and can thus store up to _elementCount - 1_ elements, each of which has the size
 * \e elementSize. The \e producer.head position is reset to _0_.
 *
 * The \e producer is only checked against #TT_NULL, but its fields are \b not validated.
 *
 * \param [out] producer      Producer instance.
 * \param [in]  buffer        FIFO data buffer.
 * \param [in]  elementSize   Size of a single element in the FIFO data buffer. Minimum size _1_.
 * \param [in]  elementCount  Number of elements that can be stored in the FIFO data buffer. Minimum size
 *                            #UCM_FIFO_MIN_ELEMENT_COUNT.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes, for different _producer_ instances]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The linked \e producer.consumer and the FIFO's \e producer.consumer.tail are not modified by this function.
 */
TtRetType UcmFifoInit(
    UcmFifoProducerType *const producer, uint8 *const buffer, UcmFifoSizeType elementSize, UcmFifoPosType elementCount);

/**
 * \tracehead{5231777, Specification} \sis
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
 * \note The \e consumer's reference to the producer is \b not updated. Use #UcmFifoLinkProducer.
 */
TtRetType UcmFifoLinkConsumer(UcmFifoProducerType *const producer, UcmFifoConsumerType const *const consumer);

/**
 * \tracehead{5231779, Specification} \sis
 * \brief Pushes an element to the FIFO.
 *
 * This function copies \e producer.elementSize bytes of the given \e element into the FIFO at the producer's current
 * \e head position, and advances the \e head by _1_.
 *
 * Before attempting to push an element, the function checks the validity of the given \e producer,
 * see #UcmFifoProducerTag.
 *
 * \param [inout] producer  Producer instance.
 * \param [in]    element   Element as byte-buffer.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 * \retval #TT_RET_BUSY    FIFO is full.
 *
 * \remark Re-entrant: [yes, for different _producer_ instances]
 * \remark Privilege level: [user-0-mode]
 */
TtRetType UcmFifoPush(UcmFifoProducerType *const producer, uint8 const *const element);

/***********************************************************************************************************************
 * Functions for the Consumer
 **********************************************************************************************************************/

/**
 * \tracehead{5231781, Specification} \sis
 * \brief Links the provided \e producer instance to the given \e consumer.
 *
 * The provided \e producer is linked to the given \e consumer by assigning it to the reference \e consumer.producer.
 * The function does not check whether a producer is already linked to the given \e consumer, the producer reference
 * is overwritten.
 *
 * The \e consumer is checked against #TT_NULL, but its fields are \b not validated.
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
 * \note The \e producer's reference to the consumer is \b not updated. Use #UcmFifoLinkConsumer.
 */
TtRetType UcmFifoLinkProducer(UcmFifoConsumerType *const consumer, UcmFifoProducerType const *const producer);

/**
 * \tracehead{5231783, Specification} \sis
 * \brief Pops an element from the FIFO.
 *
 * This function copies \e consumer.producer.elementSize bytes from the FIFO's buffer at the consumer's current
 * \e tail position, into the provided \e element buffer, and advances the \e tail position by _1_.
 *
 * Before attempting to pop an element, the function checks the validity of the given \e consumer,
 * see #UcmFifoConsumerTag.
 *
 * \param [inout] consumer  Consumer instance.
 * \param [out]   element   Element as byte-buffer.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_BUSY    FIFO is empty.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes, for different _consumer_ instances]
 * \remark Privilege level: [user-0-mode]
 */
TtRetType UcmFifoPop(UcmFifoConsumerType *const consumer, uint8 *const element);

/***********************************************************************************************************************
 * Status functions (Producer may use Consumer reference)
 **********************************************************************************************************************/

/**
 * \tracehead{5231795, Specification} \sis
 * \brief Checks if the FIFO is full.
 *
 * Before attempting to access the FIFO, the function checks the validity of the given \e consumer,
 * see #UcmFifoConsumerTag.
 *
 * \param [in]  consumer  Consumer instance.
 * \param [out] isFull    #TT_TRUE in case the FIFO is full, otherwise #TT_FALSE.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtRetType UcmFifoIsFull(UcmFifoConsumerType const *const consumer, boolean *const isFull);

/**
 * \tracehead{5231797, Specification} \sis
 * \brief Checks if the FIFO is empty.
 *
 * Before attempting to access the FIFO, the function checks the validity of the given \e consumer,
 * see #UcmFifoConsumerTag.
 *
 * \param [in]  consumer  Consumer instance.
 * \param [out] isEmpty   #TT_TRUE in case the FIFO is empty, otherwise #TT_FALSE.
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtRetType UcmFifoIsEmpty(UcmFifoConsumerType const *const consumer, boolean *const isEmpty);

/**
 * \tracehead{5231799, Specification} \sis
 * \brief Reads the FIFO usage information.
 *
 * Before attempting to access the FIFO, the function checks the validity of the given \e consumer,
 * see #UcmFifoConsumerTag.
 *
 * \param [in]  consumer   Consumer instance.
 * \param [out] countUsed  Number of \e used FIFO elements. [optional]
 * \param [out] countFree  Number of \e free FIFO elements. [optional]
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
// TODO: TTC2000-11325 rename to UcmFifoStatusGet
TtRetType UcmFifoStatus(
    UcmFifoConsumerType const *const consumer, UcmFifoPosType *const countUsed, UcmFifoPosType *const countFree);

#ifdef __cplusplus
}
#endif

#endif /* UCM_FIFO_H_FILE */
