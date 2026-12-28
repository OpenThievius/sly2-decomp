#include "shdframes.h"
#include "shd_glob_api.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
extern "C" {

#ifdef __mips__
extern SHDFRAMES *B_003E1590; // g_sw.slShdframes.pvFirst
#else
#define B_003E1590 (*(SHDFRAMES **)&g_sw.slShdframes)
#endif

SHDFRAMES *PshdframesOrFirst(int oid) {
    SHDFRAMES *pshdframes = PshdframesFromOid(oid);
    if (pshdframes == 0) {
        pshdframes = B_003E1590;
    }
    return pshdframes;
}
}
