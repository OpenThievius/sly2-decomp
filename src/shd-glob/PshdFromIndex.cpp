// SPDX-License-Identifier: GPL-3.0-or-later
#include "shd.h"

extern "C" {
extern SHD *B_003DCFEC;

SHD *PshdFromIndex(int index) {
    return B_003DCFEC + index;
}
}
