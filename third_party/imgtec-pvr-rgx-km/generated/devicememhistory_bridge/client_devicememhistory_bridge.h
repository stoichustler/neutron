/*******************************************************************************
@File
@Title          Client bridge header for devicememhistory
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Exports the client bridge functions for devicememhistory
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
*******************************************************************************/

#ifndef CLIENT_DEVICEMEMHISTORY_BRIDGE_H
#define CLIENT_DEVICEMEMHISTORY_BRIDGE_H

#include "img_defs.h"
#include "pvrsrv_error.h"

#if defined(PVR_INDIRECT_BRIDGE_CLIENTS)
#include "pvr_bridge_client.h"
#include "pvr_bridge.h"
#endif

#include "common_devicememhistory_bridge.h"

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeDevicememHistoryMap(IMG_HANDLE hBridge,
								 IMG_HANDLE hPMR,
								 IMG_DEVMEM_SIZE_T uiOffset,
								 IMG_DEV_VIRTADDR sDevVAddr,
								 IMG_DEVMEM_SIZE_T uiSize,
								 const IMG_CHAR *puiText,
								 IMG_UINT32 ui32Log2PageSize,
								 IMG_UINT32 ui32AllocationIndex,
								 IMG_UINT32 *pui32AllocationIndexOut);

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeDevicememHistoryUnmap(IMG_HANDLE hBridge,
								   IMG_HANDLE hPMR,
								   IMG_DEVMEM_SIZE_T uiOffset,
								   IMG_DEV_VIRTADDR sDevVAddr,
								   IMG_DEVMEM_SIZE_T uiSize,
								   const IMG_CHAR *puiText,
								   IMG_UINT32 ui32Log2PageSize,
								   IMG_UINT32 ui32AllocationIndex,
								   IMG_UINT32 *pui32AllocationIndexOut);

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeDevicememHistoryMapVRange(IMG_HANDLE hBridge,
								       IMG_DEV_VIRTADDR sBaseDevVAddr,
								       IMG_UINT32 ui32ui32StartPage,
								       IMG_UINT32 ui32NumPages,
								       IMG_DEVMEM_SIZE_T uiAllocSize,
								       const IMG_CHAR *puiText,
								       IMG_UINT32 ui32Log2PageSize,
								       IMG_UINT32 ui32AllocationIndex,
								       IMG_UINT32 *pui32AllocationIndexOut);

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeDevicememHistoryUnmapVRange(IMG_HANDLE hBridge,
									 IMG_DEV_VIRTADDR sBaseDevVAddr,
									 IMG_UINT32 ui32ui32StartPage,
									 IMG_UINT32 ui32NumPages,
									 IMG_DEVMEM_SIZE_T uiAllocSize,
									 const IMG_CHAR *puiText,
									 IMG_UINT32 ui32Log2PageSize,
									 IMG_UINT32 ui32AllocationIndex,
									 IMG_UINT32 *pui32AllocationIndexOut);

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeDevicememHistorySparseChange(IMG_HANDLE hBridge,
									  IMG_HANDLE hPMR,
									  IMG_DEVMEM_SIZE_T uiOffset,
									  IMG_DEV_VIRTADDR sDevVAddr,
									  IMG_DEVMEM_SIZE_T uiSize,
									  const IMG_CHAR *puiText,
									  IMG_UINT32 ui32Log2PageSize,
									  IMG_UINT32 ui32AllocPageCount,
									  IMG_UINT32 *pui32AllocPageIndices,
									  IMG_UINT32 ui32FreePageCount,
									  IMG_UINT32 *pui32FreePageIndices,
									  IMG_UINT32 ui32AllocationIndex,
									  IMG_UINT32 *pui32AllocationIndexOut);


#endif /* CLIENT_DEVICEMEMHISTORY_BRIDGE_H */
