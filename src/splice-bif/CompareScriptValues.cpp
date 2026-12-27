// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "splicenodes.h"
extern "C" CRef *ConstructScriptValueChain(CRef *self, CPair *pair);

// Deep equality of two values, as a bool: the tags must agree, then lists and procedures compare element by element, methods by object and
// function, and plain words by value. The special forms' tags (below TAGK_S32) and TAGK_Void hold nothing to compare. Floats, vectors and the
// other boxed kinds have no case: their result is whatever isEqual held.
extern "C" CRef CompareScriptValues(CRef *first, CRef *second)
{
    int isEqual;
    if (first->m_tagk != second->m_tagk) {
        isEqual = 0;
    } else {
        switch (first->m_tagk) {
        case TAGK_Pair: {
            CPair *firstPair = first->m_tag.m_ppair;
            CPair *secondPair = second->m_tag.m_ppair;
            if (firstPair == secondPair) {
                isEqual = 1;
            } else if ((firstPair->next == 0) != (secondPair->next == 0)) {
                isEqual = 0;
            } else {
                CRef result;
                result.m_tagk = TAGK_Nil;
                result = CompareScriptValues(&firstPair->ref, &secondPair->ref);
                if (result.m_tag.m_n == 0) {
                    isEqual = 0;
                } else if (firstPair->next == 0) {
                    isEqual = 1;
                } else {
                    CRef firstTail;
                    CRef secondTail;
                    ConstructScriptValueChain(&firstTail, firstPair->next);
                    ConstructScriptValueChain(&secondTail, secondPair->next);
                    result = CompareScriptValues(&firstTail, &secondTail);
                    isEqual = result.m_tag.m_n;
                }
            }
            break;
        }
        case TAGK_Proc: {
            CProc *firstProc = first->m_tag.m_pproc;
            CProc *secondProc = second->m_tag.m_pproc;
            if (firstProc == secondProc) {
                isEqual = 1;
            } else if (firstProc->crefReq != secondProc->crefReq || firstProc->fVarArg != secondProc->fVarArg ||
                       firstProc->pframe != secondProc->pframe) {
                isEqual = 0;
            } else {
                CRef firstBody;
                CRef secondBody;
                ConstructScriptValueChain(&firstBody, firstProc->ppairCode);
                ConstructScriptValueChain(&secondBody, secondProc->ppairCode);
                CRef bodies = CompareScriptValues(&firstBody, &secondBody);
                isEqual = bodies.m_tag.m_n;
            }
            break;
        }
        case TAGK_S32:
        case TAGK_Bool:
        case TAGK_Symid:
        case TAGK_Bifk:
        case TAGK_Basic:
            if (first->m_tag.m_n == second->m_tag.m_n) isEqual = 1; else isEqual = 0;
            break;
        case TAGK_Method: {
            CMethod *firstMethod = first->m_tag.m_pmethod;
            CMethod *secondMethod = second->m_tag.m_pmethod;
            if (firstMethod == secondMethod) {
                isEqual = 1;
            } else {
                isEqual = 0;
                if (firstMethod->pbasic == secondMethod->pbasic)
                    isEqual = firstMethod->pfnMethod == secondMethod->pfnMethod;
            }
            break;
        }
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
        case TAGK_Void:
            isEqual = 1;
            break;
        default:
            break;
        }
    }
    return CRef(isEqual, TAGK_Bool);
}
