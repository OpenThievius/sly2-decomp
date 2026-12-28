// SPDX-License-Identifier: GPL-3.0-or-later
#include "shd.h"

extern "C" {
extern SHD *g_ashd;

SHD *PshdFromIndex(int index) {
    return g_ashd + index;
}
}
