/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_ALO_LO_API_H
#define SLY2_ALO_LO_API_H

extern "C" {
int FXfKindDynamic(int kind);
}

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
int FXfKindHasVelocity(int kind);
}
#endif

#endif
