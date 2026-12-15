// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "vu0inline.h"
extern "C" int FIsBasicDerivedFrom(LO *, int);
extern "C" void MatchSoOtherObject(SO *, LO *);
extern "C" QW g_2a2dc0, g_2a2dd0;
extern "C" void func_002052E0(STEP *self, LO *other)
{
    if (other != 0) {
        if (FIsBasicDerivedFrom(other, 3)) {
            MATRIX4 matrix = *other->PmatWorld();
            QW local = self->posLocal;
            VectorHolder scale = VectorHolderFromFloat(-1.0f);
            QW negative = VectorScaleX(local, scale.m_q);
            QW position = TransformPoint(negative, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
            self->TranslateToPos(position);
            self->Slot30(&matrix);
            if (FIsBasicDerivedFrom(self, 0x34)) {
                JT *jt = (JT *)self;
                jt->look = ScaleAddX(matrix.row[3], g_2a2dc0, VectorFromWord(*(u32 *)&jt->field_0x1048));
            }
            self->Slot35(g_2a2dd0);
            self->Slot36(g_2a2dd0);
            self->psoSurface = 0;
        } else {
            MatchSoOtherObject(self, other);
        }
    }
}
