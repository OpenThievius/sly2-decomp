/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_CLIP_API_H
#define SLY2_CLIP_API_H

struct LSG;

extern "C" {
int ClsgMergeAlsg(int clsg0, LSG *alsg0, int clsg1, LSG *alsg1, int clsgMax, LSG *alsgResult, int mode);
}

#endif
