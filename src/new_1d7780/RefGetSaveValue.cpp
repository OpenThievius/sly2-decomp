// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "savevars.h"
#include "smp.h"
#include "lm.h"
extern "C" {
CRef *SetScriptValueVector(CRef *, VECTOR *);
CRef *SetScriptValueQuadratic(CRef *, CLQ *);
CRef *SetScriptValuePair(CRef *, LM *);
CRef *SetScriptValueTriple(CRef *, SMP *);
}
CRef RefGetSaveValue(SAVEVARS *psavevars, SAVEPATH *ppath, char *pbBase)
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    SAVEVARLOC savevarloc;
    if (!FFindSaveVar(psavevars, ppath, &savevarloc))
        return ref;
    SAVEVARREC *prec = savevarloc.prec;
    if (prec->savek == SAVEK_Group)
        return ref;
    unsigned char *pb = (unsigned char *)pbBase + prec->ib;
    switch (prec->savek) {
    case SAVEK_Int0:
    case SAVEK_Int1:
    case SAVEK_Int2:
    case SAVEK_Int10:
        ref.SetS32(((int *)pb)[savevarloc.iElement]);
        break;
    case SAVEK_Float:
        ref.SetF32(((float *)pb)[savevarloc.iElement]);
        break;
    case SAVEK_Bool:
        if (prec->cElement != 0)
        {
            int ibit = savevarloc.iElement;
            pb += ibit / 8;
            unsigned char mask = 1 << (ibit % 8);
            ref.SetBool((*pb & mask) != 0);
        }
        else
            ref.SetBool(*(int *)pb);
        break;
    case SAVEK_Vector:
        SetScriptValueVector(&ref, (VECTOR *)pb + savevarloc.iElement);
        break;
    case SAVEK_Clq:
        /* read 16 bytes apart; RefSetSaveValue stores them sizeof(CLQ) apart */
        SetScriptValueQuadratic(&ref, (CLQ *)(pb + savevarloc.iElement * 16));
        break;
    case SAVEK_Lm:
        SetScriptValuePair(&ref, (LM *)pb + savevarloc.iElement);
        break;
    case SAVEK_Smp:
        SetScriptValueTriple(&ref, (SMP *)pb + savevarloc.iElement);
        break;
    case SAVEK_Int9:
        ref.SetS32(((int *)pb)[savevarloc.iElement]);
        break;
    }
    return ref;
}
