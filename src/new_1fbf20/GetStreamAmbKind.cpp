// SPDX-License-Identifier: GPL-3.0-or-later
#include "streamamb.h"

int GetStreamAmbKind(STREAMAMB *pamb) {
    return (pamb->grfStart & 4) ? 2 : 1;
}
