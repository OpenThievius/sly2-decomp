#include "sly2.h"
#include "shd.h"
extern "C" {
extern int g_cshd;
extern SHD *g_ashd;
SHD *PshdFindShader__F3OID(int oid)
{
    if (oid == -1) return 0;
    for (int ishd = 0; ishd < g_cshd; ishd++) {
        if (g_ashd[ishd].oid == oid) return &g_ashd[ishd];
    }
    return 0;
}
}
