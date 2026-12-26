// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "sw.h"
#include "stgswitch.h"
#include "expl.h"

extern "C" {
LO *PloFindSwObject_thunk(SW *, int, int, void *);
void func_001F6978(STGSWITCH *, int);
void func_001F69F8(STGSWITCH *, int);
void func_001F6AC8(STGSWITCH *, int);
void func_001F6B48(STGSWITCH *, int);
int FIsBasicDerivedFrom(LO *, int);
void JoltCm(void *, int);
void StartPadRecordPattern(void *, int, float);
QW PosLoWorld(LO *);
void OnDifficultyBreak(void *, QW, int, int, void *);
void ApplyTaskStateRequests(void *, int, int, void *);
extern SW B_003DD490;
extern char B_002DDF40[];
extern char B_002DFC00[];
extern char B_002DE578[];
extern char B_002DEB30[];

void RunStgSwitchStage(STGSWITCH *psw, STGNODE *pnode)
{
    LO *ploLast = 0;
    for (int index = 0; index < pnode->count; index++) {
        STGENT *ent = &pnode->aent[index];
        if ((psw->fPending > 0 || pnode->fForward <= 0) && ((0x3F >> ent->kind) & 1))
            continue;
        LO *plo = 0;
        if ((0xC3 >> ent->kind) & 1) {
            plo = PloFindSwObject_thunk(&B_003DD490, 1, ent->arg, psw);
            if (plo == 0)
                continue;
        }
        switch (ent->kind) {
        case 6:
            ploLast = plo;
            break;
        case 0: plo->Add(); break;
        case 1: plo->Remove(); break;
        case 2: func_001F6978(psw, ent->arg); break;
        case 3: func_001F69F8(psw, ent->arg); break;
        case 4: func_001F6AC8(psw, ent->arg); break;
        case 5: func_001F6B48(psw, ent->arg); break;
        case 7:
            if (FIsBasicDerivedFrom(plo, 0x1E)) {
                EXPLSO explso;
                explso.grfexpl = 1;
                explso.palo = (ALO *)(ploLast ? ploLast : plo);
                ((EXPL *)plo)->ExplodeExplso(&explso);
            }
            break;
        case 8:
            if (psw->grfFx & 2)
                JoltCm(B_002DDF40, ent->arg);
            break;
        case 9:
            if (psw->grfFx & 4)
                StartPadRecordPattern(B_002DFC00, ent->arg, 0.3f);
            break;
        case 10:
            if (psw->grfFx & 8) {
                QW pos;
                if (ploLast)
                    pos = PosLoWorld(ploLast);
                else
                    pos = PosLoWorld(psw);
                OnDifficultyBreak(B_002DE578, pos, ent->arg, -100, psw);
            }
            break;
        case 11: {
            void *apv[1];
            apv[0] = &ent->arg;
            psw->HandleSpliceEvent(4, 0, 1, (sptr)apv, 0);
            break;
        }
        case 12:
            ApplyTaskStateRequests(B_002DEB30, 1, ent->arg, psw);
            break;
        }
    }
}
}
