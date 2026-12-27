/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_NEW_14D1D0_API_H
#define SLY2_NEW_14D1D0_API_H

extern "C" {
void func_0014D470(void *pv);
}

#ifdef __cplusplus
/* Functions that several sources call. */
struct MATRIX4;

extern "C" {
void CombineEyeLookAtProj(const MATRIX4 *eye, const MATRIX4 *proj, MATRIX4 *out);
}
#endif

#endif
