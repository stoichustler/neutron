/*******************************************************************************
@Title          Direct client bridge for htbuffer
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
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

#include "client_htbuffer_bridge.h"
#include "img_defs.h"
#include "pvr_debug.h"

/* Module specific includes */
#include "devicemem_typedefs.h"

#include "htbserver.h"


IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeHTBConfigure(IMG_HANDLE hBridge,
							  IMG_UINT32 ui32NameSize,
							  const IMG_CHAR *puiName,
							  IMG_UINT32 ui32BufferSize)
{
#if defined(PVR_NEVER_USED)
	PVRSRV_ERROR eError;
	PVR_UNREFERENCED_PARAMETER(hBridge);


	eError =
		PVRSRVHTBConfigureKM(
					ui32NameSize,
					puiName,
					ui32BufferSize);

	return eError;
#else
	PVR_UNREFERENCED_PARAMETER(hBridge);
	PVR_UNREFERENCED_PARAMETER(ui32NameSize);
	PVR_UNREFERENCED_PARAMETER(puiName);
	PVR_UNREFERENCED_PARAMETER(ui32BufferSize);

	return PVRSRV_ERROR_NOT_IMPLEMENTED;
#endif
}

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeHTBControl(IMG_HANDLE hBridge,
							IMG_UINT32 ui32NumGroups,
							IMG_UINT32 *pui32GroupEnable,
							IMG_UINT32 ui32LogLevel,
							IMG_UINT32 ui32EnablePID,
							IMG_UINT32 ui32LogMode,
							IMG_UINT32 ui32OpMode)
{
	PVRSRV_ERROR eError;
	PVR_UNREFERENCED_PARAMETER(hBridge);


	eError =
		HTBControlKM(
					ui32NumGroups,
					pui32GroupEnable,
					ui32LogLevel,
					ui32EnablePID,
					ui32LogMode,
					ui32OpMode);

	return eError;
}

IMG_INTERNAL PVRSRV_ERROR IMG_CALLCONV BridgeHTBLog(IMG_HANDLE hBridge,
						    IMG_UINT32 ui32PID,
						    IMG_UINT32 ui32TimeStamp,
						    IMG_UINT32 ui32SF,
						    IMG_UINT32 ui32NumArgs,
						    IMG_UINT32 *pui32Args)
{
	PVRSRV_ERROR eError;
	PVR_UNREFERENCED_PARAMETER(hBridge);


	eError =
		HTBLogKM(
					ui32PID,
					ui32TimeStamp,
					ui32SF,
					ui32NumArgs,
					pui32Args);

	return eError;
}

