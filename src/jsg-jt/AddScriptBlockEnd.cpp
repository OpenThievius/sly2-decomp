#include "sly2.h"
struct SCRIPT;
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void AddScriptBlockEnd(void *pscript)
{
    PcmdAllocScript((SCRIPT *)pscript, 12, -1);
}
