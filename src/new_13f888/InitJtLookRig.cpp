// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "xf.h"
#include "act.h"
#include "lookat.h"
#include "matrix3q.h"
#include "vu0inline.h"


extern "C" {
XF *func_001F4C58(JT *, int, int);
ACT1 *func_0012DC18(JT *, XF *, int, int, int, QW);
QW DecomposeRotateMatrixEuler(MATRIX3Q *);
void RemoveLookat(void *);
}

/* Starts the player's look rig: the transform func_001F4C58 makes for the player (kind 6) is expressed in the root's frame (its world
   rotation through the inverse of the root's), the result is kept at JT+0x1150 and its Euler angles become the target of a look-at act
   on that transform (stored at JT+0x10F4); the act is removed again at once. Header additions: JT 0x10F4 an ACT1 pointer, 0x1150 a MATRIX3Q. */
extern "C" void InitJtLookRig(JT *self, int oid)
{
    XF *pxfLook = func_001F4C58(self, oid, 6);
    if (pxfLook != 0) {
        char *base = (char *)self;
        MATRIX3Q relative;
        MATRIX3Q inverse;
        MATRIX3Q rotation;
        InvertMatrix3(&inverse, (MATRIX3Q *)&self->pxfRoot->matWorld);
        QW *world = pxfLook->matWorld.row;
        relative.row[0] = TransformVectorRowsFirst(world[0], inverse.row[0], inverse.row[1], inverse.row[2]);
        rotation.row[0] = relative.row[0];
        relative.row[1] = TransformVectorRowsFirst(world[1], inverse.row[0], inverse.row[1], inverse.row[2]);
        rotation.row[1] = relative.row[1];
        rotation.row[2] = TransformVectorRowsFirst(world[2], inverse.row[0], inverse.row[1], inverse.row[2]);
        relative.row[2] = rotation.row[2];
        *(MATRIX3Q *)(base + 0x1150) = relative;
        QW euler = DecomposeRotateMatrixEuler((MATRIX3Q *)(base + 0x1150));
        ACT1 *plookat = func_0012DC18(self, pxfLook, 3, 7, 2, euler);
        *(ACT1 **)(base + 0x10F4) = plookat;
        RemoveLookat(plookat);
    }
}
