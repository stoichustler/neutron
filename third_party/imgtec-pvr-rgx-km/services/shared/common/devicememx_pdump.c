/*************************************************************************/ /*!
@File
@Title          Shared X device memory management PDump functions
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Implements common (client & server) PDump functions for the
                memory management code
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


#if defined(PDUMP)

#include "devicememx_pdump.h"
#include "pdump.h"
#include "client_pdumpmm_bridge.h"
#include "devicemem_utils.h"

IMG_INTERNAL void
DevmemXPDumpLoadMem(DEVMEMX_PHYSDESC *psMemDescPhys,
                    IMG_DEVMEM_OFFSET_T uiOffset,
                    IMG_DEVMEM_SIZE_T uiSize,
                    PDUMP_FLAGS_T uiPDumpFlags)
{
	PVRSRV_ERROR eError;

	PVR_ASSERT(uiSize != 0);
	PVR_ASSERT(uiOffset + uiSize <= (psMemDescPhys->uiNumPages << psMemDescPhys->uiLog2PageSize));

	eError = BridgePMRPDumpLoadMem(psMemDescPhys->hBridge,
	                               psMemDescPhys->hPMR,
	                               uiOffset,
	                               uiSize,
	                               uiPDumpFlags,
	                               IMG_FALSE);

	if (eError != PVRSRV_OK)
	{
		PVR_DPF((PVR_DBG_ERROR,
		         "%s: failed with error %d",
		         __FUNCTION__, eError));
	}
}

#endif
