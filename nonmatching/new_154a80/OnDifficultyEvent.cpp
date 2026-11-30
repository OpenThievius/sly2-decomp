// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"

struct SAVEVARS;
struct SAVEPATH;
struct DIFFPARAMS { u8 unknown_0x0[8]; float gOnKill; float gOnTick; };
struct DIFFICULTY { s32 nBreak; s32 nPrize; SAVEPATH *path0; SAVEPATH *path1; SAVEPATH *path2; DIFFPARAMS *pparams; };
struct SUCKER { u8 unknown_0x0[0xA8]; float *psuck; };
struct DIFFEVENT { u8 unknown_0x0[0x54]; int field_0x54; u8 unknown_0x58[0x10]; int field_0x68; u8 unknown_0x6C[0x10]; SUCKER *psucker; u8 unknown_0x80[0x28]; float *psuck; };

extern "C" {
SAVEPATH *PsavepathNew(const char *first, ...);
CRef RefGetSaveValue(SAVEVARS *, SAVEPATH *, char *);
CRef RefSetGameSaveValue(SAVEPATH *, const CRef &, SAVEDATA *);
void AddSuck(DIFFICULTY *, float);
extern SAVEVARS B_003E0EA8;
extern SUCKER *B_003E0F9C;
extern DIFFPARAMS D_002BDC00;
}

extern "C" void OnDifficultyEvent(DIFFICULTY *pdiff, int event, DIFFEVENT *pevent)
{
    switch (event) {
    case 3:
        pdiff->pparams = &D_002BDC00;
        pdiff->path0 = PsavepathNew("suck_history", "mission_0", 0);
        pdiff->path1 = PsavepathNew("suck_history", "mission_1", 0);
        pdiff->path2 = PsavepathNew("suck_history", "mission_2", 0);
        break;
    case 34:
        {
            CRef moved = RefGetSaveValue(&B_003E0EA8, pdiff->path1, (char *)&B_003D4A60);
            RefSetGameSaveValue(pdiff->path0, moved, &B_003D4A60);
        }
        {
            CRef moved = RefGetSaveValue(&B_003E0EA8, pdiff->path2, (char *)&B_003D4A60);
            RefSetGameSaveValue(pdiff->path1, moved, &B_003D4A60);
        }
        {
            CRef value;
            value.m_tagk = TAGK_F32;
            value.m_tag.m_g = *pevent->psuck;
            RefSetGameSaveValue(pdiff->path2, CRef(value), &B_003D4A60);
        }
        break;
    case 37:
        if (B_003E0F9C == pevent->psucker && pevent->field_0x54 == 2 && pevent->field_0x68 == 1)
            AddSuck(pdiff, pdiff->pparams->gOnTick);
        break;
    case 16:
    case 29:
        AddSuck(pdiff, pdiff->pparams->gOnKill);
        break;
    }
}
