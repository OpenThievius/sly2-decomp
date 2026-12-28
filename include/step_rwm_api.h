/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_STEP_RWM_API_H
#define SLY2_STEP_RWM_API_H

extern "C" {
void func_00205D10(void);
}

#ifdef __cplusplus
/* Functions that several sources call. */
struct GUARDHEADING;
struct MATRIX3Q;

extern "C" {
void PostGuardStunCommand(void *pguard, void *ptarget);
float GRandGuardFleeDuration(void *pguard);
void SetGuardHeadingMat(struct GUARDHEADING *pheading, struct MATRIX3Q *pmat);
}
#endif

#endif
