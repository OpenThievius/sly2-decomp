/* SPDX-License-Identifier: GPL-3.0-or-later */
/* OSTRM, an output stream (retail's class, from its mangled symbols __5OSTRMi, __5OSTRMPvi, Flush__5OSTRM): it writes to a buffer of the
   caller's, or gathers 0x400 bytes at a time for a file or the console. C++ only. */
#ifndef SLY2_OSTRM_H
#define SLY2_OSTRM_H
#include "types.h"
struct OSTRM {
    /* 0x00 */ char *buf;  /* the caller's buffer, 0 for a file */
    /* 0x04 */ s32 size;   /* its size */
    /* 0x08 */ s32 pos;    /* the bytes written to it */
    /* 0x0C */ s32 fd;     /* the file; below 0 the text goes to the console */
    /* 0x10 */ s32 bytesWritten; /* all of them: CbWrite counts it up, WriteTft returns it */
    /* 0x14 */ s32 count;  /* the bytes waiting in data */
    /* 0x18 */ char data[0x400];
    int CbWrite(void *bytes, int byteCount);
};
#endif
