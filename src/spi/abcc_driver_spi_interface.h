/*******************************************************************************
** Copyright 2013-present HMS Industrial Networks AB.
** Licensed under the MIT License.
********************************************************************************
** File Description:
** Defines the SPI driver interface.
********************************************************************************
*/

#ifndef PHY_DRV_SPI_IF_H_
#define PHY_DRV_SPI_IF_H_

#include "abcc_config.h"
#include "abcc_types.h"
#include "abp.h"

#if ABCC_CFG_DRV_SPI_ENABLED

/*------------------------------------------------------------------------------
** Initializes the driver to default values.
** Must be called before the driver is used.
**------------------------------------------------------------------------------
** Arguments:
**    bOpmode:       Operating mode.
**
** Returns:
**    None.
**------------------------------------------------------------------------------
*/
EXTFUNC void ABCC_DrvSpiInit( UINT8 bOpmode );


/*------------------------------------------------------------------------------
** Calls in the interrupt context to acknowledge received interrupts.
**
** Remarks:
**    The ISR routine will clear all pending interrupts.
**
**    Not implemented since the SPI driver does not support
**    interrupt operation.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    Acknowledged interrupts.
**------------------------------------------------------------------------------
*/
EXTFUNC UINT16 ABCC_DrvSpiISR( void );

/*------------------------------------------------------------------------------
** Drives the internal send process.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    None.
**------------------------------------------------------------------------------
*/
EXTFUNC void ABCC_DrvSpiRunDriverTx( void );

/*------------------------------------------------------------------------------
** Drives the internal receive process.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    Pointer to successfully sent write message.
**------------------------------------------------------------------------------
*/
EXTFUNC ABP_MsgType* ABCC_DrvSpiRunDriverRx( void );

/*------------------------------------------------------------------------------
** Writes a message to the driver.
**------------------------------------------------------------------------------
** Arguments:
**    psWriteMsg:    Pointer to message.
**
** Returns:
**    True:          Message was successfully written and can be deallocated
**                   immediately.
**    False:         Message was not yet written and cannot be deallocated.
**                   The psWriteMsg pointer is owned by the driver until the
**                   message is written and the pointer is returned in the
**                   driver execution response.
**------------------------------------------------------------------------------
*/
EXTFUNC BOOL ABCC_DrvSpiWriteMessage( ABP_MsgType* psWriteMsg );

/*------------------------------------------------------------------------------
** Writes current process data.
** The data is copied before returning from the method.
**------------------------------------------------------------------------------
** Arguments:
**    pxProcessData: Pointer to process data to be sent.
**
** Returns:
**    None.
**------------------------------------------------------------------------------
*/
EXTFUNC void ABCC_DrvSpiWriteProcessData( void* pxProcessData );

/*------------------------------------------------------------------------------
** Checks if the driver is in the correct state for writing process data to the
** Anybus.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    True:          Driver is in correct state to send WrPd.
**    False:         Driver is not in correct state to send WrPd.
**------------------------------------------------------------------------------
*/
EXTFUNC BOOL ABCC_DrvSpiIsReadyForWrPd( void );

/*------------------------------------------------------------------------------
** Checks if the driver is ready to send a new write message.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    True:          Driver is ready to send a new write message.
**    False:         Driver is not ready to send a new write message.
**------------------------------------------------------------------------------
*/
EXTFUNC BOOL ABCC_DrvSpiIsReadyForWriteMessage( void );

/*------------------------------------------------------------------------------
** The host application checks if the Anybus is ready to receive a new command
** message.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    True:          OK to send new command.
**    False:         NOK to send new command.
**------------------------------------------------------------------------------
*/
EXTFUNC BOOL ABCC_DrvSpiIsReadyForCmd( void );

/*------------------------------------------------------------------------------
** Sets the number of simultaneous commands that is supported by the
** application.
**------------------------------------------------------------------------------
** Arguments:
**    bNbrOfCmds:    Number of commands that the application is ready to
**                   receive.
**
** Returns:
**    None.
**------------------------------------------------------------------------------
*/
EXTFUNC void ABCC_DrvSpiSetNbrOfCmds( UINT8 bNbrOfCmds );

/*------------------------------------------------------------------------------
**  Sets the current application status.
**  Note! This information is not supported by all protocols.
**------------------------------------------------------------------------------
** Arguments:
**    eAppStatus:    Current application status.
**
** Returns:
**    None.
**------------------------------------------------------------------------------
*/
EXTFUNC void ABCC_DrvSpiSetAppStatus( ABP_AppStatusType eAppStatus );

