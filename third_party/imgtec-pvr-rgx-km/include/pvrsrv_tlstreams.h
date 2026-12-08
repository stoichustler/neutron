/*************************************************************************/ /*!
@File
@Title          Services Transport Layer stream names
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Transport layer common types and definitions included into
                both user mode and kernel mode source.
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

#ifndef _PVRSRV_TLSTREAMS_H_
#define _PVRSRV_TLSTREAMS_H_

#define PVRSRV_TL_CTLR_STREAM "tlctrl"

#define PVRSRV_TL_HWPERF_RGX_FW_STREAM      "hwperf_fw_"
#define PVRSRV_TL_HWPERF_HOST_SERVER_STREAM "hwperf_host_"

/* Host HWPerf client stream names are of the form 'hwperf_client_<pid>' */
#define PVRSRV_TL_HWPERF_HOST_CLIENT_STREAM         "hwperf_client_"
#define PVRSRV_TL_HWPERF_HOST_CLIENT_STREAM_FMTSPEC "hwperf_client_%u_%u"

#endif /* _PVRSRV_TLSTREAMS_H_ */

/******************************************************************************
 End of file (pvrsrv_tlstreams.h)
******************************************************************************/

