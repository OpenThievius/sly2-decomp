// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
struct Ref1A7E60 { char pad[8]; float value; };
struct Xf1A7E60 { char pad[0x70]; QW pos; };
struct Entry1A7E60 { Ref1A7E60 *pref; Xf1A7E60 *pxf; char pad8[8]; QW out; QW local; char pad30[0x10]; };
struct Sw1A7E60 { Entry1A7E60 entry[2]; QW axis; float result; char pad94[8]; int kind; };
extern "C" QW ConvertXfPos(void *, void *, QW);
extern "C" void RecalcSwXpPos(void *unused, int count, Sw1A7E60 **apsw)
{
    int index;
    for (index = 0; index < count; index++) {
        Sw1A7E60 *psw = apsw[index];
        Entry1A7E60 *pentry = &psw->entry[0];
        for (int side = 0; side < 2; side++, pentry++) {
            Xf1A7E60 *pxf = pentry->pxf;
            u32 bits;
            VectorHolder scale;
            if (pxf == 0)
                continue;
            if (side == 0) {
                int kind = psw->kind;
                if (kind < 7) {
                    if (kind < 4)
                        goto convert;
                } else {
                    goto convert;
                }
                float negated = -pentry->pref->value;
                bits = *(u32 *)&negated;
            } else {
                int kind = psw->kind;
                if (kind != 7 && kind != 9)
                    goto convert;
                bits = *(u32 *)&pentry->pref->value;
            }
            scale = VectorHolderFromWord(bits);
            pentry->out = ScaleAddX(pxf->pos, psw->axis, scale.m_q);
            continue;
        convert:
            pentry->out = ConvertXfPos(pxf, 0, pentry->local);
        }
        QW difference = VectorSub(psw->entry[0].out, psw->entry[1].out);
        QW dot = DotProduct(psw->axis, difference);
        *(u32 *)&psw->result = VectorWordX(dot);
    }
}
