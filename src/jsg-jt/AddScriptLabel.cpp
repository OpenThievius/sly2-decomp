#include "sly2.h"
#include "script.h"
void *PcmdAllocScript(void *, int, int);
void AddScriptLabel(void *pscript, int oid)
{
    PcmdAllocScript(pscript, PCMDK_Label, oid);
}
