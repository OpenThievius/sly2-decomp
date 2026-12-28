/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The slot sizes of Splice's node heaps, as every module's static initialiser passes them to CreateSlotheapSwAlign: g_slotheapPair
   (pairs), g_slotheapVarb (varbs), g_slotheapProc (procedures), g_slotheapSidebag (sidebags), g_slotheapMethod (methods) and g_slotheapFrame (frames). Under
   `__mips__` each is retail's constant and this file includes nothing, so a source that declares its own view of a node still compiles
   what it did; on a host each is the sizeof of the node's shared type (splicenodes.h), whose pointers are 8 bytes. The boxes of
   vectors, matrices, clqs, lms and smps (g_slotheapVectorBox to g_slotheapSmpBox: a value copied in whole and a count, crefboxes.h, SetScriptValuePair,
   SetScriptValueTriple: no reader shows a pointer) keep their literals. As swcb.h and swheaps.h do for the world's heaps. C and C++. */
#ifndef SLY2_SPLICESIZES_H
#define SLY2_SPLICESIZES_H

#ifdef __mips__
#define PAIR_SIZE 0x14
#define VARB_SIZE 0x18
#define PROC_SIZE 0x1C
#define SIDEBAG_SIZE 0xC
#define METHOD_SIZE 0x14
#define FRAME_SIZE 0x28
#else
#include "splicenodes.h"
#define PAIR_SIZE ((int)sizeof(struct CPair))
#define VARB_SIZE ((int)sizeof(struct VARB))
#define PROC_SIZE ((int)sizeof(struct CProc))
#define SIDEBAG_SIZE ((int)sizeof(struct SIDEBAG))
#define METHOD_SIZE ((int)sizeof(struct CMethod))
#define FRAME_SIZE ((int)sizeof(struct CFrame))
#endif

#endif
