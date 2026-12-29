// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "savevars.h"
#include "crefboxes.h"
#include "lm.h"
#include "smp.h"
extern "C" CRef RefSetSaveValue(SAVEVARS *psavevars, SAVEPATH *ppath, CRef *pref, char *pbBase)
{
    CRef ref;
    ref.SetTag(TAGK_Void);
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
    case SAVEK_Int9:
    case SAVEK_Int10:
        ((int *)pb)[savevarloc.iElement] = pref->m_tag.m_n;
        break;
    case SAVEK_Float:
        ((float *)pb)[savevarloc.iElement] = pref->m_tag.m_g;
        break;
    case SAVEK_Bool:
        if (prec->cElement != 0) {
            int ibit = savevarloc.iElement;
            pb += ibit / 8;
            unsigned char mask = 1 << (ibit % 8);
            if (pref->m_tag.m_bool != 0)
                *pb |= mask;
            else
                *pb &= ~mask;
        } else
            *(int *)pb = pref->m_tag.m_bool;
        break;
    case SAVEK_Vector:
        ((VECTOR *)pb)[savevarloc.iElement] = *pref->m_tag.m_pvector;
        break;
    case SAVEK_Clq:
        ((CLQ *)pb)[savevarloc.iElement] = *pref->m_tag.m_pclq;
        break;
    case SAVEK_Lm:
        ((LM *)pb)[savevarloc.iElement] = *pref->m_tag.m_plm;
        break;
    case SAVEK_Smp:
        ((SMP *)pb)[savevarloc.iElement] = *pref->m_tag.m_psmp;
        break;
    }
    return ref;
}
