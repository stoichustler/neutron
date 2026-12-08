/*************************************************************************/ /*!
@File
@Title          Services initialisation parameters header
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Services initialisation parameter support for the Linux kernel.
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

#ifndef __OS_SRVINIT_PARAM_H__
#define __OS_SRVINIT_PARAM_H__

#include "km_apphint_defs.h"

#define SrvInitParamOpen() NULL
#define SrvInitParamClose(pvState) ((void)(pvState))

#define	SrvInitParamGetBOOL(state, name, value) \
	(void) pvr_apphint_get_bool(APPHINT_ID_ ## name, &value)

#define	SrvInitParamGetUINT32(state, name, value) \
	(void) pvr_apphint_get_uint32(APPHINT_ID_ ## name, &value)

#define	SrvInitParamGetUINT64(state, name, value) \
	(void) pvr_apphint_get_uint64(APPHINT_ID_ ## name, &value)

#define SrvInitParamGetSTRING(state, name, buffer, size) \
	(void) pvr_apphint_get_string(APPHINT_ID_ ## name, buffer, size)

#define	SrvInitParamGetUINT32BitField(state, name, value) \
	(void) pvr_apphint_get_uint32(APPHINT_ID_ ## name, &value)

#define	SrvInitParamGetUINT32List(state, name, value) \
	(void) pvr_apphint_get_uint32(APPHINT_ID_ ## name, &value)


#endif /* __OS_SRVINIT_PARAM_H__ */
