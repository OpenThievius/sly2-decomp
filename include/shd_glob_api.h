/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SHD_GLOB_API_H
#define SLY2_SHD_GLOB_API_H

struct SHDFRAMES;

extern "C" {
SHDFRAMES *PshdframesFromOid(int oid);
}

#endif
