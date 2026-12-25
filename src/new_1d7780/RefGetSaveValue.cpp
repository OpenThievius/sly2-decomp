// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
struct SAVEVARREC { short symid; signed char savek; unsigned char cElement; unsigned short ib; unsigned short irecChild; unsigned short irecNext; };
struct SAVEVARS { int crec; SAVEVARREC *arec; };
struct SAVEPATH { int csym; unsigned short *asymid; };
struct SAVEVARLOC { SAVEVARREC *prec; int iElement; };
extern "C" {
int FFindSaveVar(SAVEVARS *psavevars, SAVEPATH *ppath, SAVEVARLOC *psavevarloc);
CRef *SetF32__4CReff(CRef *, float);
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
    if (prec->savek == -1)
        return ref;
    {
        unsigned char *pb = (unsigned char *)pbBase + prec->ib;
        switch (prec->savek) {
        case 0:
        case 1:
        case 2:
        case 10:
            ref.SetS32(((int *)pb)[savevarloc.iElement]);
            break;
        case 3:
            SetF32__4CReff(&ref, ((float *)pb)[savevarloc.iElement]);
            break;
        case 4:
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
        case 5:
            SetScriptValueVector(&ref, (VECTOR *)pb + savevarloc.iElement);
            break;
        case 6:
            SetScriptValueQuadratic(&ref, (CLQ *)(pb + savevarloc.iElement * 16));
            break;
        case 7:
            SetScriptValuePair(&ref, (LM *)(pb + savevarloc.iElement * 8));
            break;
        case 8:
            SetScriptValueTriple(&ref, (SMP *)(pb + savevarloc.iElement * 12));
            break;
        case 9:
            ref.SetS32(((int *)pb)[savevarloc.iElement]);
            break;
        }
        return ref;
    }
    return ref;
}
