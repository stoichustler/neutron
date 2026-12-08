/*******************************************************************************
@File
@Title          Common bridge header for htbuffer
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Declares common defines and structures used by both the client
                and server side of the bridge for htbuffer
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

#ifndef COMMON_HTBUFFER_BRIDGE_H
#define COMMON_HTBUFFER_BRIDGE_H

#include <powervr/mem_types.h>

#include "img_types.h"
#include "pvrsrv_error.h"

#include "devicemem_typedefs.h"


#define PVRSRV_BRIDGE_HTBUFFER_CMD_FIRST			0
#define PVRSRV_BRIDGE_HTBUFFER_HTBCONFIGURE			PVRSRV_BRIDGE_HTBUFFER_CMD_FIRST+0
#define PVRSRV_BRIDGE_HTBUFFER_HTBCONTROL			PVRSRV_BRIDGE_HTBUFFER_CMD_FIRST+1
#define PVRSRV_BRIDGE_HTBUFFER_HTBLOG			PVRSRV_BRIDGE_HTBUFFER_CMD_FIRST+2
#define PVRSRV_BRIDGE_HTBUFFER_CMD_LAST			(PVRSRV_BRIDGE_HTBUFFER_CMD_FIRST+2)


/*******************************************
            HTBConfigure          
 *******************************************/

/* Bridge in structure for HTBConfigure */
typedef struct PVRSRV_BRIDGE_IN_HTBCONFIGURE_TAG
{
	IMG_UINT32 ui32NameSize;
	const IMG_CHAR * puiName;
	IMG_UINT32 ui32BufferSize;
} __attribute__((packed)) PVRSRV_BRIDGE_IN_HTBCONFIGURE;

/* Bridge out structure for HTBConfigure */
typedef struct PVRSRV_BRIDGE_OUT_HTBCONFIGURE_TAG
{
	PVRSRV_ERROR eError;
} __attribute__((packed)) PVRSRV_BRIDGE_OUT_HTBCONFIGURE;


/*******************************************
            HTBControl          
 *******************************************/

/* Bridge in structure for HTBControl */
typedef struct PVRSRV_BRIDGE_IN_HTBCONTROL_TAG
{
	IMG_UINT32 ui32NumGroups;
	IMG_UINT32 * pui32GroupEnable;
	IMG_UINT32 ui32LogLevel;
	IMG_UINT32 ui32EnablePID;
	IMG_UINT32 ui32LogMode;
	IMG_UINT32 ui32OpMode;
} __attribute__((packed)) PVRSRV_BRIDGE_IN_HTBCONTROL;

/* Bridge out structure for HTBControl */
typedef struct PVRSRV_BRIDGE_OUT_HTBCONTROL_TAG
{
	PVRSRV_ERROR eError;
} __attribute__((packed)) PVRSRV_BRIDGE_OUT_HTBCONTROL;


/*******************************************
            HTBLog          
 *******************************************/

/* Bridge in structure for HTBLog */
typedef struct PVRSRV_BRIDGE_IN_HTBLOG_TAG
{
	IMG_UINT32 ui32PID;
	IMG_UINT32 ui32TimeStamp;
	IMG_UINT32 ui32SF;
	IMG_UINT32 ui32NumArgs;
	IMG_UINT32 * pui32Args;
} __attribute__((packed)) PVRSRV_BRIDGE_IN_HTBLOG;

/* Bridge out structure for HTBLog */
typedef struct PVRSRV_BRIDGE_OUT_HTBLOG_TAG
{
	PVRSRV_ERROR eError;
} __attribute__((packed)) PVRSRV_BRIDGE_OUT_HTBLOG;


#endif /* COMMON_HTBUFFER_BRIDGE_H */
