#include "sly2.h"
#include "script.h"
void *PcmdAllocScript(void *, int, int);
void AddScriptJump(void *pscript, int oid)
{
    PcmdAllocScript(pscript, PCMDK_Jump, oid);
}
