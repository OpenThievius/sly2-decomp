// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "jt.h"
#include "sw.h"
#include "clock.h"
#include "loot.h"
#include "ripkinds.h"
#include "hitfx.h"
#include "geom.h"
#include "crfodb.h"

#define TWO_PI 6.2831855f

/* the message posted to psoClaim */
struct LOOTMSG {
    s32 kind;
    SO *pso;
};

extern SW B_003DD490;
extern char B_002DEB30;
extern "C" {
extern CLOCK g_2dded0;
extern QW g_2a2dd0;
extern const QW RO_002A4B60;
struct CLONEPOOL;
void LockLeaseOfPlo(CLONEPOOL *pool, LO *plo);
void UnlockLeaseOfPlo(CLONEPOOL *pool, LO *plo);
struct SO;
void func_001F6A68(SO *pso);
struct SO;
void func_001F6978(SO *pso, int oid);
struct SO;
void func_001F2AD0(SO *pso, GEOM *pgeom);
struct SO;
void func_001F6AC8(SO *pso, int alo);
struct SO;
void func_001F6B48(SO *pso, int alo);
void ShowCountdownBlot(SW *psw, float t);
void HideCountdownBlot(SW *psw);
struct LO;
s128 PosLoWorld(LO *plo);
void ReplaceSwHitFx(SW *psw, int n, QW pos, LO *plo, HITFX **pphitfx);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
struct SO;
void SetSoCnstrForce(SO *pso, int cnstr);
struct SO;
void SetSoCnstrTorque(SO *pso, int cnstr);
struct SO;
void SetSoDvGravity(SO *so, QW gravity);
struct LO;
void func_001A58D0(LO *plo, LO *ploParent, int grf);
void SetLoPosMat(LO *plo, XF *pxf);
struct SO;
void FadeAloIn(SO *palo, float dt);
RIP *CreateEffect(SW *world, int kind, RIPG *owner);
struct RIP;
struct LO;
void AddEffectListener(struct RIP *effect, struct LO *object);
float GRandInRange(float min, float max);
void SetLootState(LOOT *ploot, int state);
}
void LaunchMatch(MATCH *pmatch);

static inline void SetXyz(VECTOR *pv, float x, float y, float z)
{
    pv->x = x;
    pv->z = z;
    pv->y = y;
}

static inline float GMaxF(float g1, float g2)
{
    return g1 > g2 ? g1 : g2;
}

static inline float SDistance(QW pos, QW posOther)
{
    return LaneX(SqrtX(SquaredLength(VectorSub(pos, posOther))));
}

static inline void PostLootMsg(SO *pso, s32 kind)
{
    LOOTMSG msg;
    msg.kind = kind;
    msg.pso = pso;
    struct VT { u8 unknown_0x0[0x198]; s16 delta; s16 index; void (*pfn)(void *, LOOTMSG *); };
    VT *pvt = *(VT **)((char *)pso + 0xC);
    pvt->pfn((char *)pso + pvt->delta, &msg);
}

