// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
int IslotJtGadget(JT *self, int gadget)
{
    for (int index = 0; index < 3; index++) {
        if (gadget == self->aslot[index].gadget) return index;
    }
    return -1;
}
