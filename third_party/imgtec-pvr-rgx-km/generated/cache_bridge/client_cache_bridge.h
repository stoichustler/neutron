/*******************************************************************************
@File
@Title          Client bridge header for cache
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Exports the client bridge functions for cache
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

#ifndef CLIENT_CACHE_BRIDGE_H
#define CLIENT_CACHE_BRIDGE_H

#include "img_defs.h"
#include "pvrsrv_error.h"

#if defined(PVR_INDIRECT_BRIDGE_CLIENTS)
#include "pvr_bridge_client.h"
#include "pvr_bridge.h"
#endif

#include "common_cache_bridge.h"

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeCacheOpQueue(IMG_HANDLE hBridge,
							  IMG_UINT32 ui32NumCacheOps,
							  IMG_HANDLE *phPMR,
							  IMG_UINT64 *pui64Address,
							  IMG_DEVMEM_OFFSET_T *puiOffset,
							  IMG_DEVMEM_SIZE_T *puiSize,
							  PVRSRV_CACHE_OP *piuCacheOp,
							  IMG_UINT32 ui32OpTimeline,
							  IMG_UINT32 ui32OpInfoPgGFSeqNum,
							  IMG_UINT32 ui32CurrentFenceSeqNum,
							  IMG_UINT32 *pui32NextFenceSeqNum);

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeCacheOpExec(IMG_HANDLE hBridge,
							 IMG_HANDLE hPMR,
							 IMG_UINT64 ui64Address,
							 IMG_DEVMEM_OFFSET_T uiOffset,
							 IMG_DEVMEM_SIZE_T uiSize,
							 PVRSRV_CACHE_OP iuCacheOp);

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeCacheOpLog(IMG_HANDLE hBridge,
							IMG_HANDLE hPMR,
							IMG_UINT64 ui64Address,
							IMG_DEVMEM_OFFSET_T uiOffset,
							IMG_DEVMEM_SIZE_T uiSize,
							IMG_INT64 i64QueuedTimeUs,
							IMG_INT64 i64ExecuteTimeUs,
							IMG_INT32 i32NumRBF,
							IMG_BOOL bIsDiscard,
							PVRSRV_CACHE_OP iuCacheOp);


#endif /* CLIENT_CACHE_BRIDGE_H */
