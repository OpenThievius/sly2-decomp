/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "focusowner.h"

struct FOCUS *PtnfnFromTn(struct FOCUSOWNER *owner) {
    return owner->pfocus;
}
