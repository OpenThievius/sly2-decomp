/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SO_SM_API_H
#define SLY2_SO_SM_API_H

struct ALERT;

extern "C" {
ALERT *PalertFind(void *key);
}

#endif
