/*************************************************************************/ /*!
@File
@Title          System Data Header
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    This header provides system-specific declarations and macros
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
#include "pvrsrv_device.h"
#include "interrupt_support.h"

#if !defined(__SYSDATA_H__)
#define __SYSDATA_H__

typedef struct _SYS_DATA_
{
	IMG_HANDLE			hRGXPCI;

	IMG_CHAR			*pszVersion;

	IMG_CPU_PHYADDR		sSystemRegCpuPBase;
	void				*pvSystemRegCpuVBase;
	size_t				uiSystemRegSize;

	IMG_CPU_PHYADDR		sLocalMemCpuPBase;
	size_t				uiLocalMemSize;

	IMG_HANDLE			hFlashData;

	IMG_HANDLE			hLISR;
	IMG_UINT32			ui32IRQ;

	/* Used by VZ host/guest(s) drivers */
	IMG_UINT32			*pui32IRQCount;

	/* Rogue and PDP */
	SYS_INTERRUPT_DATA	sInterruptData[2];
} SYS_DATA;

#endif /* !defined(__SYSDATA_H__) */
