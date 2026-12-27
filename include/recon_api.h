/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_RECON_API_H
#define SLY2_RECON_API_H
#include "types.h"

struct BINOCRECON;

extern "C" {
s32 bevy_ui_binoc_recon_2022d8(BINOCRECON *precon);
}

#endif
