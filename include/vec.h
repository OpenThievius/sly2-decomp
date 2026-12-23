/* SPDX-License-Identifier: GPL-3.0-or-later */
/* VEC, a vector value in memory (name ours): its default constructor (0x2564C0) is out of line and only returns this, the rest is inline.
   MarkSoEmbeddedContacts and MarkSoContactsBspBsp (src/sw/FreeSwMqList_file.cpp) call the constructor for a local declared without a value;
   a function returning one leaves it in the caller's stack slot, which is where retail keeps the vectors the accessors of GEOM and LSG
   return. C++ only. */
#ifndef SLY2_VEC_H
#define SLY2_VEC_H
#include "sly2.h"
#include "asmlabel.h"

struct VEC {
    QW m_q;
    VEC() SLY2_ASM_LABEL("func_002564C0");
    VEC(QW q) { m_q = q; }
    operator QW() const { return m_q; }
};
#endif
