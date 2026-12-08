/*************************************************************************/ /*!
@File           vmm_pvz_common.h
@Title          Common VM manager function IDs
@Copyright      Copyright (c) Imagination Technologies Ltd. All Rights Reserved
@Description    Header provides VM manager para-virtualization function IDs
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

#ifndef _VMM_PVZ_COMMON_H_
#define _VMM_PVZ_COMMON_H_

#define PVZ_BRIDGE_DEFAULT					0UL
#define PVZ_BRIDGE_CREATEDEVICECONFIG		(PVZ_BRIDGE_DEFAULT + 1)
#define PVZ_BRIDGE_DESTROYDEVICECONFIG		(PVZ_BRIDGE_CREATEDEVICECONFIG  + 1)
#define PVZ_BRIDGE_CREATEDEVICEPHYSHEAPS	(PVZ_BRIDGE_DESTROYDEVICECONFIG + 1)
#define PVZ_BRIDGE_DESTROYDEVICEPHYSHEAPS	(PVZ_BRIDGE_CREATEDEVICEPHYSHEAPS  + 1)
#define PVZ_BRIDGE_MAPDEVICEPHYSHEAP		(PVZ_BRIDGE_DESTROYDEVICEPHYSHEAPS + 1)
#define PVZ_BRIDGE_UNMAPDEVICEPHYSHEAP		(PVZ_BRIDGE_MAPDEVICEPHYSHEAP   + 1)
#define PVZ_BRIDGE_LAST						(PVZ_BRIDGE_UNMAPDEVICEPHYSHEAP + 1)

#endif /* _VMM_PVZ_COMMON_H_ */

/*****************************************************************************
 End of file (vmm_pvz_common.h)
*****************************************************************************/
