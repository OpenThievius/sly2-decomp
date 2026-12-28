/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "focusowner.h"
s32 GetTnStepCid(struct FOCUSOWNER *owner) {
    return *(s32 *)owner->pfocus;
}
