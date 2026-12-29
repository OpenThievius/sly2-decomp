#include "sly2.h"
#include "script.h"
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void AddScriptTeleport(void *pscript, int oid)
{
    PcmdAllocScript((SCRIPT *)pscript, PCMDK_Teleport, oid);
}
