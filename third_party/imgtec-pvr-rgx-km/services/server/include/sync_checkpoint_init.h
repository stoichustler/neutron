/*************************************************************************/ /*!
@File
@Title          Services synchronisation checkpoint initialisation interface
                header
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Defines synchronisation checkpoint structures that are visible
                internally and externally
@License        MIT

The contents of this file are subject to the MIT license as set out below.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

This License is also included in this distribution in the file called
"MIT-COPYING".

EXCEPT AS OTHERWISE STATED IN A NEGOTIATED AGREEMENT: (A) THE SOFTWARE IS
PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING
BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
PURPOSE AND NONINFRINGEMENT; AND (B) IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/ /**************************************************************************/

#ifndef _SYNC_CHECKPOINT_INIT_
#define _SYNC_CHECKPOINT_INIT_

#include "device.h"

/*************************************************************************/ /*!
@Function       SyncCheckpointInit

@Description    Initialise the sync checkpoint driver by giving it the
                device node (needed to determine the pfnUFOAlloc function
                to call in order to allocate sync block memory).

@Input          psDevNode               Device for which sync checkpoints
                                        are being initialised

@Return         PVRSRV_OK               initialised successfully,
                PVRSRV_ERROR_<error>    otherwise
*/
/*****************************************************************************/
PVRSRV_ERROR
SyncCheckpointInit(PVRSRV_DEVICE_NODE *psDevNode);

/*************************************************************************/ /*!
@Function       SyncCheckpointDeinit

@Description    Deinitialise the sync checkpoint driver.
                Frees resources allocated during initialisation.

@Input          psDevNode               Device for which sync checkpoints
                                        are being de-initialised

@Return         None
*/
/*****************************************************************************/
void SyncCheckpointDeinit(PVRSRV_DEVICE_NODE *psDevNode);

#endif /* _SYNC_CHECKPOINT_INIT_ */
