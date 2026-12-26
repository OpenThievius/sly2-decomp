/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SYSCALLPATCH, one kernel system call the SDK's start-up replaces: InitExecPS2, InitAlarm and func_0023B290 each walk a table of them and
   hand number and handler to SetSyscall. C and C++. */
#ifndef SLY2_SYSCALLPATCH_H
#define SLY2_SYSCALLPATCH_H

struct SYSCALLPATCH {
    /* 0x0 */ int number;
    /* 0x4 */ int handler;
};
#endif
