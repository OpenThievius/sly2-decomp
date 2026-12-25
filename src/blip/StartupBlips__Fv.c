/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

void BuildBlipAqwGifs__FiPP2QW(s32 subtractedTerm, QW **packet);
#define SUBTRACT_DESTINATION 1 /* blends over what is there */
#define SUBTRACT_NOTHING 2     /* adds to what is there */

extern QW *B_002DD5C0;
extern QW *B_002DD600;

/* Builds the two packets a particle texture can start with. */
void StartupBlips__Fv(void) {
    BuildBlipAqwGifs__FiPP2QW(SUBTRACT_DESTINATION, &B_002DD5C0);
    BuildBlipAqwGifs__FiPP2QW(SUBTRACT_NOTHING, &B_002DD600);
}
