#include "sly2.h"
#include "script.h"
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void AddScriptContext(void *pscript, int oid)
{
    PcmdAllocScript((SCRIPT *)pscript, PCMDK_Context, oid);
}
