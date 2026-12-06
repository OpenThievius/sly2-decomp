/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CBinaryInputStream, the reader every Load*FromBrx function takes (0x1177A8-0x118454). C++ only.

   The readers named by their mangled symbol (U8Read__18CBinaryInputStream and the rest, config/matching/symbol_addrs.txt)
   are member functions; the ones with a plain C symbol (CBinaryInputStream_Read, _Skip, _ReadMatrix...) are declared
   extern "C" with the stream first. Return types are what each reader loads: lbu, lb, lhu, lh, lw, lwc1. The
   loaders call the readers and never read the stream's fields; the layout is for the stream's own sources. */
#ifndef SLY2_BIS_H
#define SLY2_BIS_H
#include "sly2.h"
#include "bislayout.h"

extern "C" {
int CBinaryInputStream_Read(CBinaryInputStream *pbis, int cb, void *pv);
void CBinaryInputStream_Read_thunk(CBinaryInputStream *pbis, int cb, void *pv); /* 0x117968: the Read the loaders call */
void CBinaryInputStream_Skip(CBinaryInputStream *pbis, int cb);
void CBinaryInputStream_ReadMatrix(CBinaryInputStream *pbis, MATRIX3 *pmat);
void CBinaryInputStream_ReadMatrix4(CBinaryInputStream *pbis, MATRIX4 *pmat);
void CBinaryInputStream_ReadVector4(CBinaryInputStream *pbis, VECTOR *pvec);
}
#endif
