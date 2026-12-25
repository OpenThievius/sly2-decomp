/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BufferedStream, the reader every Load*FromBrx function takes (0x1177A8-0x118454). C++ only.

   The readers named by their mangled symbol (ReadBufferedU8 and the rest, config/matching/symbol_addrs.txt)
   are member functions; the ones with a plain C symbol (ReadBufferedStreamData, _Skip, _ReadMatrix...) are declared
   extern "C" with the stream first. Return types are what each reader loads: lbu, lb, lhu, lh, lw, lwc1. The
   loaders call the readers and never read the stream's fields; the layout is for the stream's own sources. */
#ifndef SLY2_BIS_H
#define SLY2_BIS_H
#include "sly2.h"
#include "bislayout.h"

extern "C" {
int ReadBufferedStreamData(BufferedStream *pbis, int cb, void *pv);
void ReadBufferedStreamBytes(BufferedStream *pbis, int cb, void *pv); /* 0x117968: the Read the loaders call */
void SkipBufferedStreamBytes(BufferedStream *pbis, int cb);
void ReadBufferedRotation3(BufferedStream *pbis, MATRIX3 *pmat);
void ReadBufferedMatrix4(BufferedStream *pbis, MATRIX4 *pmat);
void ReadBufferedVector4(BufferedStream *pbis, VECTOR *pvec);
}
#endif
