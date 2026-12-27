#include "sly2.h"
#include "script.h"
void *PcmdAllocScript(void *, int, int);
void AddScriptAseg(void *pscript, int oid)
{
    PcmdAllocScript(pscript, PCMDK_Aseg, oid);
}
