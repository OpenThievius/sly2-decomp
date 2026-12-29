// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C4640-0X2C46C0 (piece data/sdk), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).
// Typed by hand (make_data_files.py keeps this file): the sound client's command buffers and callback tables are typed from their readers
// (snd_FlushSoundCommands, the command sender fun_002325e0): g_apSndCommandBuffer, g_apSndCallTable, g_apSndReturnBuffer, g_pfnSndPendingCallback, g_idSndPendingCallback.
#include "sndcall.h"

extern char B_00448500[];
extern char g_abSndCommands0[];
extern char g_abSndCommands1[];
extern char g_asndcall0[];
extern char g_asndcall1[];
extern char g_anSndReturns0[];
extern char g_anSndReturns1[];

// data-ok: retail's bytes at 0X2C4640
char *g_pSndReturns = 0;

// data-ok: retail's bytes at 0X2C4644
unsigned int D_002C4644 = 0;

// data-ok: retail's bytes at 0X2C4648
unsigned int D_002C4648 = 0;

// data-ok: retail's bytes at 0X2C464C
unsigned int D_002C464C = 0;

// data-ok: retail's bytes at 0X2C4650
unsigned int D_002C4650 = 0;

// data-ok: retail's bytes at 0X2C4654
unsigned int D_002C4654 = 0;

// data-ok: retail's bytes at 0X2C4658
unsigned int D_002C4658 = 0;

// data-ok: retail's bytes at 0X2C465C
unsigned int D_002C465C = 0;

// data-ok: retail's bytes at 0X2C4660
int *g_apSndCommandBuffer[2] = {(int *)g_abSndCommands0, (int *)g_abSndCommands1};

// data-ok: retail's bytes at 0X2C4668
unsigned int g_acbSndCommandFree[2] = {0xffc, 0xffc};

// data-ok: retail's bytes at 0X2C4670
SndCall *g_apSndCallTable[2] = {(SndCall *)g_asndcall0, (SndCall *)g_asndcall1};

// data-ok: retail's bytes at 0X2C4678
int *g_apSndReturnBuffer[2] = {(int *)g_anSndReturns0, (int *)g_anSndReturns1};

// data-ok: retail's bytes at 0X2C4680
unsigned int g_iSndBatch = 0;

// data-ok: retail's bytes at 0X2C4684
unsigned int D_002C4684 = 0;

// data-ok: retail's bytes at 0X2C4688
unsigned int D_002C4688[2] = {0, 0};

// data-ok: typed from snd_FlushSoundCommands (the pending call), retail's bytes at 0X2C4690
SndCall g_sndcallPending = {0, 0};

// data-ok: a pointer to the .bss object at 0x448500 (nothing reads it by name yet), retail's bytes at 0X2C46A0
char *D_002C46A0 = B_00448500;

// data-ok: retail's bytes at 0X2C46A4
SndCallback g_pfnSndPendingCallback = 0;

// data-ok: retail's bytes at 0X2C46A8
s64 g_idSndPendingCallback[2] = {0, 0};

// data-ok: retail's bytes at 0X2C46B8
unsigned int D_002C46B8[2] = {0, 0};
