/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SPLICE_REF_CRV_API_H
#define SLY2_SPLICE_REF_CRV_API_H
#include "types.h"

struct CRV;

extern "C" {
f32 UMaxCrv(struct CRV *crv);
f32 UMinCrv(struct CRV *crv);
}

#endif
