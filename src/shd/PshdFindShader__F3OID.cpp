#include "sly2.h"
#include "shd.h"
extern "C" {
extern int B_003DCFE8;
extern SHD *B_003DCFEC;
SHD *PshdFindShader__F3OID(int oid)
{
    if (oid == -1) return 0;
    for (int ishd = 0; ishd < B_003DCFE8; ishd++) {
        if (B_003DCFEC[ishd].oid == oid) return &B_003DCFEC[ishd];
    }
    return 0;
}
}
