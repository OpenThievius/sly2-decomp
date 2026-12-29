// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sw.h"
#include "jt.h"
#include "xfm.h"
#include "targetlist.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif

/* the HUDLABEL label of the object with oid 0x624 (PAL's text ids are shifted) */
#ifdef VERSION_EU
#define POOL_LABEL 0x126
#else
#define POOL_LABEL 0x125
#endif

struct HUDLABEL;
struct POOLO { u8 unknown_0x0[0x18]; s32 oid; };

extern SW g_sw;
extern HUDLABEL g_hudlabel;
#ifdef __mips__
extern DL g_sw_dlTarget;
#else
#define g_sw_dlTarget (g_sw.dlTarget)
#endif
#ifdef __mips__
extern DL g_sw_dlCrv;
#else
#define g_sw_dlCrv (g_sw.dlCrv)
#endif
#ifdef __mips__
extern DL g_sw_dlPipe;
#else
#define g_sw_dlPipe (g_sw.dlPipe)
#endif
#ifdef __mips__
extern DL g_sw_dlXfmObject;
#else
#define g_sw_dlXfmObject (g_sw.dlXfmObject)
#endif
#ifdef __mips__
extern DL g_sw_dlAttachCrv;
#else
#define g_sw_dlAttachCrv (g_sw.dlAttachCrv)
#endif
#ifdef __mips__
extern DL g_sw_dlAttachCyl;
#else
#define g_sw_dlAttachCyl (g_sw.dlAttachCyl)
#endif
#ifdef __mips__
extern DL g_sw_dlAttachFlat;
#else
#define g_sw_dlAttachFlat (g_sw.dlAttachFlat)
#endif
#ifdef __mips__
extern DL g_sw_dlAttachPt;
#else
#define g_sw_dlAttachPt (g_sw.dlAttachPt)
#endif
#ifdef __mips__
extern DL g_sw_dlAttachZone;
#else
#define g_sw_dlAttachZone (g_sw.dlAttachZone)
#endif
extern f32 RO_002BF660;
extern f32 RO_002BF664;
extern f32 RO_002BF70C;

extern "C" {
struct PO;
s32 FIsPoSwFocusBase(PO *ppo);
void *memset(void *, int, unsigned int);
struct LO;
s128 PosLoWorld(LO *plo);
void InsertTargetCandidate(void *pv, JT *pjt, QW posFrom, LO *plo, TARGET *ptarget, int ctgt, TGT *atgt);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void EmitTargetSparkles(SW *, JT *, int, TGT *);
s32 GetHudLabelPending(struct HUDLABEL *phudlabel);
POOLO *PpoolFromLoClone(LO *);
void ClearHudLabel(HUDLABEL *phudlabel, int label);
void ShowHudLabel(HUDLABEL *phudlabel, int label, float tHold);
}

static inline int FFarFrom(QW pos, QW posOther)
{
    return RO_002BF660 < LaneX(SqrtX(SquaredLength(VectorSub(pos, posOther))));
}

extern "C" void BuildJtTargetList(void *pv, JT *pjt, int grf)
{
    if (FIsPoSwFocusBase(pjt)) {
        TGT atgt[4];
        int ctgt;
        memset(atgt, 0, sizeof(atgt));
        for (unsigned int i = 0; i < 4; i++) {
            atgt[i].iRank = -1;
            atgt[i].sRank = RO_002BF664;
        }
        QW posJt = PosLoWorld(pjt);
        if (grf & 8) {
            for (TGTOBJA *p = (TGTOBJA *)g_sw_dlAttachCrv.head; p; p = (TGTOBJA *)p->dleTarget.next)
                InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        if (grf & 0x10) {
            for (TGTOBJB *p = (TGTOBJB *)g_sw_dlAttachCyl.head; p; p = (TGTOBJB *)p->dleTarget.next)
                InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        if (grf & 0x80) {
            for (TGTOBJB *p = (TGTOBJB *)g_sw_dlAttachPt.head; p; p = (TGTOBJB *)p->dleTarget.next)
                InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        if (grf & 4) {
            for (TGTOBJC *p = (TGTOBJC *)g_sw_dlAttachZone.head; p; p = (TGTOBJC *)p->dleTarget.next)
                InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        if (grf & 0x400) {
            for (TGTOBJB *p = (TGTOBJB *)g_sw_dlXfmObject.head; p; p = (TGTOBJB *)p->dleTarget.next)
                InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        if (grf & 0x200) {
            for (TGTOBJA *p = (TGTOBJA *)g_sw_dlPipe.head; p; p = (TGTOBJA *)p->dleTarget.next)
                InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        if (grf & 2) {
            for (TGTOBJA *p = (TGTOBJA *)g_sw_dlCrv.head; p; p = (TGTOBJA *)p->dleTarget.next)
                InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        if (grf & 1) {
            for (TGTLO *p = (TGTLO *)g_sw_dlTarget.head; p; p = (TGTLO *)p->dleList.next)
                if ((p->grf & 1) && FIsBasicDerivedFrom(p, 0x13))
                    InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        if (grf & 0x20) {
            for (TGTOBJB *p = (TGTOBJB *)g_sw_dlAttachFlat.head; p; p = (TGTOBJB *)p->dleTarget.next)
                InsertTargetCandidate(pv, pjt, posJt, (LO *)p, p, 4, atgt);
        }
        for (ctgt = 4; ctgt > 0 && atgt[ctgt - 1].oid == 0; ctgt--)
            ;
        EmitTargetSparkles(&g_sw, pjt, ctgt, atgt);
        UpdateSwTargetList(&g_sw, pjt, ctgt, atgt);
        int idCur = GetHudLabelPending(&g_hudlabel);
        if (idCur == -1 || idCur == g_sw.field_0x4740) {
            int idLabel;
            if (g_sw.ctgt == 0 || FFarFrom(posJt, g_sw.atgt[0].pos)) {
                idLabel = -1;
            } else {
                POOLO *ppool = 0;
                if (g_sw.atgt[0].ploClone)
                    ppool = PpoolFromLoClone(g_sw.atgt[0].ploClone);
                if (ppool && ppool->oid == 0x624 && RO_002BF70C < g_sw.atgt[0].tShown)
                    idLabel = POOL_LABEL;
                else
                    idLabel = g_sw.atgt[0].ptgtdef->idLabel;
            }
            if (idLabel != idCur) {
                if (idLabel == -1)
                    ClearHudLabel(&g_hudlabel, g_sw.field_0x4740);
                else
                    ShowHudLabel(&g_hudlabel, idLabel, -1.0f);
                g_sw.field_0x4740 = idLabel;
            }
        }
    }
}
