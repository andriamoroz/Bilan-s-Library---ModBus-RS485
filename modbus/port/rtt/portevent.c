/*
 * FreeModbus Libary: RT-Thread Port
 * Copyright (C) 2013 Armink <armink.ztl@gmail.com>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * File: $Id: portevent.c,v 1.60 2013/08/13 15:07:05 Armink $
 */

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"

/* ----------------------- Variables ----------------------------------------*/
static osSemaphoreId hSlaveOsEvent;
static eMBEventType eQueuedEvent;
/* ----------------------- Start implementation -----------------------------*/
BOOL xMBPortEventInit(void) {
	osSemaphoreDef(SlaveEvent);
	hSlaveOsEvent = osSemaphoreCreate(osSemaphore(SlaveEvent), 1);
	osSemaphoreWait(hSlaveOsEvent, 1);
    return TRUE;
}

BOOL xMBPortEventPost(eMBEventType eEvent) {
    eQueuedEvent = eEvent;
    osSemaphoreRelease(hSlaveOsEvent);
    return TRUE;
}

BOOL xMBPortEventGet(eMBEventType *eEvent) {
    /* waiting forever OS event */
    if (osSemaphoreWait(hSlaveOsEvent, osWaitForever) == osOK) {
    	switch(eQueuedEvent)
    	{
			case EV_READY:
				*eEvent = EV_READY;
				break;
			case EV_FRAME_RECEIVED:
				*eEvent = EV_FRAME_RECEIVED;
				break;
			case EV_EXECUTE:
				*eEvent = EV_EXECUTE;
				break;
			case EV_FRAME_SENT:
				*eEvent = EV_FRAME_SENT;
				break;
    	}
    }
    return TRUE;
}