/* Changes a loot's state, one of LOOTS: undoes what the old state set up, then sets up the new one. */
extern "C" void SetLootState(LOOT *ploot, int state)
{
    if (ploot->state == state)
        return;
    if (B_003DD490.ppool != 0) {
        int fLeasedOld = ploot->state >= LOOTS_TO_JT;
        int fLeasedNew = state >= LOOTS_TO_JT;
        if (fLeasedOld) {
            if (!fLeasedNew)
                UnlockLeaseOfPlo((CLONEPOOL *)B_003DD490.ppool, ploot);
        } else if (fLeasedNew) {
            LockLeaseOfPlo((CLONEPOOL *)B_003DD490.ppool, ploot);
        }
    }
    int stateOld = ploot->state;
    JT *pjt = ploot->pjt;
    switch (stateOld) {
    case LOOTS_NIL:
    default:
        break;
    case LOOTS_GONE:
        func_001F6A68(ploot);
        for (int iswitch = 0; iswitch < (s32)ploot->plootdefSel->cslot; iswitch++)
            func_001F6978(ploot, ploot->plootdefSel->aslot[iswitch]);
        for (int igeom = 0; igeom < ploot->cgeom; igeom++)
            func_001F2AD0(ploot, &ploot->ageom[igeom]);
        if (ploot->plootdefSel->field_0x18 != -1)
            func_001F6AC8(ploot, ploot->plootdefSel->field_0x18);
        break;
    case LOOTS_CARRIED:
        if (ploot->plootdefSel->timed)
            ShowCountdownBlot(&B_003DD490, ploot->pguard->field_0x18C + 0.99f);
        ReplaceSwHitFx(&B_003DD490, 1, PosLoWorld(ploot->pguard), ploot->pguard, &ploot->pguard->phitfx);
        if (state == LOOTS_TO_JT)
            bevy_camera_follow_activity(&B_002DEB30, 0x2F, ploot);
        ploot->pguard->ploot = 0;
        ploot->pguard = 0;
        ploot->HandleSpliceEvent(5, 0, 0, 0, 0);
        break;
    case LOOTS_TO_JT:
        ploot->pmatch = 0;
        if (state == LOOTS_HELD)
            ploot->dtBlend = 0.3f;
        break;
    case LOOTS_TO_GUARD:
        ploot->pmatch = 0;
        break;
    case LOOTS_HELD: {
        JT *pjtHeld = ploot->pjt;
        ploot->pjt = 0;
        pjtHeld->psoLootCarry->Remove();
        pjtHeld->plootHeld = 0;
        if (ploot->plootdefSel->field_0x18 != -1)
            func_001F6AC8(ploot, ploot->plootdefSel->field_0x18);
        if (ploot->plootdefSel->timed)
            HideCountdownBlot(&B_003DD490);
        break;
    }
    case LOOTS_DROPPED: {
        if (ploot->psoClaim) {
            PostLootMsg(ploot->psoClaim, 1);
        }
        SetSoCnstrForce(ploot, 1);
        SetSoCnstrTorque(ploot, 1);
        ploot->Slot35(g_2a2dd0);
        ploot->Slot36(g_2a2dd0);
        SetSoDvGravity(ploot, g_2a2dd0);
        break;
    }
    case LOOTS_GIVEN:
        ploot->dtBlend = 0.0f;
        break;
    }
    ploot->state = state;
    ploot->tState = g_2dded0.t;
    switch (state) {
    case LOOTS_GONE:
        ploot->plootdefSel = 0;
        func_001A58D0(ploot, 0, 0);
        ploot->Remove();
        break;
    case LOOTS_CARRIED:
        ReplaceSwHitFx(&B_003DD490, -1, g_2a2dd0, 0, &ploot->pguard->phitfx);
        SetLoPosMat(ploot, (XF *)ploot->pguard->PmatWorld());
        func_001A58D0(ploot, ploot->pguard->psoParent, 3);
        ploot->pguard->ploot = ploot;
        if (stateOld != LOOTS_TO_GUARD) {
            ploot->Remove();
            FadeAloIn(ploot, 0.5f);
        }
        ploot->HandleSpliceEvent(6, 0, 0, 0, 0);
        break;
    case LOOTS_TO_JT:
    case LOOTS_GIVEN:
        ploot->pjt->psoLootCarry->Add();
        if (ploot->state == LOOTS_TO_JT) {
            ploot->pmatch = (MATCH *)CreateEffect(&B_003DD490, RIPKIND_DELAYED, 0);
        } else {
            ploot->pmatch = 0;
            ploot->HandleSpliceEvent(6, 0, 0, 0, 0);
            ploot->HandleSpliceEvent(5, 0, 0, 0, 0);
        }
        if (ploot->pmatch) {
            ploot->pmatch->Slot1(PosLoWorld(ploot), 1.0f, 0);
            AddEffectListener(ploot->pmatch, ploot);
            float s = SDistance(PosLoWorld(ploot), PosLoWorld(ploot->pjt->psoLootCarry));
            ploot->pmatch->palo = (ALO *)ploot->pjt->psoLootCarry;
            ploot->pmatch->dtLifetime = GMaxF(s, 250.0f) * 0.002f;
            SetXyz((VECTOR *)&ploot->pmatch->acceleration, 0.0f, 0.0f, -3000.0f);
            ploot->pmatch->source = ploot;
            LaunchMatch(ploot->pmatch);
            ploot->Add();
        }
        SetLoPosMat(ploot, (XF *)ploot->pjt->psoLootCarry->PmatWorld());
        func_001A58D0(ploot, ploot->pjt->psoLootCarry, 3);
        if (ploot->pmatch == 0)
            SetLootState(ploot, LOOTS_HELD);
        break;
    case LOOTS_TO_GUARD:
        SetLoPosMat(ploot, (XF *)ploot->pguard->PmatWorld());
        func_001A58D0(ploot, ploot->pguard->psoParent, 3);
        ploot->pmatch = (MATCH *)CreateEffect(&B_003DD490, RIPKIND_DELAYED, 0);
        if (ploot->pmatch) {
            ploot->pmatch->Slot1(PosLoWorld(pjt->psoLootCarry), 1.0f, 0);
            AddEffectListener(ploot->pmatch, ploot);
            float s = SDistance(PosLoWorld(pjt->psoLootCarry), PosLoWorld(ploot));
            ploot->pmatch->palo = (ALO *)ploot;
            ploot->pmatch->dtLifetime = GMaxF(s, 250.0f) * 0.002f;
            SetXyz((VECTOR *)&ploot->pmatch->acceleration, 0.0f, 0.0f, -3000.0f);
            ploot->pmatch->source = pjt->psoLootCarry;
            LaunchMatch(ploot->pmatch);
            ploot->Add();
            if (ploot->pmatch)
                break;
        }
        SetLootState(ploot, LOOTS_CARRIED);
        break;
    case LOOTS_HELD:
        ploot->pjt->plootHeld = ploot;
        if (ploot->plootdefSel->field_0x18 != -1)
            func_001F6B48(ploot, ploot->plootdefSel->field_0x18);
        break;
    case LOOTS_DROPPED: {
        VECTOR vel;
        VECTOR dw;
        func_001A58D0(ploot, 0, 3);
        SetSoCnstrForce(ploot, 0);
        SetSoCnstrTorque(ploot, 0);
        *(QW *)&vel = VectorScaleX(ploot->PmatWorld()->row[0], VectorHolderFromFloat(1000.0f).m_q);
        ploot->Slot35(*(QW *)&vel);
        VECTOR posUnused; /* unused */
        VECTOR velUnused; /* unused */
        float dx = GRandInRange(-TWO_PI, TWO_PI);
        float dy = GRandInRange(-TWO_PI, TWO_PI);
        float dz = GRandInRange(-TWO_PI, TWO_PI);
        dw.x = dx;
        dw.y = dy;
        dw.z = dz;
        ploot->Slot36(*(QW *)&dw);
        SetSoDvGravity(ploot, RO_002A4B60);
        bevy_camera_follow_activity(&B_002DEB30, 0x30, ploot);
        break;
    }
    }
}
