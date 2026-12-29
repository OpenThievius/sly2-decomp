#include "sly2.h"
struct SCRIPT;
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void AddScriptBlockBegin(void *pscript)
{
    PcmdAllocScript((SCRIPT *)pscript, 11, -1);
}
