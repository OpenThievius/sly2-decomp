/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "targetholder.h"

void MarkSoOxaDirty(void *owner);

void func_002562F0(TARGETHOLDER *holder, s16 value) {
    holder->values->field_0x14 = value;
    MarkSoOxaDirty(holder->owner);
}
