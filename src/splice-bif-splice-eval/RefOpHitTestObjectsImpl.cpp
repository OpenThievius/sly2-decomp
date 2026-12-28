#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
#include "geom.h"
#include "so.h"
#include "lsg.h"
#include "splicebuiltins.h"
#include "geom_api.h"
extern "C" {
CPair *PpairNew(void);
CRef *SetScriptValueVector(CRef *self, VECTOR *vector);
CRef *SetScriptValueChain(CRef *, CPair *);
}
/* Clips the edge from aref[1] to aref[2] against the geometry of the objects of the list aref[0]. For BUILTIN_HIT_TEST_OBJECTS the result
   lists (object, both ends of the clipped segment) for every hit; otherwise it is (object, the far end) of the first hit. */
extern "C" CRef RefOpHitTestObjectsImpl(int builtin, int carg, CRef *aref, struct CFrame *pframe)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    if (aref[0].m_tagk == SCRIPT_TAG_EMPTY_LIST) {
        result = aref[0];
    } else {
        PairHandle first(0);
        PairHandle last(0);
        LSG lsg;
        for (CPair *ppair = aref[0].m_tag.m_ppair; ppair != 0; ppair = ppair->next) {
            CRef *prefEnd = &aref[2];
            SO *pso = (SO *)ppair->ref.m_tag.m_pbasic;
            if (pso != 0) {
                for (int igeom = 0; igeom < pso->cgeom; igeom++) {
                    GEOM *pgeom = &pso->ageom[igeom];
                    CRef *prefStart = &aref[1];
                    if (!(pgeom->grf & GEOM_HIDDEN) &&
                        ClsgClipEdgeToObject(pgeom, *(QW *)prefStart->m_tag.m_pvector, *(QW *)prefEnd->m_tag.m_pvector, 1, &lsg) > 0) {
                        CPair *ppairNewObject = PpairNew();
                        PairHandle object(ppairNewObject);
                        CPair *ppairNewPos = PpairNew();
                        PairHandle pos(ppairNewPos);
                        object.p->ref.SetBasic(pso);
                        PairHandle_Assign(&object.p->next, pos.p);
                        if (builtin == BUILTIN_HIT_TEST_OBJECTS) {
                            CPair *ppairNewPosEnd = PpairNew();
                            PairHandle posEnd(ppairNewPosEnd);
                            CPair *ppairNewHit = PpairNew();
                            PairHandle hit(ppairNewHit);
                            SetScriptValueVector(&pos.p->ref, (VECTOR *)&lsg.apos[0]);
                            PairHandle_Assign(&pos.p->next, posEnd.p);
                            SetScriptValueVector(&posEnd.p->ref, (VECTOR *)&lsg.apos[1]);
                            SetScriptValueChain(&hit.p->ref, object.p);
                            if (first.p != 0)
                                PairHandle_Assign(&last.p->next, hit.p);
                            else
                                PairHandle_Assign(&first.p, hit.p);
                            PairHandle_Assign(&last.p, hit.p);
                        } else {
                            SetScriptValueVector(&pos.p->ref, (VECTOR *)&lsg.apos[1]);
                            SetScriptValueChain(&result, object.p);
                            return result;
                        }
                    }
                }
            }
        }
        if (first.p != 0)
            SetScriptValueChain(&result, first.p);
        else
            result.m_tagk = SCRIPT_TAG_EMPTY_LIST;
    }
    return result;
}