/*------------------------------------------------------------------------------
** Sets the current process data size.
**------------------------------------------------------------------------------
** Arguments:
**    iReadPdSize:   Size of read process data (bytes)
**    iWritePdSize:  Size of write process data (bytes)
**
** Returns:
**    None.
**------------------------------------------------------------------------------
*/
EXTFUNC void ABCC_DrvSpiSetPdSize( const UINT16 iReadPdSize, const UINT16 iWritePdSize );

#if ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN
/*------------------------------------------------------------------------------
** Sets the new message fragment size for the SPI frame.
**------------------------------------------------------------------------------
** Arguments:
**    iReqMsgFragSize:   Requested size of message fragment (bytes)
**
** Returns:
**    ABCC_ErrorCodeType
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ABCC_DrvSpiNewMsgFragSize( const UINT16 iReqMsgFragSize );

/*------------------------------------------------------------------------------
** Gets the current message fragment size.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    Message fragment size in bytes that is used in the SPI frame. If a change
**    has been requested with ABCC_DrvSpiNewMsgFragSize() but is not yet used in
**    the SPI frame, the requested size is returned.
**    The SPI frame uses whole words, so an odd size is returned rounded up to
**    the next even number. After the driver has been initialized it is
**    ABCC_CFG_SPI_DEFAULT_MSG_FRAG_LEN (rounded up).
**------------------------------------------------------------------------------
*/
EXTFUNC UINT16 ABCC_DrvSpiGetMsgFragSize( void );
#endif // ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN

/*------------------------------------------------------------------------------
** Sets the receiver buffer, to be used for the next read message.
**
** Remarks:
**    Not implemented, the SPI driver uses the static function
**    DrvSpiSetMsgReceiverBuffer() instead.
**------------------------------------------------------------------------------
** Arguments:
**    -
**
** Returns:
**    -
**------------------------------------------------------------------------------
*/
EXTFUNC void ABCC_DrvSpiSetMsgReceiverBuffer( ABP_MsgType* const psReadMsg );

/*------------------------------------------------------------------------------
** Sets interrupt mask according to abp.h.
**------------------------------------------------------------------------------
** Arguments:
**    iIntMask:      Interrupt mask according to abp.h.
**
** Returns:
**    None.
**------------------------------------------------------------------------------
*/
EXTFUNC void ABCC_DrvSpiSetIntMask( const UINT16 iIntMask );

/*------------------------------------------------------------------------------
** Get WrPdBuffer for the user to update.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    Pointer to WrPd buffer.
**------------------------------------------------------------------------------
*/
EXTFUNC void* ABCC_DrvSpiGetWrPdBuffer( void );

/*------------------------------------------------------------------------------
** Read module capability.
**
** Remarks:
**    Filler function since module capability is not supported by
**    the SPI driver.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    0.
**------------------------------------------------------------------------------
*/
EXTFUNC UINT16 ABCC_DrvSpiGetModCap( void );

/*------------------------------------------------------------------------------
** Read LED status.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    LED status.
**------------------------------------------------------------------------------
*/
EXTFUNC UINT16 ABCC_DrvSpiGetLedStatus( void );

/*------------------------------------------------------------------------------
** Gets the Anybus interrupt status.
**
** Remarks:
**    Filler function since interrupt status is not supported by
**    the SPI driver.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    0xFFFF.
**------------------------------------------------------------------------------
*/
EXTFUNC UINT16 ABCC_DrvSpiGetIntStatus( void );

/*------------------------------------------------------------------------------
** Gets the Anybus state.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    The Anybus state.
**------------------------------------------------------------------------------
*/
EXTFUNC UINT8 ABCC_DrvSpiGetAnybusState( void );

/*------------------------------------------------------------------------------
** Reads the read process data.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    A pointer to the read process data or NULL if no process data to read
**    was available.
**------------------------------------------------------------------------------
*/
EXTFUNC void* ABCC_DrvSpiReadProcessData( void );

/*------------------------------------------------------------------------------
** Reads the read message.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    A pointer to the read message or NULL if no message is available.
**    The pointer, if not NULL, will point to the driver's internally
**    allocated read-message buffer.
**------------------------------------------------------------------------------
*/
EXTFUNC ABP_MsgType* ABCC_DrvSpiReadMessage( void );

/*------------------------------------------------------------------------------
**  Returns supervision bit in status register.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    TRUE: The device is supervised by another network device.
**------------------------------------------------------------------------------
*/
EXTFUNC BOOL ABCC_DrvSpiIsSupervised( void );

/*------------------------------------------------------------------------------
**  Returns Anybus status register.
**------------------------------------------------------------------------------
** Arguments:
**    None.
**
** Returns:
**    Anybus status register
**------------------------------------------------------------------------------
*/
EXTFUNC UINT8 ABCC_DrvSpiGetAnbStatus( void );

#endif  /* ABCC_CFG_DRV_SPI_ENABLED */

#endif  /* inclusion lock */
