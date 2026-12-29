/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
extern "C" {
void MarkMpegWorkArea(MPEGWORKAREA *area) {
    area->start = area->used;
}
}
