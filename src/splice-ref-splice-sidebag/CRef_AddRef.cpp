#include "lo.h"
#include "cref.h"
#include "crefboxes.h"
#include "splicenodes.h"
extern "C" void CRef_AddRef(CRef *pref)
{
    switch (pref->m_tagk) {
    case TAGK_Matrix:
        ((MATRIXBOX *)pref->m_tag.m_pmatrix)->cref++;
        break;
    case TAGK_Vector:
    case TAGK_Clq:
        ((VECTORBOX *)pref->m_tag.m_pvector)->cref++;
        break;
    case TAGK_Lm:
        ((LMBOX *)pref->m_tag.m_plm)->cref++;
        break;
    case TAGK_Smp:
        ((SMPBOX *)pref->m_tag.m_psmp)->cref++;
        break;
    case TAGK_Basic: {
        BASIC *pbasic = pref->m_tag.m_pbasic;
        if (pbasic != 0)
            pbasic->OnAdd();
        break;
    }
    case TAGK_Pair:
        pref->m_tag.m_ppair->cref++;
        break;
    case TAGK_Proc:
        pref->m_tag.m_pproc->node.cref++;
        break;
    case TAGK_Method:
        pref->m_tag.m_pmethod->node.cref++;
        break;
    }
}
