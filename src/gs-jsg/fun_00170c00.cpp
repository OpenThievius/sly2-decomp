#include "sly2.h"
struct SCRIPT;
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void func_00170C00(void *pscript, int oid)
{
    PcmdAllocScript((SCRIPT *)pscript, 4, oid);
}
