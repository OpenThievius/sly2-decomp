/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "suv.h"
#include "emitter.h"

s32 GetSuvEmitpk(struct SUV *suv) {
    return ((struct EMITB *)suv->pcshare)->emitpk;
}
