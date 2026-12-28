/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_STEPGUARD_JSG_API_H
#define SLY2_STEPGUARD_JSG_API_H

struct JSG;

extern "C" {
void ClearSeqSignals(struct JSG *jsg);
}

#endif
