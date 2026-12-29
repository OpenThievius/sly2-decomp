// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "xf.h"
#include "act.h"
#include "lookat.h"
#include "matrix3q.h"
#include "vu0inline.h"

extern "C" {
struct SO;
XF *PxfFindSo(SO *pso, int oid, int dof);
ACT1 *CreateXfAct1(ALO *palo, XF *pxf, int priority, int xfk, int mode, QW posTarget);
QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
void RemoveLookat(struct LOOKAT *plookat);
}

/* Starts the player's look rig: the transform PxfFindSo makes for the player (kind 6) is expressed in the root's frame (its world
   rotation through the inverse of the root's), the result is kept (JT::matLookRest) and its Euler angles become the target of a look-at act
   on that transform (JT::plookat); the act is removed again at once. */
extern "C" void InitJtLookRig(JT *self, int oid)
{
    XF *pxfLook = PxfFindSo(self, oid, 6);
    if (pxfLook != 0) {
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
        self->matLookRest = relative;
        QW euler = DecomposeRotateMatrixEuler((MATRIX3 *)&self->matLookRest);
        ACT1 *plookat = CreateXfAct1((ALO *)self, pxfLook, 3, 7, 2, euler);
        self->plookat = (LOOKAT *)plookat;
        RemoveLookat((LOOKAT *)plookat);
    }
}
