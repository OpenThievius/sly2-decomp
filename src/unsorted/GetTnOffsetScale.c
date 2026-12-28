/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "focusowner.h"

f32 GetTnOffsetScale(struct FOCUSOWNER *owner) {
    return owner->pfocus->ratio;
}
