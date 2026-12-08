/*************************************************************************/ /*!
@File           vmm_pvz_client.h
@Title          Guest VM manager client para-virtualization routines
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Header provides guest VMM client para-virtualization APIs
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

#ifndef _VMM_PVZ_CLIENT_H_
#define _VMM_PVZ_CLIENT_H_

#include "pvrsrv.h"
#include "img_types.h"
#include "pvrsrv_error.h"
#include "vmm_pvz_common.h"


/*!
******************************************************************************
 @Function			PvzClientCreateDevConfig

 @Description 		The guest front-end to initiate a pfnCreateDevConfig PVZ 
					call to the host.

 @Return			PVRSRV_ERROR	PVRSRV_OK on success. Otherwise, a PVRSRV_
									ERROR code
 ******************************************************************************/
PVRSRV_ERROR 
PvzClientCreateDevConfig(PVRSRV_DEVICE_CONFIG *psDevConfig,
						 IMG_UINT32 ui32DevID);

/*!
******************************************************************************
 @Function			PvzClientDestroyDevConfig

 @Description 		The guest front-end to initiate a pfnDestroyDevConfig PVZ 
					call to the host.

 @Return			PVRSRV_ERROR	PVRSRV_OK on success. Otherwise, a PVRSRV_
									ERROR code
 ******************************************************************************/
PVRSRV_ERROR 
PvzClientDestroyDevConfig(PVRSRV_DEVICE_CONFIG *psDevConfig,
						  IMG_UINT32 ui32DevID);

/*!
******************************************************************************
 @Function			PvzClientCreateDevPhysHeaps

 @Description 		The guest front-end to initiate a pfnCreateDevPhysHeaps PVZ 
					call to the host.

 @Return			PVRSRV_ERROR	PVRSRV_OK on success. Otherwise, a PVRSRV_
									ERROR code
 ******************************************************************************/
PVRSRV_ERROR 
PvzClientCreateDevPhysHeaps(PVRSRV_DEVICE_CONFIG *psDevConfig,
							IMG_UINT32 ui32DevID);

/*!
******************************************************************************
 @Function			PvzClientDestroyDevPhysHeaps

 @Description 		The guest front-end to initiate a pfnDestroyDevPhysHeaps PVZ 
					call to the host.

 @Return			PVRSRV_ERROR	PVRSRV_OK on success. Otherwise, a PVRSRV_
									ERROR code
 ******************************************************************************/
PVRSRV_ERROR 
PvzClientDestroyDevPhysHeaps(PVRSRV_DEVICE_CONFIG *psDevConfig,
							 IMG_UINT32 ui32DevID);

/*!
******************************************************************************
 @Function			PvzClientMapDevPhysHeap

 @Description 		The guest front-end to initiate a pfnMapDevPhysHeap PVZ 
					call to the host.

 @Return			PVRSRV_ERROR	PVRSRV_OK on success. Otherwise, a PVRSRV_
									ERROR code
 ******************************************************************************/
PVRSRV_ERROR
PvzClientMapDevPhysHeap(PVRSRV_DEVICE_CONFIG *psDevConfig,
						IMG_UINT32 ui32DevID,
						IMG_DEV_PHYADDR sDevPAddr,
						IMG_UINT64 ui64DevPSize);

/*!
******************************************************************************
 @Function			PvzClientUnmapDevPhysHeap

 @Description 		The guest front-end to initiate a pfnUnmapDevPhysHeap PVZ 
					call to the host.

 @Return			PVRSRV_ERROR	PVRSRV_OK on success. Otherwise, a PVRSRV_
									ERROR code
 ******************************************************************************/
PVRSRV_ERROR
PvzClientUnmapDevPhysHeap(PVRSRV_DEVICE_CONFIG *psDevConfig,
						  IMG_UINT32 ui32DevID);

#endif /* _VMM_PVZ_CLIENT_H_ */

/*****************************************************************************
 End of file (vmm_pvz_client.h)
*****************************************************************************/
