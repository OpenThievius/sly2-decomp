/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PADSTRINGS, the libpad strings in .rodata at 0x2AB720: its "pad port is already open" message, then the names of the pad states
   (scePadGetState's 0 DISCONNECT, 2 FINDCTP1, 5 EXECCMD, 6 STABLE, 7 ERROR; the other names are libmc's states: 8 COMPLETE, 9 FAILED,
   10 BUSY) that the pointer table at 0x2C830C (PADDATA) lists. The empty strings are what retail's table points at for the states it
   has no name for. A member is as long as its string and padding up to the next one. C and C++. */
#ifndef SLY2_PADSTRINGS_H
#define SLY2_PADSTRINGS_H
#include "types.h"

struct PADSTRINGS {
    /* 0x00 */ char chzPortOpen[44];
    /* 0x2C */ char chzEmpty_0x2C[4];
    /* 0x30 */ char chzError[8];
    /* 0x38 */ char chzStable[8];
    /* 0x40 */ char chzExecCmd[8];
    /* 0x48 */ char chzFindCtp1[12];
    /* 0x54 */ char chzEmpty_0x54[4];
    /* 0x58 */ char chzEmpty[4];
    /* 0x5C */ char chzEmpty_0x5C[4];
    /* 0x60 */ char chzDisconnect[12];
    /* 0x6C */ char chzEmpty_0x6C[4];
    /* 0x70 */ char chzBusy[8];
    /* 0x78 */ char chzFailed[8];
    /* 0x80 */ char chzComplete[12];
    /* 0x8C */ char chzEmpty_0x8C[4];
};

/* PADDATA, the .data object at 0x2C830C (retail's label D_002C830C): libpad's debug flag (scePadInit and the others print their
   errors while it is nonzero), the pad state names by state number, and libmc's version string that follows it in retail's label. */
struct PADDATA {
    /* 0x00 */ s32 fDebug;
    /* 0x04 */ const char *apchzState[11];
    /* 0x30 */ s32 field_0x30;
    /* 0x34 */ char chzVersion[16];  /* "PsIIlibmc   3000", no terminator */
};

#if defined(__mips__)
typedef char check_PADSTRINGS_size[(sizeof(struct PADSTRINGS) == 0x90) ? 1 : -1];
typedef char check_PADDATA_size[(sizeof(struct PADDATA) == 0x44) ? 1 : -1];
#endif
#endif
