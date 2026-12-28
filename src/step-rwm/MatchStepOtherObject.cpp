// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "vu0inline.h"
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void MatchSoOtherObject(SO *, LO *);
extern "C" QW g_2a2dc0, g_2a2dd0;
extern "C" void MatchStepOtherObject(STEP *self, LO *other)
{
    if (other != 0) {
        if (FIsBasicDerivedFrom(other, 3)) {
            MATRIX4 matrix = *other->PmatWorld();
            self->TranslateToPos(TransformPoint(VectorScaleX(self->posLocal, VectorHolderFromFloat(-1.0f).m_q), matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]));
            self->Slot30(&matrix);
            if (FIsBasicDerivedFrom(self, CID_JT)) {
                JT *jt = (JT *)self;
                jt->look = ScaleAddX(matrix.row[3], g_2a2dc0, VectorHolderFromWord(*(u32 *)&jt->field_0x1048).m_q);
            }
            self->Slot35(g_2a2dd0);
            self->Slot36(g_2a2dd0);
            self->psoSurface = 0;
        } else {
            MatchSoOtherObject(self, other);
        }
    }
}
