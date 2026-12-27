#include "sly2.h"
#include "script.h"
void *PcmdAllocScript(void *, int, int);
void func_00170BE0(void *pscript, int oid)
{
    PcmdAllocScript(pscript, PCMDK_Teleport, oid);
}
