/* 
 *
 */

/* ----------------------- System includes ----------------------------------*/
#include "stdlib.h"
#include "string.h"
#include "main.h"
/* ----------------------- Platform includes --------------------------------*/
#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbrtu.h"
#include "mbframe.h"
#include "mbconfig.h"
#include "mbcrc.h"
#include "mbport.h"

volatile USHORT usRadioRcvBufferCount;
volatile USHORT usRadioSndBufferCount;
volatile UCHAR  *ucRadioRTUBuf;
/* ----------------------- Defines ------------------------------------------*/
/* ----------------------- Type definitions ---------------------------------*/
typedef enum {
    STATE_RX_INIT,              /*!< Receiver is in initial state. */
    STATE_RX_IDLE,              /*!< Receiver is in idle state. */
    STATE_RX_RCV,               /*!< Frame is beeing received. */
    STATE_RX_ERROR              /*!< If the frame is invalid. */
} eMBRcvState;

typedef enum {
    STATE_TX_IDLE,              /*!< Transmitter is in idle state. */
    STATE_TX_XMIT               /*!< Transmitter is in transfer state. */
} eMBSndState;
volatile eMBSndState eSndState;
volatile eMBRcvState eRcvState;
/* ----------------------- Static variables ---------------------------------*/
static volatile UCHAR *pucSndBufferCur;

eMBErrorCode eMBRadioRTUReceive(UCHAR *pucRcvAddress, UCHAR **pucFrame, USHORT *pusLength) {
 eMBErrorCode eStatus = MB_ENOERR;

    /* Length and CRC check */
    if ((usRadioRcvBufferCount >= MB_SER_PDU_SIZE_MIN) &&
        (usMBCRC16((UCHAR *)ucRadioRTUBuf, usRadioRcvBufferCount) == 0)) {
        /* Save the address field. All frames are passed to the upper layed
         * and the decision if a frame is used is done there.
         */
        *pucRcvAddress = ucRadioRTUBuf[MB_SER_PDU_ADDR_OFF];
        /* Total length of Modbus-PDU is Modbus-Serial-Line-PDU minus
         * size of address field and CRC checksum.
         */
        *pusLength = (USHORT)(usRadioRcvBufferCount - MB_SER_PDU_PDU_OFF - MB_SER_PDU_SIZE_CRC);
        /* Return the start of the Modbus PDU to the caller. */
        *pucFrame = (UCHAR *) & ucRadioRTUBuf[MB_SER_PDU_PDU_OFF];
    } else {
        eStatus = MB_EIO;
    }
    return eStatus;
}

eMBErrorCode eMBRadioRTUSend(UCHAR ucSlaveAddress, const UCHAR * pucFrame, USHORT usLength) {
 USHORT usCRC16;

 	 /* First byte before the Modbus-PDU is the slave address. */
 	 pucSndBufferCur = (UCHAR *)pucFrame - 1;
 	 usRadioSndBufferCount = 1;

 	 /* Now copy the Modbus-PDU into the Modbus-Serial-Line-PDU. */
 	 pucSndBufferCur[MB_SER_PDU_ADDR_OFF] = ucSlaveAddress;
 	 usRadioSndBufferCount += usLength;

 	 /* Calculate CRC16 checksum for Modbus-Serial-Line-PDU. */
 	 usCRC16 = usMBCRC16((UCHAR *) pucSndBufferCur, usRadioSndBufferCount);
 	 pucSndBufferCur[usRadioSndBufferCount++] = (UCHAR)(usCRC16 & 0xFF);
 	 pucSndBufferCur[usRadioSndBufferCount++] = (UCHAR)(usCRC16 >> 8);

 	 /* Activate the transmitter. */
 	 return MB_ENOERR;
}

