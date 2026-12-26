/* SPDX-License-Identifier: GPL-3.0-or-later */
/* STREAM, the room on the stack for a BufferedFileStream (bislayout.h) whose constructor and destructor the caller runs by hand
   (BufferedStream_ConstructFromBuffer, BufferedFileStream_Destructor): 0x70 bytes in retail, the class itself on a host, which has the
   vtable pointer first and wide pointers. C++ only. */
#ifndef SLY2_FILESTREAM_H
#define SLY2_FILESTREAM_H
#ifdef __mips__
struct STREAM { char bytes[0x70]; };
#else
#include "bislayout.h"
typedef BufferedFileStream STREAM;
#endif
#endif
