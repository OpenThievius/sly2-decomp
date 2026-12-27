/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_VIFS_API_H
#define SLY2_VIFS_API_H
#include "types.h"

struct VIFS;

extern "C" {
void WriteVifDirectRef(VIFS *vifs, s32 quadwordCount, QW *data, s32 interrupt);
}

#endif
