#include "sly2.h"
#include "script.h"
void *PcmdAllocScript(void *, int, int);
void AddScriptContext(void *pscript, int oid)
{
    PcmdAllocScript(pscript, PCMDK_Context, oid);
}
