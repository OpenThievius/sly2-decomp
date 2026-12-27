#include "sly2.h"
#include "script.h"
extern char B_003DD490[];
extern "C" void *PloFindSwObject_thunk(void *, int, int, void *);
extern "C" int func_001709A8(void *);
extern "C" void EnsureCrvExcludedRanges(void *);
extern "C" void ResolveScriptObjects(SCRIPT *pscript)
{
    void *ploContext = pscript;
    for (PCMDNODE *pcmd = (PCMDNODE *)pscript->slPcmd.pvFirst; pcmd != 0; pcmd = pcmd->pcmdNext) {
        if (pcmd->pcmd.type != PCMDK_Context) {
            if (pcmd->pcmd.type == PCMDK_Run) {
                void *plo = PloFindSwObject_thunk(B_003DD490, 4, pcmd->pcmd.oid, ploContext);
                if (plo != 0 && func_001709A8(plo) == -1)
                    EnsureCrvExcludedRanges(plo);
            }
        } else {
            ploContext = PloFindSwObject_thunk(B_003DD490, ploContext != 0 ? 4 : 5, pcmd->pcmd.oid, ploContext);
        }
    }
}
