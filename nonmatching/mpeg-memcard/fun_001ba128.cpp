// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "xf.h"
#include "stepguard.h"
#include "goals.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct PICK { int unknown; LO *plo; };
extern "C" {
void UpdateGuard(ZONEGUARD *);
int FIsGuardInSgs(ZONEGUARD *, int);
QW PosLoWorld(void *);
int func_00227C90(void *, QW);
QW ConvertAloPos(ZONEGUARD *, int, QW);
QW ConvertXfPos(int, XF *, QW);
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, int *);
void BuildRotateVectorsMatrix(MATRIX3Q *, QW, QW);
QW DecomposeRotateMatrixEuler(MATRIX3Q *);
int FAsegaGone(void *);
void func_001BA408(ZONEGUARD *, int);
int func_001BA100(void *, void *);
extern ZONEGUARD *B_003E1444;
extern char B_003DD490;
extern QW D_002C0A80;
extern QW D_002C0A90;
extern QW D_002C0AA0;
}
extern "C" void func_001BA128(ZONEGUARD *self)
{
    UpdateGuard(self);
    switch (self->modeLook) {
    case 0: {
        if (!FIsGuardInSgs(self, 0x25)) {
            return;
        }
        LO *volume;
        if (FIsGuardInSgs(self, 9)) {
            volume = self->pvolumeA;
        } else if (FIsGuardInSgs(self, 2)) {
            volume = self->pvolumeB;
        } else {
            return;
        }
        self->ploLook = 0;
        float nearest = 3.4028235e38f;
        for (ZONEGUARD *other = (ZONEGUARD *)B_003E1444; other != 0; other = (ZONEGUARD *)other->pnext) {
            if (other != self) {
                if (!FIsGuardInSgs(other, 7)) {
                    float distance = LaneXMoved(SquaredLength(VectorSub(PosLoWorld(self), PosLoWorld(other))));
                    if (nearest < distance) {
                        continue;
                    }
                    if (func_00227C90(volume, PosLoWorld(other))) {
                        self->ploLook = other;
                        nearest = distance;
                    }
                }
            }
        }
        if (self->ploLook == 0) {
            if (!FIsGuardInSgs(self, 2)) {
                int index = 0;
                char frame[0x10];
                PICK **apick;
                int cpick;
                QW origin = D_002C0A80;
                QW center = ConvertAloPos(self, 0, origin);
                QW posNear = VectorAdd(center, D_002C0A90);
                QW posFar = VectorAdd(center, D_002C0AA0);
                CStackFrame_Construct(frame);
                bevy_camera_follow_push_out(&B_003DD490, posNear, posFar, (void *)func_001BA100, 0, &cpick, (int *)&apick);
                for (; index < cpick; index++) {
                    PICK *ppick = apick[index];
                    if (func_00227C90(volume, PosLoWorld(ppick->plo))) {
                        self->ploLook = ppick->plo;
                        break;
                    }
                }
                CStackFrame_Destructor(frame, 2);
            }
            if (self->ploLook == 0) {
                return;
            }
        }
        func_001BA408(self, 1);
        return;
    }
    case 1: {
        if (FAsegaGone(self->pasegaLook) != 0) {
            func_001BA408(self, 0);
            return;
        }
        MATRIX3Q rotation;
        XF *pxf = self->pxfLook;
        QW converted = ConvertXfPos(0, pxf->pxfParent, PosLoWorld(self->ploLook));
        QW offset = VectorSub(converted, self->pxfLook->mat.row[3]);
        BuildRotateVectorsMatrix(&rotation, self->vecLook, offset);
        char *pact = (char *)self->hLook;
        *(QW *)(pact + 0x20) = DecomposeRotateMatrixEuler(&rotation);
        break;
    }
    }
}
