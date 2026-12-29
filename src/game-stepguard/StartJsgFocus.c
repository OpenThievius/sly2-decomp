/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jsg.h"

struct JSG;

struct SW;
struct PO;
struct PO *PpoSwFocusBase(struct SW *);
struct LO;
void StartJsg(struct JSG *pjsg, struct LO *ploSubject);
extern struct SW g_sw;

void StartJsgFocus(struct JSG *jsg) {
    StartJsg(jsg, PpoSwFocusBase(&g_sw));
}
