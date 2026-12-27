#include "sly2.h"

#include "vu0inline.h"
#include "ps2inline.h"
#include "vectorops.h"
#include "bomb.h"
#include "expl.h"
#include "wkr.h"
#include "hitfx.h"
#include "sw.h"
#include "stackframe.h"
#include "bomb_api.h"
/* the weapon record DetonateBomb sends, with a quadword past WKR's 0x60 bytes: the speed the victim is pushed with */
struct BOMBWKR : WKR { QW speed; };
/* what DetonateBomb reads of a class-0x70 attacker: the word at 0x14 leads to the object the hit effect is credited to */
struct OWNERLINK { u8 unknown_0x0[0x14]; void **ppv; };
extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
HITFX *PhitfxSpawn(int, QW, void *);
struct LO;
s128 PosLoWorld(LO *plo);
extern SW B_003DD490;
extern int D_002BC9E0;
extern QW g_2a2dc0;
extern float RO_002A4B1C;
/* Sets the bomb off: pushes each victim of the blast away from it, sets off its explosion and its hit effect, and removes it. */
void DetonateBomb(BOMB *self) {
    CSTACKFRAME frame;
    int cpso;
    SO **apso;
    if ((int)(self->grfo >> 60) & 1) {
        PrepareBombDetonation(self, PosLoWorld(self), g_2a2dc0);
        if (self->field_0x164 == 0) {
            CStackFrame_Construct(&frame);
            GetBombVictims(self, &cpso, &apso);
            for (int ipso = 0; ipso < cpso; ipso++) {
                SO *pso = apso[ipso];
                BOMBWKR wkr;
                memset(&wkr, 0, sizeof(WKR));
                wkr.grftak = self->field_0x1EC;
                wkr.damage = self->field_0x1F0;
                wkr.pos = self->pos180;
                wkr.psoSource = self;
                wkr.ploTarget = pso;
                QW posVictim = PosLoWorld(pso);
                QW up = g_2a2dc0;
                QW offset = VectorSub(posVictim, self->pos180);
                QW direction = UnitVectorOr(offset, up);
                QW speed = VectorFromWord(*(u32 *)&D_002BC9E0);
                wkr.vel = VectorScaleX(direction, speed);
                wkr.speed = speed;
                PaloAbsorbWkr(&wkr);
            }
            CStackFrame_Destructor(&frame, 2);
        }
        self->TranslateToPos(self->pos180);
        self->Slot30(self->field_0x190);
        self->Slot35(self->field_0x1C0);
        self->Slot36(self->field_0x1D0);
        EXPL *pexpl = self->pexpl;
        if (pexpl != 0) {
            EXPLSO explso;
            explso.grfexpl = 9;
            explso.palo = (ALO *)self;
            explso.g = self->gExpl;
            explso.uPercent = self->radius;
            pexpl->ExplodeExplso(&explso);
        }
        if (self->field_0x1E0 != 0) {
            void *pvAttacker = self->pbombOwner;
            void *pvSource = self;
            if (pvAttacker != (void *)self && FIsBasicDerivedFrom((BASIC *)pvAttacker, 0x70) != 0) {
                void **ppv = ((OWNERLINK *)pvAttacker)->ppv;
                if (ppv != 0) {
                    pvSource = (*ppv == pvAttacker) ? (void *)self : *ppv;
                }
            }
            PhitfxSpawn(B_003DD490.field_0x402C, PosLoWorld(self), pvSource)->level = 1;
        }
        self->Remove();
        self->field_0x174 = 0;
        self->tDetonate = RO_002A4B1C;
        self->HandleSpliceEvent(5, 0, 0, 0, 0);
    }
}
}
