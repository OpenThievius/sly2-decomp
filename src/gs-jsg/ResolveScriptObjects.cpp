#include "sly2.h"
#include "script.h"
extern char g_sw[];
struct CRVRANGES;
struct BASIC;
struct LO;
struct SW;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" int func_001709A8(BASIC *pbasic);
extern "C" void EnsureCrvExcludedRanges(CRVRANGES *pcrv);
extern "C" void ResolveScriptObjects(SCRIPT *pscript)
{
    void *ploContext = pscript;
    for (PCMDNODE *pcmd = (PCMDNODE *)pscript->slPcmd.pvFirst; pcmd != 0; pcmd = pcmd->pcmdNext) {
        if (pcmd->pcmd.type != PCMDK_Context) {
            if (pcmd->pcmd.type == PCMDK_Run) {
                void *plo = PloFindSwObject_thunk((SW *)g_sw, 4, pcmd->pcmd.oid, (LO *)ploContext);
                if (plo != 0 && func_001709A8((BASIC *)plo) == -1)
                    EnsureCrvExcludedRanges((CRVRANGES *)plo);
            }
        } else {
            ploContext = PloFindSwObject_thunk((SW *)g_sw, ploContext != 0 ? 4 : 5, pcmd->pcmd.oid, (LO *)ploContext);
        }
    }
}
