// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "jt.h"
#include "stepguard.h"
#include "goals.h"
#include "clq.h"
typedef STEPGUARD ENT;
struct LIST { u8 unknown_0x0[0x28]; int count; ENT *items[1]; };
struct LOCALS { ENT *best; };
extern float RO_002A4E30;
extern CLQ RO_002BD300;
extern CLQ RO_002BD310;
extern CLQ RO_002BD320;
extern "C" int FIsGuardInSgs(void *, int);
extern "C" u64 GrfsgsFromSgs(int);
extern "C" LIST *PalertFind(void *);
extern "C" QW PosLoWorld(void *);
static inline float Distance(QW pos, QW other)
{
    return LaneX(SqrtX(SquaredLength(VectorSub(pos, other))));
}
extern "C" ENT *GoalPartnerFollow_PloFindEnemy(GOALPARTNERFOLLOW *self)
{
    LOCALS loc;
    QW pos;
    int index = 0;
    float best_distance = RO_002A4E30;
    loc.best = 0;
    PosLoWorld(self->pstep);
    pos = PosLoWorld(self->ploLeader);
    u64 mask = GrfsgsFromSgs(7) | GrfsgsFromSgs(0x10) | GrfsgsFromSgs(0x16) | GrfsgsFromSgs(0x17) | GrfsgsFromSgs(0x2A) | GrfsgsFromSgs(0x2B);
    LIST *list = (LIST *)((JT *)self->pstep)->field_0x1088;
    if (list->count > 0) {
        ENT **pentry = list->items;
        do {
            ENT *ent = *pentry;
            if ((mask & ent->grfsgs) == 0) {
                QW other = PosLoWorld(ent);
                LO *enemy = self->ploTarget;
                float distance = Distance(pos, other);
                if (ent == enemy)
                    distance = RO_002BD300.g0 + distance * (RO_002BD300.g1 + distance * RO_002BD300.g2);
                if (FIsGuardInSgs(ent, 3) != 0)
                    distance = RO_002BD320.g0 + distance * (RO_002BD320.g1 + distance * RO_002BD320.g2);
                if (distance < best_distance) {
                    loc.best = ent;
                    best_distance = distance;
                }
            }
            index += 1;
            pentry += 1;
        } while (index < list->count);
    }
    LIST *alert = PalertFind(self->ploLeader);
    if (alert != 0) {
        index = 0;
        if (index < alert->count) {
        ENT **pentry = alert->items;
        do {
            ENT *ent = *pentry;
            if ((mask & ent->grfsgs) == 0) {
                QW other = PosLoWorld(ent);
                LO *enemy = self->ploTarget;
                float distance = Distance(pos, other);
                distance = RO_002BD310.g0 + distance * (RO_002BD310.g1 + distance * RO_002BD310.g2);
                if (ent == enemy)
                    distance = RO_002BD300.g0 + distance * (RO_002BD300.g1 + distance * RO_002BD300.g2);
                if (FIsGuardInSgs(ent, 3) != 0)
                    distance = RO_002BD320.g0 + distance * (RO_002BD320.g1 + distance * RO_002BD320.g2);
                if (distance < best_distance) {
                    loc.best = ent;
                    best_distance = distance;
                }
            }
            index += 1;
            pentry += 1;
        } while (index < alert->count);
        }
    }
    return loc.best;
}
