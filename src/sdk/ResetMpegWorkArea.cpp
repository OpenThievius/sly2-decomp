/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
extern "C" {
void ResetMpegWorkArea(MPEGWORKAREA *area) {
    area->used = area->start;
}
}
