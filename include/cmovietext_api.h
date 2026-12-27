/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_CMOVIETEXT_API_H
#define SLY2_CMOVIETEXT_API_H
#include "types.h"

struct CMOVIETEXT;

extern "C" {
void RewindMovieText(CMOVIETEXT *text, u8 *newText);
}

#endif
